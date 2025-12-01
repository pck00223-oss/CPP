#pragma once

#include "Direction.hpp"

// 车辆基类：保存位置和朝向，并提供“原子动作”
// 原子动作：stepForward / stepBackward / turnLeft / turnRight
// 普通指令（不含加速/倒车/TR 状态）用 commandM/L/R 表示，可被子类重写
class Vehicle
{
protected:
    int x_{0};
    int y_{0};
    Direction heading_{Direction::N};

public:
    Vehicle() = default;
    Vehicle(int x, int y, Direction heading);

    virtual ~Vehicle() = default;

    // 设置 / 获取位姿
    void setPosition(int x, int y, Direction heading);
    void getPosition(int &x, int &y, Direction &heading) const;
    void getPosition(int &x, int &y, char &heading) const;

    // 原子动作：一格一格移动/转向
    virtual void stepForward();
    virtual void stepBackward();
    virtual void turnLeft();
    virtual void turnRight();

    // 普通指令（无 F/B/TR 状态影响时的默认行为）
    // 默认实现是：M 前进一步，L 左转，R 右转
    virtual void commandM();
    virtual void commandL();
    virtual void commandR();
};
