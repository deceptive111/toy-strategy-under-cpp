/*
这个类将读取一个csv文件，从中提取出我所需要的价格等数据，读入到bar类中。
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "bar.h"

class DataLoader {
public:
    std::string filepath;
    std::vector<Bar> bars;

public:
    //ctor
    DataLoader(const std::string& path):filepath(path) {}

    //从csv文件中加载数据
    bool loadData();

    //获取所有的Bar数据
    const std::vector<Bar>& getBars()const;

    //获取Bar数量
    size_t getBarCount() const;
};