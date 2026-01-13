#pragma once
//这个文件的作用是计算动量指标，用于优化基于RSRS的交易策略，避免买在半空
//update：进行多周期动量计算并交叉检验，提高动量指标的可靠性，3日动量判断短期趋势，1日动量判断最新变化——长期是否涨交给RSRS判断
#include <vector>
#include "bar.h"
class MomentumCalculator {
    std::vector<Bar> bars;
    int midPeriod = 3; //计算动量的周期，默认为3
    int shortTermPeriod = 1; //短期动量周期，默认为1
    //构造函数
public:
    MomentumCalculator(const std::vector<Bar>& inputBars, const int inputMidPeriod, const int inputShortTermPeriod) : bars(inputBars), midPeriod(inputMidPeriod), shortTermPeriod(inputShortTermPeriod) {}
    //计算动量指标
    std::vector<double> longtermCalcMomentum();
    std::vector<double> shorttermCalcMomentum();
};