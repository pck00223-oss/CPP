#include "Car.hpp"

// 跑车：
// M：前进 2 格
// L：先左转，再前进 1 格
// R：先右转，再前进 1 格

void Car::commandM()
{
    stepForward();
    stepForward();
}

void Car::commandL()
{
    turnLeft();
    stepForward();
}

void Car::commandR()
{
    turnRight();
    stepForward();
}
