#include <iostream>
#include <cassert>
#include "../include/Executor.hpp"

// 简单的断言辅助
void checkPos(const Executor &exe,
              int expectX, int expectY, char expectH,
              const char *caseName)
{
    int x, y;
    char h;
    exe.getPosition(x, y, h);

    if (x != expectX || y != expectY || h != expectH)
    {
        std::cerr << "[FAILED] " << caseName
                  << "  expect=(" << expectX << "," << expectY << "," << expectH << ")"
                  << "  got=(" << x << "," << y << "," << h << ")\n";
        assert(false);
    }
    else
    {
        std::cout << "[PASSED] " << caseName
                  << "  pos=(" << x << "," << y << "," << h << ")\n";
    }
}

// 用于构造一个新的 Executor 并初始化
Executor makeExecutor(Executor::VehicleType type,
                      int x, int y, char h)
{
    Executor exe(type);
    exe.init(x, y, h);
    return exe;
}

void test_car_basic()
{
    // 题目：跑车
    // M：一次移动 2 格（先前进 1，再前进 1）
    // L：先左转，再前进 1
    // R：先右转，再前进 1

    Executor exe = makeExecutor(Executor::VehicleType::CarType, 0, 0, 'N');
    exe.execute("M"); // 向 N 前进 2 格 -> (0,2,N)
    checkPos(exe, 0, 2, 'N', "Car basic M");

    exe.execute("L"); // 左转成 W，再前进 1 -> (-1,2,W)
    checkPos(exe, -1, 2, 'W', "Car basic L");

    exe.execute("R"); // 右转成 N，再前进 1 -> (-1,3,N)
    checkPos(exe, -1, 3, 'N', "Car basic R");
}

void test_bus_basic()
{
    // Bus：
    // M：前进 1 格
    // L：先前进 1，再左转
    // R：先前进 1，再右转

    Executor exe = makeExecutor(Executor::VehicleType::BusType, 0, 0, 'N');
    exe.execute("M"); // (0,1,N)
    checkPos(exe, 0, 1, 'N', "Bus basic M");

    exe.execute("L"); // 先前进到 (0,2)，再左转成 W
    checkPos(exe, 0, 2, 'W', "Bus basic L");

    exe.execute("R"); // 先前进到 (-1,2)，再右转成 N
    checkPos(exe, -1, 2, 'N', "Bus basic R");
}

void test_acceleration_F()
{
    // 加速状态：F 开关
    // M：前进 2 格（不能跳跃，只能一格一格）
    // L：先前进 1，再左转
    // R：先前进 1，再右转

    Executor exe = makeExecutor(Executor::VehicleType::Basic, 0, 0, 'N');
    exe.execute("F"); // 进入加速
    exe.execute("M"); // 前进 2 -> (0,2,N)
    checkPos(exe, 0, 2, 'N', "F mode M");

    exe.execute("L"); // 先前进 1 -> (0,3)，再左转成 W
    checkPos(exe, 0, 3, 'W', "F mode L");

    exe.execute("R"); // 先前进 1 -> (-1,3)，再右转成 N
    checkPos(exe, -1, 3, 'N', "F mode R");

    exe.execute("F"); // 关闭加速
    exe.execute("M"); // 普通模式：默认前进一步 -> (-1,4,N)
    checkPos(exe, -1, 4, 'N', "F off back to normal");
}

void test_reverse_B()
{
    // 倒车状态：
    // M：后退 1 格
    // L：右转 90°，位置不变
    // R：左转 90°，位置不变

    Executor exe = makeExecutor(Executor::VehicleType::Basic, 0, 0, 'N');
    exe.execute("B"); // 进入倒车
    exe.execute("M"); // 从 (0,0,N) 后退到 (0,-1,N)
    checkPos(exe, 0, -1, 'N', "B mode M");

    exe.execute("L"); // 右转成 E，位置不变
    checkPos(exe, 0, -1, 'E', "B mode L");

    exe.execute("R"); // 左转回 N，位置不变
    checkPos(exe, 0, -1, 'N', "B mode R");

    exe.execute("B"); // 关闭倒车
    exe.execute("M"); // 普通前进 1 -> (0,0,N)
    checkPos(exe, 0, 0, 'N', "B off back to normal");
}

void test_FB_combined()
{
    // B + F 叠加：
    // M：倒退 2 格
    // L：先倒退 1 格，再右转 90°
    // R：先倒退 1 格，再左转 90°

    Executor exe = makeExecutor(Executor::VehicleType::Basic, 0, 0, 'N');
    exe.execute("BF"); // 进入 B+F
    exe.execute("M");  // 从 (0,0,N) 倒退 2 -> (0,-2,N)
    checkPos(exe, 0, -2, 'N', "BF mode M");

    exe.execute("L"); // 先倒退到 (0,-3)，再右转成 E
    checkPos(exe, 0, -3, 'E', "BF mode L");

    exe.execute("R"); // 先沿 E 倒退到 (-1,-3)，再左转成 N
    checkPos(exe, -1, -3, 'N', "BF mode R");

    exe.execute("F"); // 关闭 F，只剩 B
    exe.execute("M"); // 仅 B：后退 1 -> (-1,-4,N)
    checkPos(exe, -1, -4, 'N', "B only after close F");
}

void test_turn_round_TR()
{
    // TR 掉头：
    // 普通：左转 -> 前进 1 -> 左转
    // 加速：前进 1 -> 左转 -> 前进 1 -> 左转
    // 不受倒车 B 影响

    // 1) 普通 TR
    Executor exe1 = makeExecutor(Executor::VehicleType::Basic, 0, 0, 'N');
    exe1.execute("TR"); // N -> 左转 W -> 前进到 (-1,0) -> 左转 S
    checkPos(exe1, -1, 0, 'S', "TR normal");

    // 2) 加速状态下 TR
    Executor exe2 = makeExecutor(Executor::VehicleType::Basic, 0, 0, 'N');
    exe2.execute("FTR"); // F + TR: 前进到 (0,1) -> 左转 W ->
                         // 再前进到 (-1,1) -> 左转 S
    checkPos(exe2, -1, 1, 'S', "TR with F");

    // 3) B + TR（TR 不受 B 影响）
    Executor exe3 = makeExecutor(Executor::VehicleType::Basic, 0, 0, 'N');
    exe3.execute("BTR"); // 与普通 TR 完全相同
    checkPos(exe3, -1, 0, 'S', "TR with B");
}

int main()
{
    std::cout << "===== Executor unit tests =====\n";

    test_car_basic();
    test_bus_basic();
    test_acceleration_F();
    test_reverse_B();
    test_FB_combined();
    test_turn_round_TR();

    std::cout << "===== ALL TESTS PASSED =====\n";
    return 0;
}
