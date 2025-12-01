#include <iostream>
#include "Executor.hpp"

void printStatus(const char *name, const Executor &exe)
{
    int x, y;
    char h;
    exe.getPosition(x, y, h);
    std::cout << name << " -> x=" << x << ", y=" << y << ", heading=" << h << '\n';
}

int main()
{
    // 1. 跑车 + 基本指令
    Executor carExe(Executor::VehicleType::CarType);
    carExe.init(0, 0, 'N');
    carExe.execute("MMRML"); // 只是示例
    printStatus("Car basic", carExe);

    // 2. Bus + 基本指令
    Executor busExe(Executor::VehicleType::BusType);
    busExe.init(0, 0, 'N');
    busExe.execute("MLR");
    printStatus("Bus basic", busExe);

    // 3. 加速 F 状态 + 掉头 TR
    Executor fExe(Executor::VehicleType::Basic);
    fExe.init(0, 0, 'N');
    fExe.execute("FMMTR"); // 开启 F，前进两次，然后 TR
    printStatus("Basic with F+TR", fExe);

    // 4. 倒车 B 状态 + 加速 F 叠加
    Executor bfExe(Executor::VehicleType::Basic);
    bfExe.init(0, 0, 'N');
    bfExe.execute("B");   // 进入倒车
    bfExe.execute("F");   // 进入加速
    bfExe.execute("MLR"); // 在 B+F 状态下执行
    printStatus("Basic with B+F", bfExe);

    return 0;
}
