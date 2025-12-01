#include "Bus.hpp"

// Bus：
// M：前进 1 格
// L：先前进 1 格，再左转
// R：先前进 1 格，再右转

void Bus::commandM()
{
    stepForward();
}

void Bus::commandL()
{
    stepForward();
    turnLeft();
}

void Bus::commandR()
{
    stepForward();
    turnRight();
}
