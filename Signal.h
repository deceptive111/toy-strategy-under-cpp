#pragma once
#include <string>
#include <vector>

class Signal {
public:
    enum Type {
        BUY,
        SELL,
        HOLD
    };//信号类型的枚举
    Type type; //信号类型
    size_t index; //信号对应的时间索引

    Signal(Type type, size_t index) : type(type), index(index) {}
};