#pragma once

/*
这个类是账户类的定义，所有的交易、持仓和资金管理逻辑都在这里实现
同时，它还具备跟踪账户状态和生成交易报告的功能——包括持仓，交易次数等信息
考虑国内市场的特殊性质，以股票为标的，不考虑做空的可能性
*/

#include <vector>
#include <string>
#include "Order.h"
class Account {
//data members
public:
    double cash_balance;
    double initial_balance;
    std::vector<Order> orders;//记录所有订单
    std::vector<Order> failed_orders; //记录所有失败订单
    double position_size; //当前持仓数量
    //member functions
public:
    //ctor
    Account(double initial_cash):cash_balance(initial_cash), initial_balance(initial_cash), position_size(0.0) {}
    //计算当前持仓市值
    double getPositionValue(double current_price) const {
        return position_size * current_price;
    }
    //计算总资产
    double getTotalValue(double current_price) const {
        return cash_balance + getPositionValue(current_price);
    }
    //执行交易
    void executeOrder(const Order& order);
    //生成交易报告
    std::string generateReport() const;

};