#pragma once

#include "Vehicle.hpp"

// Bus：占两格，坐标为车头；为了安全：
// M：前进 1 格
// L：先前进 1 格，再左转 90 度
// R：先前进 1 格，再右转 90 度
class Bus : public Vehicle
{
public:
    using Vehicle::Vehicle;

    void commandM() override;
    void commandL() override;
    void commandR() override;
};
