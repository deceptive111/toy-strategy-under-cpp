#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include "dataloader.h"
#include "strategy.h"
#include "account.h"
#include "Signal.h"
#include "Order.h"

int main() {
    try {
        std::cout << "========== RSRS-Momentum Backtest System ==========" << std::endl;
        std::cout << std::endl;

        // Step 1: Load historical data
        std::cout << "[1/5] Loading historical data..." << std::endl;
        std::string csv_path = "000300.SH.csv";
        
        DataLoader loader(csv_path);
        if (!loader.loadData()) {
            std::cerr << "Error: Failed to load data file!" << std::endl;
            return 1;
        }
        
        const std::vector<Bar>& bars = loader.getBars();
        std::cout << "    Loaded " << bars.size() << " bars successfully" << std::endl;
        std::cout << "    Date range: " << bars.front().date << " to " << bars.back().date << std::endl;
        std::cout << std::endl;

        // Step 2: Configure strategy parameters
        std::cout << "[2/5] Configuring strategy parameters..." << std::endl;
        
        RSRS_Momentum_Strategy strategy;
        strategy.Bars = bars;
        
        strategy.config.RSRS_period = 18;
        strategy.config.RSRS_historicalWindow = 90;
        strategy.config.RSRS_threshold_buy = 0.7;
        strategy.config.RSRS_threshold_sell = -1.5; //考虑金融数据特征和A股特性选择更严格的卖出阈值·
        strategy.config.mid_period = 20;
        strategy.config.short_period = 5;
        strategy.config.momentum_threshold = 0.02;
        
        std::cout << "    RSRS period: " << strategy.config.RSRS_period << " days" << std::endl;
        std::cout << "    Buy threshold: " << strategy.config.RSRS_threshold_buy << std::endl;
        std::cout << "    Sell threshold: " << strategy.config.RSRS_threshold_sell << std::endl;
        std::cout << "    Momentum threshold: " << strategy.config.momentum_threshold << std::endl;
        std::cout << std::endl;

        // Step 3: Generate trading signals
        std::cout << "[3/5] Generating trading signals..." << std::endl;
        
        std::vector<Signal> signals = strategy.generateSignals();
        
        int buy_count = 0, sell_count = 0, hold_count = 0;
        for (const auto& sig : signals) {
            if (sig.type == Signal::BUY) buy_count++;
            else if (sig.type == Signal::SELL) sell_count++;
            else hold_count++;
        }
        
        std::cout << "    Total signals: " << signals.size() << std::endl;
        std::cout << "    BUY signals: " << buy_count << std::endl;
        std::cout << "    SELL signals: " << sell_count << std::endl;
        std::cout << "    HOLD signals: " << hold_count << std::endl;
        std::cout << std::endl;

        // Step 4: Generate orders from signals
        std::cout << "[4/5] Generating orders..." << std::endl;
        
        std::vector<Order> orders = strategy.generateOrders(signals);
        
        std::cout << "    Generated " << orders.size() << " orders" << std::endl;
        std::cout << std::endl;

        // Step 5: Execute backtest
        std::cout << "[5/5] Executing backtest..." << std::endl;
        
        double initial_capital = 1000000.0;
        Account account(initial_capital);
        
        std::cout << "    Initial capital: " << std::fixed << std::setprecision(2) 
                  << initial_capital << " CNY" << std::endl;
        std::cout << std::endl;

        int executed_orders = 0;
        int failed_orders = 0;
        
        for (const auto& order : orders) {
            size_t before_size = account.orders.size();
            account.executeOrder(order);
            
            if (account.orders.size() > before_size) {
                executed_orders++;
            } else {
                failed_orders++;
            }
        }

        std::cout << "    Executed orders: " << executed_orders << std::endl;
        std::cout << "    Failed orders: " << failed_orders << " (insufficient funds)" << std::endl;
        std::cout << std::endl;

        // Calculate portfolio value over time and max drawdown
        std::cout << "Calculating performance metrics..." << std::endl;
        
        std::vector<double> portfolio_values;
        portfolio_values.reserve(bars.size());
        
        // Simulate portfolio value over time
        Account temp_account(initial_capital);
        for (const auto& order : account.orders) {
            temp_account.executeOrder(order);
        }
        
        // Calculate portfolio value for each day
        size_t order_idx = 0;
        Account running_account(initial_capital);
        
        for (size_t i = 0; i < bars.size(); ++i) {
            // Execute all orders up to this date
            while (order_idx < account.orders.size() && 
                   account.orders[order_idx].timestamp <= bars[i].date) {
                running_account.executeOrder(account.orders[order_idx]);
                order_idx++;
            }
            
            // Calculate total value at this point
            double value = running_account.getTotalValue(bars[i].close);
            portfolio_values.push_back(value);
        }
        
        // Calculate max drawdown
        double max_drawdown = 0.0;
        double peak_value = portfolio_values[0];
        
        for (size_t i = 0; i < portfolio_values.size(); ++i) {
            if (portfolio_values[i] > peak_value) {
                peak_value = portfolio_values[i];
            }
            double drawdown = (peak_value - portfolio_values[i]) / peak_value * 100.0;
            if (drawdown > max_drawdown) {
                max_drawdown = drawdown;
            }
        }
        
        // Display backtest results
        std::cout << "========== Backtest Results ==========" << std::endl;
        std::cout << std::endl;

        double final_close = bars.back().close;
        double final_cash = account.cash_balance;
        double final_position_value = account.getPositionValue(final_close);
        double final_total_value = account.getTotalValue(final_close);
        
        double total_return = final_total_value - initial_capital;
        double return_rate = (total_return / initial_capital) * 100.0;
        
        // Calculate annualized return
        std::string start_date = bars.front().date;
        std::string end_date = bars.back().date;
        int start_year = std::stoi(start_date.substr(0, 4));
        int end_year = std::stoi(end_date.substr(0, 4));
        double years = (bars.size() / 250.0); // Approximate trading days per year
        double annualized_return = (std::pow(final_total_value / initial_capital, 1.0 / years) - 1.0) * 100.0;

        std::cout << "[Account Status]" << std::endl;
        std::cout << "  Cash:             " << std::setw(15) << std::fixed << std::setprecision(2) 
                  << final_cash << " CNY" << std::endl;
        std::cout << "  Position:         " << std::setw(15) << std::fixed << std::setprecision(0) 
                  << account.position_size << " shares" << std::endl;
        std::cout << "  Position value:   " << std::setw(15) << std::fixed << std::setprecision(2) 
                  << final_position_value << " CNY" << std::endl;
        std::cout << "  Total assets:     " << std::setw(15) << std::fixed << std::setprecision(2) 
                  << final_total_value << " CNY" << std::endl;
        std::cout << std::endl;

        std::cout << "[Performance]" << std::endl;
        std::cout << "  Initial capital:  " << std::setw(15) << std::fixed << std::setprecision(2) 
                  << initial_capital << " CNY" << std::endl;
        std::cout << "  Final assets:     " << std::setw(15) << std::fixed << std::setprecision(2) 
                  << final_total_value << " CNY" << std::endl;
        std::cout << "  Total return:     " << std::setw(15) << std::fixed << std::setprecision(2) 
                  << total_return << " CNY" << std::endl;
        std::cout << "  Return rate:      " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << return_rate << " %" << std::endl;
        std::cout << "  Annualized return:" << std::setw(14) << std::fixed << std::setprecision(2) 
                  << annualized_return << " %" << std::endl;
        std::cout << "  Max drawdown:     " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << max_drawdown << " %" << std::endl;
        std::cout << "  Time period:      " << std::setw(14) << std::fixed << std::setprecision(1) 
                  << years << " years" << std::endl;
        std::cout << std::endl;

        std::cout << "[Trading Stats]" << std::endl;
        std::cout << "  Executed:         " << std::setw(15) << executed_orders << " orders" << std::endl;
        std::cout << "  Failed:           " << std::setw(15) << failed_orders << " orders" << std::endl;
        std::cout << std::endl;

        std::cout << "[Trade Details] (First 10 trades)" << std::endl;
        std::cout << std::setw(12) << "Date" 
                  << std::setw(8) << "Side" 
                  << std::setw(12) << "Price" 
                  << std::setw(10) << "Qty" << std::endl;
        std::cout << std::string(42, '-') << std::endl;

        int display_count = std::min(10, (int)account.orders.size());
        for (int i = 0; i < display_count; ++i) {
            const Order& ord = account.orders[i];
            std::string type_str = (ord.type == Order::BUY) ? "BUY" : "SELL";
            
            std::cout << std::setw(12) << ord.timestamp 
                      << std::setw(8) << type_str 
                      << std::setw(12) << std::fixed << std::setprecision(2) << ord.price 
                      << std::setw(10) << ord.quantity << std::endl;
        }
        
        if (account.orders.size() > 10) {
            std::cout << "  ... (" << (account.orders.size() - 10) << " more trades)" << std::endl;
        }
        std::cout << std::endl;

        std::cout << "[Benchmark Comparison]" << std::endl;
        double benchmark_start = bars[0].close;
        double benchmark_end = bars.back().close;
        double benchmark_return = ((benchmark_end - benchmark_start) / benchmark_start) * 100.0;
        double benchmark_annualized = (std::pow(benchmark_end / benchmark_start, 1.0 / years) - 1.0) * 100.0;
        
        // Calculate benchmark max drawdown
        double benchmark_max_dd = 0.0;
        double benchmark_peak = bars[0].close;
        for (const auto& bar : bars) {
            if (bar.close > benchmark_peak) {
                benchmark_peak = bar.close;
            }
            double dd = (benchmark_peak - bar.close) / benchmark_peak * 100.0;
            if (dd > benchmark_max_dd) {
                benchmark_max_dd = dd;
            }
        }
        
        std::cout << "  Index total return:      " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << benchmark_return << " %" << std::endl;
        std::cout << "  Index annualized return: " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << benchmark_annualized << " %" << std::endl;
        std::cout << "  Index max drawdown:      " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << benchmark_max_dd << " %" << std::endl;
        std::cout << std::endl;
        
        std::cout << "  Strategy total return:   " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << return_rate << " %" << std::endl;
        std::cout << "  Strategy annualized:     " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << annualized_return << " %" << std::endl;
        std::cout << "  Strategy max drawdown:   " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << max_drawdown << " %" << std::endl;
        std::cout << std::endl;
        
        std::cout << "  Alpha (total):           " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << (return_rate - benchmark_return) << " %" << std::endl;
        std::cout << "  Alpha (annualized):      " << std::setw(14) << std::fixed << std::setprecision(2) 
                  << (annualized_return - benchmark_annualized) << " %" << std::endl;
        std::cout << std::endl;

        std::cout << "========== Backtest Complete ==========" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Backtest error: " << e.what() << std::endl;
        return 1;
    }
}
