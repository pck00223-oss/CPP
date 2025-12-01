#pragma once

// 网格方向：N, E, S, W
enum class Direction
{
    N,
    E,
    S,
    W
};

inline Direction charToDirection(char c)
{
    switch (c)
    {
    case 'N':
        return Direction::N;
    case 'E':
        return Direction::E;
    case 'S':
        return Direction::S;
    case 'W':
        return Direction::W;
    default:
        return Direction::N; // 默认给个合法值，题目保证不会非法
    }
}

inline char directionToChar(Direction d)
{
    switch (d)
    {
    case Direction::N:
        return 'N';
    case Direction::E:
        return 'E';
    case Direction::S:
        return 'S';
    case Direction::W:
        return 'W';
    }
    return 'N';
}

inline Direction turnLeft(Direction d)
{
    switch (d)
    {
    case Direction::N:
        return Direction::W;
    case Direction::W:
        return Direction::S;
    case Direction::S:
        return Direction::E;
    case Direction::E:
        return Direction::N;
    }
    return Direction::N;
}

inline Direction turnRight(Direction d)
{
    switch (d)
    {
    case Direction::N:
        return Direction::E;
    case Direction::E:
        return Direction::S;
    case Direction::S:
        return Direction::W;
    case Direction::W:
        return Direction::N;
    }
    return Direction::N;
}
