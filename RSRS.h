/*
这个类是一个RSRS指标的计算器，用于技术分析中的相对强弱相对比率（RSRS）指标计算。
输入为Bars数据，输出为RSRS指标值。
*/

#include <vector>
#include "bar.h"
#include <iostream>

struct RSRSResult {
    double slope;
    double r_squared;
    double score;
    bool is_valid;

    //ctor
    RSRSResult(double inputSlope, double inputRSquared, double inputScore, bool inputIsValid)
        : slope(inputSlope), r_squared(inputRSquared), score(inputScore), is_valid(inputIsValid) {}
};


class RSRSCalculator {
    //datamember
    std::vector<Bar> bars;
    //参数
    int period = 18;//计算RSRS的周期，默认为18
    int historicalWindow = 20;
public:
    //构造函数
    RSRSCalculator(const std::vector<Bar>& inputBar, const int inputPeriod) : bars(inputBar), period(inputPeriod) {}

    //计算RSRS指标，并进行validation
    //validation 看看计算出来的RSRS指标有多可信
    //validate思路为利用R方值来衡量回归的拟合优度，只有R方值较高时，RSRS指标才有意义
    std::vector<RSRSResult> calcRSRS();

};