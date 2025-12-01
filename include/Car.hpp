#pragma once

#include "Vehicle.hpp"

// 跑车：
// M：前进 2 格（先 1 格，再 1 格）
// L：先左转 90 度，再前进 1 格
// R：先右转 90 度，再前进 1 格
class Car : public Vehicle
{
public:
    using Vehicle::Vehicle; // 继承构造函数

    void commandM() override;
    void commandL() override;
    void commandR() override;
};
