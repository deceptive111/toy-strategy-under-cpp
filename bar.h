/*
这是一个k线类，用于表示金融市场中的价格走势。
*/
#pragma once
#include <string>
class Bar {
public:
    std::string date;
    double open;
    double high;
    double low;
    double close;
    double volume;

    Bar(): open(0), high(0), low(0), close(0), volume(0) {};//default constructor
    //parameterized constructor
    Bar(const std::string& d, double o, double h, double l, double c, double v)
        : date(d), open(o), high(h), low(l), close(c), volume(v) {}
};
