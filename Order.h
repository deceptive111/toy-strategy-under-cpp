#pragma once
/*
这个类用于表示和管理订单信息。没有member functions，仅包含数据成员。本质是一个结构体
用以记录订单的相关信息。
*/
#include <string>
class Order {
    public:
    enum OrderType { BUY, SELL };
    OrderType type;
    double price;
    int quantity;
    std::string timestamp;

    Order(OrderType type, double price, int quantity, const std::string& timestamp)
        : type(type), price(price), quantity(quantity), timestamp(timestamp) {}
};
