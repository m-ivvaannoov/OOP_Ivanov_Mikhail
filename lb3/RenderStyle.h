#ifndef RENDER_STYLE_H
#define RENDER_STYLE_H

#include <vector>

enum class DisplayEntity{
    Empty,
    Blocked,
    Slowing2,
    Slowing3,
    Player,
    Enemy,
    Factory,
    BrokenFactory,
    EnemyHighlight,
    BlockedHighlight,
    StatusHighlight,
    Unknown
};

enum class ConsoleColor: int{
    Default = 39,
    Black = 30,
    Red = 31,
    Green = 32,
    Yellow = 33,
    Blue = 34,
    Magenta = 35,
    Cyan = 36,
    White = 37,
    BrightBlack = 90,
    BrightRed = 91,
    BrightGreen = 92,
    BrightYellow = 93,
    BrightBlue = 94,
    BrightMagenta = 95,
    BrightCyan = 96,
    BrightWhite = 97
};

struct RenderStyle{
    char symbol = '?';
    ConsoleColor color = ConsoleColor::Default;
};

using RenderStyles = std::vector<RenderStyle>;

#endif