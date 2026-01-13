#include "dataloader.h"
#include <iostream>
#include <fstream>
#include <sstream>

bool DataLoader::loadData(){
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << filepath << std::endl;
        return false;
    }
    
    bars.clear();
    std::string line;
    std::getline(file, line); // 跳过第一行标题

    while (std::getline(file, line)){
        std::stringstream ss(line);
        std::string date, token;
        //解析字段
        try {
            std::getline(ss, date, ',');//第1列：日期
            std::getline(ss, token, ',');//第2列：开盘价
            double open = std::stod(token);
            std::getline(ss, token, ',');//第3列：最高价
            double high = std::stod(token);
            std::getline(ss, token, ',');//第4列：最低价
            double low = std::stod(token);
            std::getline(ss, token, ',');//第5列：收盘价
            double close = std::stod(token);
            std::getline(ss, token, ',');//第6列：成交量
            double volume = std::stod(token);
            // 第7列 amount 不需要，跳过

            //verify data validity
            if (high < low) {
                std::cerr << "Data error: high < low, date: " << date << std::endl;
                continue; //跳过这条错误数据
            }
            bars.emplace_back(date, open, high, low, close, volume);
            
        }
        catch (const std::exception& e) {
            std::cerr << "数据解析错误，日期: " << date << " 错误信息: " << e.what() << std::endl;
            continue;
        }
    }

    file.close();
    return true;
}


//获取所有的Bar数据
const std::vector<Bar>& DataLoader::getBars() const {
    return bars;
}

//获取Bar数量
size_t DataLoader::getBarCount() const {
    return bars.size();
}