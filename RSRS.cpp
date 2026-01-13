#include "RSRS.h"
#include <cmath>
#include <stdexcept>
#include <numeric>
#include <algorithm>

//计算RSRS指标序列
std::vector <RSRSResult> RSRSCalculator::calcRSRS(){
    //初始化
    std::vector<RSRSResult> rsrsValues;
    size_t barCount = bars.size();
    if(barCount < period + historicalWindow-1){
        throw std::runtime_error("Not enough bars to calculate RSRS");
    }
    //获取数据
    for (size_t i = 0; i < barCount; ++i) {
        // 前period-1个bar不足以计算RSRS，填充NAN
        if (i < period - 1) {
            rsrsValues.emplace_back(NAN, NAN, NAN, false);
            continue;
        }
        
        //计算基本统计量
        double sumX = 0.0;
        double sumY = 0.0;
        double sumXY = 0.0;
        double sumX2 = 0.0;
        double sumY2 = 0.0;
        
        //遍历累加 - 使用滑动窗口[i-period+1, i]
        for (size_t j = 0; j < period; ++j) {
            size_t idx = i - period + 1 + j;  // 滑动窗口索引
            double x = bars[idx].low;
            double y = bars[idx].high;
            sumX+=x;
            sumY+=y;
            sumXY+=x*y;
            sumX2+=x*x;
            sumY2+=y*y;
        }
        
        //计算回归系数
        double N = static_cast<double>(period);
        double term_xx = N * sumX2 - sumX * sumX;//N*Σ(x^2) - (Σx)^2
        double term_xy = N * sumXY - sumX * sumY;//N*Σ(xy) - (Σx)(Σy)
        double term_yy = N * sumY2 - sumY * sumY;//N*Σ(y^2) - (Σy)^2

        if (term_xx == 0 || term_yy == 0) {
            rsrsValues.emplace_back(NAN, NAN, NAN, false);
            continue;
        }else{
            double beta = term_xy / term_xx;
            double r_squared = (term_xy * term_xy) / (term_xx * term_yy);
            //进行validation
            bool is_valid = r_squared >= 0.7; //阈值可调
            rsrsValues.emplace_back(beta, r_squared, NAN, is_valid);
        }//score暂时设置为NAN，后续再进行计算
    }
    //计算Z分数
    //计算历史窗口的beta的均值和标准差
    //此时起始点为period + historicalWindow -1
    size_t start_score_idx = period + historicalWindow - 2;
    for (size_t i = start_score_idx; i < barCount; ++i){
        if (std::isnan(rsrsValues[i].slope)) continue; //跳过无效值
        std::vector<double> valid_history_slopes;//
        valid_history_slopes.reserve(historicalWindow);//预分配vector大小
        for(size_t k = 0; k < static_cast<size_t>(historicalWindow);++k){
            double val = rsrsValues[i - k].slope;//这里i-k是因为要去历史数据，不是未来数据

            //历史数据清洗，如果是nan则跳过
            if(!std::isnan(val)){
                valid_history_slopes.push_back(val);
            }
        }
        //样本量检查
        if (valid_history_slopes.size() < historicalWindow / 2) {
            rsrsValues[i].score = NAN; //样本量不足，无法计算score
            continue;
            //这里为什么要设置一半，是因为如果样本量过少，计算出来的均值和标准差不具备代表性
        }
        double sum = std::accumulate(valid_history_slopes.begin(), valid_history_slopes.end(), 0.0);
        double mean = sum / valid_history_slopes.size();

        //计算标准差
        double sq_sum = std::inner_product(valid_history_slopes.begin(), valid_history_slopes.end(), valid_history_slopes.begin(), 0.0);
        double stdev = std::sqrt(sq_sum / valid_history_slopes.size() - mean * mean);

        //计算Z分数
        if (stdev == 0.0) {
            rsrsValues[i].score = 0.0; //如果标准差为0，则Z分数为0
        } else {
            rsrsValues[i].score = (rsrsValues[i].slope - mean) / stdev;
        }
    }
    return rsrsValues;
}