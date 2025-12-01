#include "Executor.hpp"

Executor::Executor(VehicleType type)
    : type_(type)
{
    createVehicle();
}

void Executor::createVehicle()
{
    // 记录当前位姿（如果已有车辆）
    int x = 0, y = 0;
    Direction h = Direction::N;
    if (vehicle_)
    {
        vehicle_->getPosition(x, y, h);
    }

    switch (type_)
    {
    case VehicleType::Basic:
        vehicle_ = std::make_unique<Vehicle>(x, y, h);
        break;
    case VehicleType::CarType:
        vehicle_ = std::make_unique<Car>(x, y, h);
        break;
    case VehicleType::BusType:
        vehicle_ = std::make_unique<Bus>(x, y, h);
        break;
    }
}

void Executor::setVehicleType(VehicleType type)
{
    type_ = type;
    createVehicle(); // 保留当前位姿，替换具体车辆类型
}

void Executor::init(int x, int y, char heading)
{
    Direction dir = charToDirection(heading);
    if (!vehicle_)
    {
        vehicle_ = std::make_unique<Vehicle>(x, y, dir);
    }
    else
    {
        vehicle_->setPosition(x, y, dir);
    }

    // 题目内不要求清状态，但通常初始化会清 F/B
    accelerated_ = false;
    reversed_ = false;
}

void Executor::executeSingleCommand(char cmd)
{
    if (!vehicle_)
        return;

    switch (cmd)
    {
    case 'M':
        if (reversed_ && accelerated_)
        {
            // B+F：倒退 2 格（不能跳跃，只能一格一格）
            vehicle_->stepBackward();
            vehicle_->stepBackward();
        }
        else if (reversed_)
        {
            // B：在当前朝向上后退一格
            vehicle_->stepBackward();
        }
        else if (accelerated_)
        {
            // F：前进 2 格（不能跳跃，只能一格一格）
            vehicle_->stepForward();
            vehicle_->stepForward();
        }
        else
        {
            // 普通：按车辆自己的规则
            vehicle_->commandM();
        }
        break;

    case 'L':
        if (reversed_ && accelerated_)
        {
            // B+F：先倒退一格，然后右转 90 度
            vehicle_->stepBackward();
            vehicle_->turnRight();
        }
        else if (reversed_)
        {
            // B：右转 90 度，位置不变
            vehicle_->turnRight();
        }
        else if (accelerated_)
        {
            // F：先前进一格，然后左转 90 度
            vehicle_->stepForward();
            vehicle_->turnLeft();
        }
        else
        {
            // 普通：按车辆自己的规则
            vehicle_->commandL();
        }
        break;

    case 'R':
        if (reversed_ && accelerated_)
        {
            // B+F：先倒退一格，然后左转 90 度
            vehicle_->stepBackward();
            vehicle_->turnLeft();
        }
        else if (reversed_)
        {
            // B：左转 90 度，位置不变
            vehicle_->turnLeft();
        }
        else if (accelerated_)
        {
            // F：先前进一格，然后右转 90 度
            vehicle_->stepForward();
            vehicle_->turnRight();
        }
        else
        {
            // 普通：按车辆自己的规则
            vehicle_->commandR();
        }
        break;

    case 'F':
        // 加速状态切换
        accelerated_ = !accelerated_;
        break;

    case 'B':
        // 倒车状态切换
        reversed_ = !reversed_;
        break;

    default:
        // 题目说明不考虑非法输入，可忽略
        break;
    }
}

void Executor::executeTurnRound()
{
    if (!vehicle_)
        return;

    // TR 指令不受倒车状态 B 影响，只受 F 影响
    if (accelerated_)
    {
        // F 状态：向前进 1 格 -> 左转 90 度 -> 向前进 1 格 -> 左转 90 度
        vehicle_->stepForward();
        vehicle_->turnLeft();
        vehicle_->stepForward();
        vehicle_->turnLeft();
    }
    else
    {
        // 普通：左转 90 度 -> 向前进 1 格 -> 左转 90 度
        vehicle_->turnLeft();
        vehicle_->stepForward();
        vehicle_->turnLeft();
    }
}

void Executor::execute(const std::string &commands)
{
    std::size_t i = 0;
    while (i < commands.size())
    {
        char c = commands[i];

        // 识别 TR 掉头
        if (c == 'T' && i + 1 < commands.size() && commands[i + 1] == 'R')
        {
            executeTurnRound();
            i += 2; // 吃掉 'T''R'
            continue;
        }

        executeSingleCommand(c);
        ++i;
    }
}

void Executor::getPosition(int &x, int &y, char &heading) const
{
    if (!vehicle_)
    {
        x = 0;
        y = 0;
        heading = 'N';
        return;
    }
    vehicle_->getPosition(x, y, heading);
}
