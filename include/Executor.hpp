#pragma once

#include <memory>
#include <string>

#include "Vehicle.hpp"
#include "Car.hpp"
#include "Bus.hpp"

// Executor 负责：
// 1. 初始化车辆位置和朝向
// 2. 维护加速状态 F、倒车状态 B
// 3. 执行指令串（含 TR）并驱动车辆

class Executor
{
public:
    enum class VehicleType
    {
        Basic,   // 使用 Vehicle 默认逻辑
        CarType, // 跑车
        BusType  // Bus
    };

private:
    VehicleType type_{VehicleType::Basic};
    std::unique_ptr<Vehicle> vehicle_;

    bool accelerated_{false}; // F 状态
    bool reversed_{false};    // B 状态

    // 根据当前 type_ 创建对应的 Vehicle 实例
    void createVehicle();

    // 执行单个字符指令（M/L/R/F/B）
    void executeSingleCommand(char cmd);

    // 执行 TR 掉头指令（受 F 影响，不受 B 影响）
    void executeTurnRound();

public:
    explicit Executor(VehicleType type = VehicleType::Basic);

    // 更换车辆类型（保持当前位置和朝向）
    void setVehicleType(VehicleType type);

    // 初始化位置与朝向（题目要求的接口）
    void init(int x, int y, char heading);

    // 执行指令串，支持：
    //  - M L R F B 单字符
    //  - TR 两字符掉头
    void execute(const std::string &commands);

    // 查询当前位姿
    void getPosition(int &x, int &y, char &heading) const;
};
