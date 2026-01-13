#include "../includes/Momentum.h"
#include <iostream>
#include <stdexcept>
#include <limits>
//todo：把目前的最简单的动量指标更新为增加风险调整的动量指标

std::vector<double> MomentumCalculator::longtermCalcMomentum(){
    std::vector<double> momentumValues;
    size_t barCount = bars.size();

    if(barCount < midPeriod){
        throw std::runtime_error("Not enough bars to calculate momentum");
    }

    //计算动量指标
    for(size_t i = 0; i < barCount; ++i){
        if(i < midPeriod){
            //前midPeriod个数据无法计算动量，设为NaN
            momentumValues.push_back(std::numeric_limits<double>::quiet_NaN());
        } else {
            double momentum = (bars[i].close - bars[i - midPeriod].close)/bars[i - midPeriod].close * 100.0;
            momentumValues.push_back(momentum);
        }
    }

    return momentumValues;
}

std::vector<double> MomentumCalculator::shorttermCalcMomentum(){
    std::vector<double> momentumValues;
    size_t barCount = bars.size();

    if(barCount < shortTermPeriod){
        throw std::runtime_error("Not enough bars to calculate short-term momentum");
    }

    //计算短期动量指标
    for(size_t i = 0; i < barCount; ++i){
        if(i < shortTermPeriod){
            //前shortTermPeriod个数据无法计算动量，设为NaN
            momentumValues.push_back(std::numeric_limits<double>::quiet_NaN());
        } else {
            double momentum = (bars[i].close - bars[i - shortTermPeriod].close)/bars[i - shortTermPeriod].close * 100.0;
            momentumValues.push_back(momentum);
        }
    }

    return momentumValues;
};
