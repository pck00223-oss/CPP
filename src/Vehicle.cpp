#include "Vehicle.hpp"

Vehicle::Vehicle(int x, int y, Direction heading)
    : x_(x), y_(y), heading_(heading) {}

void Vehicle::setPosition(int x, int y, Direction heading)
{
    x_ = x;
    y_ = y;
    heading_ = heading;
}

void Vehicle::getPosition(int &x, int &y, Direction &heading) const
{
    x = x_;
    y = y_;
    heading = heading_;
}

void Vehicle::getPosition(int &x, int &y, char &heading) const
{
    x = x_;
    y = y_;
    heading = directionToChar(heading_);
}

// ===== 原子动作 =====

void Vehicle::stepForward()
{
    switch (heading_)
    {
    case Direction::N:
        y_ += 1;
        break;
    case Direction::S:
        y_ -= 1;
        break;
    case Direction::E:
        x_ += 1;
        break;
    case Direction::W:
        x_ -= 1;
        break;
    }
}

void Vehicle::stepBackward()
{
    switch (heading_)
    {
    case Direction::N:
        y_ -= 1;
        break;
    case Direction::S:
        y_ += 1;
        break;
    case Direction::E:
        x_ -= 1;
        break;
    case Direction::W:
        x_ += 1;
        break;
    }
}

void Vehicle::turnLeft()
{
    heading_ = ::turnLeft(heading_);
}

void Vehicle::turnRight()
{
    heading_ = ::turnRight(heading_);
}

// ===== 默认普通指令（无状态） =====

void Vehicle::commandM()
{
    stepForward();
}

void Vehicle::commandL()
{
    turnLeft();
}

void Vehicle::commandR()
{
    turnRight();
}
