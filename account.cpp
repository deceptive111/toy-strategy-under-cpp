#include "account.h"
#include "strategy.h"

void Account::executeOrder(const Order& order) {
    if (order.type == Order::BUY){
        if (cash_balance >= order.price * order.quantity){
            //此时有足够的现金购买
            cash_balance -= order.price * order.quantity;
            position_size += order.quantity;
            orders.push_back(order);
        }
        else {
            //现金不足，无法购买
            //选择记录日志
            failed_orders.push_back(order);
        }
    }

    else if(order.type == Order::SELL){
        cash_balance += order.price * position_size;
        position_size = 0;
        orders.push_back(order);
    }
}