#include "strategy.h"
#include "Signal.h"
#include <cmath>
#include <stdexcept>
#include <numeric>
#include <vector>
#include <algorithm>
#include <string>
#include <iostream>

//生成交易信号 
//改进策略：使用多周期动量交叉验证 + 加速度检验，避免假突破
//核心逻辑：
// 1. RSRS判断宏观方向（该不该涨）
// 2. 短期动量(1日)判断最新状态（现在在不在涨）
// 3. 中期动量(3日)判断短期趋势（最近几天的整体方向））

//更进一步的：
/*
目前的信号生成逻辑没有区分稳健型和激进型投资者的需求，可以进行区分
针对追求稳健的需求，只执行稳健信号，且不操作中性区域
针对激进型投资者，所有信号均可执行。
*/

std::vector<Signal> RSRS_Momentum_Strategy::generateSignals() {
    std::vector<Signal> signals;
    //计算RSRS指标序列和动量指标序列
    RSRSCalculator rsrsCalc(Bars, config.RSRS_period);
    std::vector<RSRSResult> rsrsCalcValues = rsrsCalc.calcRSRS();
    //计算动量指标
    MomentumCalculator momCalc(Bars, config.mid_period, config.short_period);
    //中等期动量
    std::vector<double> lt_momentum = momCalc.longtermCalcMomentum();
    //短期动量
    std::vector<double> st_momentum = momCalc.shorttermCalcMomentum();

    //数据完整性校验
    if (rsrsCalcValues.size() != Bars.size() || lt_momentum.size() != Bars.size() || st_momentum.size() != Bars.size()) {
        throw std::runtime_error("Indicator calculation size mismatch with Bars size");
    }
    
    // DEBUG: 统计RSRS score分布
    int score_below_sell_threshold = 0;
    int score_valid_count = 0;
    double min_score = 999999.0;
    double max_score = -999999.0;
    
    //利用config结构体，生成信号
    //确定起始点，确保每个指标数据获取完毕
    size_t start_idx = std::max(static_cast<size_t>(config.RSRS_period + config.RSRS_historicalWindow - 2),
                                std::max(static_cast<size_t>(config.mid_period),
                                         static_cast<size_t>(config.short_period)));
    
    // 防止在最后一天生成 i+1 的信号导致后续访问 Bars[i+1] 时数组越界
    for (size_t i = start_idx; i + 1 < Bars.size(); ++i){
        if (rsrsCalcValues[i].is_valid && !std::isnan(rsrsCalcValues[i].score)) {
            score_valid_count++;
            if (rsrsCalcValues[i].score < min_score) min_score = rsrsCalcValues[i].score;
            if (rsrsCalcValues[i].score > max_score) max_score = rsrsCalcValues[i].score;
            
            if (rsrsCalcValues[i].score <= config.RSRS_threshold_sell) {
                score_below_sell_threshold++;
            }
            
            //信号有效，判断买卖——注意信号均在i+1日执行，且采用开盘价执行，避免未来函数问题。
            if (rsrsCalcValues[i].score >= config.RSRS_threshold_buy) {
                //买入信号
                //动量进行辅助判断
                if (st_momentum[i] > config.momentum_threshold && lt_momentum[i] > config.momentum_threshold) {
                    //短期和中期动量均为正，确认买入信号
                    signals.emplace_back(Signal::BUY, i+1);
                }
                else {
                    //动量不支持，放弃买入信号
                    signals.emplace_back(Signal::HOLD, i+1);
                }
            } else if (rsrsCalcValues[i].score <= config.RSRS_threshold_sell) {
                //卖出信号
                if (st_momentum[i] < -config.momentum_threshold && lt_momentum[i] < -config.momentum_threshold) {
                    //短期和中期动量均为负，确认卖出信号
                    signals.emplace_back(Signal::SELL, i+1);
                } else {
                    //动量不支持，放弃卖出信号
                    signals.emplace_back(Signal::HOLD, i+1);
                }
            }
            else {
                //中性区域，无操作
                signals.emplace_back(Signal::HOLD, i+1);
            }
        }
        else {
            //信号无效，保持观望
            signals.emplace_back(Signal::HOLD, i+1);
        }
    }
    
    // DEBUG: 输出统计信息
    std::cout << "\n[DEBUG] RSRS Score Statistics:" << std::endl;
    std::cout << "  Valid RSRS count: " << score_valid_count << std::endl;
    std::cout << "  Score range: [" << min_score << ", " << max_score << "]" << std::endl;
    std::cout << "  Score <= sell_threshold (" << config.RSRS_threshold_sell << "): " 
              << score_below_sell_threshold << std::endl;
    std::cout << "  Momentum threshold: " << config.momentum_threshold << std::endl;
    std::cout << std::endl;
    
    return signals;
}

//基于交易信号向量，生成orders
//这里orders的生成采用比较简单的逻辑：购买信号分批建仓，避免一次性敞口过大
//卖出信号直接全部平仓
std::vector<Order> RSRS_Momentum_Strategy::generateOrders(const std::vector<Signal>& signals){
    std::vector<Order> order_sequence;
    //为确保能够交易，考虑到A股
    const int lot_size = 100;
    for (const auto&signal : signals){
        if (signal.type == Signal::BUY){
            Order buy_order(Order::BUY, Bars[signal.index].open, lot_size, Bars[signal.index].date);
            order_sequence.push_back(buy_order);
        }
        else if (signal.type == Signal::SELL){
            Order sell_order(Order::SELL, Bars[signal.index].open, -1, Bars[signal.index].date);
            order_sequence.push_back(sell_order);
        }
    }
    return order_sequence;
}