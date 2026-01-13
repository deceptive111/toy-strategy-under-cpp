/*
这个头文件是策略模式的接口定义。这个策略是基于RSRS和momentum指标结合的交易策略，用于技术分析中的买卖决策。
这个策略通过RSRS指标和momentum指标的结合来生成交易信号。
具体策略内容为：
RSRS指标信号生成模式：
1. 计算RSRS指标，并进行validation。
2. 当RSRS指标大于某个阈值（如0.7）且validation通过时，生成买入信号。
3. 当RSRS指标小于某个阈值（如0.3）且validation通过时，生成卖出信号。

momentum辅助作用：
1. 计算momentum指标。
2. 如果RSRS给出买入信号，但momentum表示目前还处于下跌的动量中，则放弃买入信号。
3. 如果RSRS给出卖出信号，但momentum表示目前还处于上涨的动量中，则放弃卖出信号。
*/
#pragma once
#include <vector>
#include "bar.h"
#include "Signal.h"
#include "Order.h"
#include "Momentum.h"
#include "RSRS.h"
//notify：这里的RSRS阈值是需要根据实际情况进行调整的

class Strategy {
public:
    virtual std::vector<Signal> generateSignals() = 0; //纯虚函数，生成交易信号
    virtual std::vector<Order> generateOrders(const std::vector<Signal>& signals) = 0; //纯虚函数，基于交易信号生成订单
    virtual ~Strategy() {} //虚析构函数
};

//这个类是结构体，用来配置参数，方便利用机器学习进行调整
struct strategyConfig {
    int mid_period;
    int short_period;
    double RSRS_threshold_buy;
    double RSRS_threshold_sell;
    double momentum_threshold;
    double RSRS_period;
    double RSRS_historicalWindow;
};

class RSRS_Momentum_Strategy : public Strategy {
    public:
    strategyConfig config;
    std::vector<Bar> Bars;

    
    //原始bars数据
    std::vector<Bar> bars;

    public:
    std::vector<Signal> generateSignals() override;
    //基于交易信号向量，生成orders
    std::vector<Order> generateOrders(const std::vector<Signal>& signals) override;
};
