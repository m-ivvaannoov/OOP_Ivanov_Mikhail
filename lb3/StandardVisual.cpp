#include "StandardVisual.h"

#include <string>

StandardVisual::StandardVisual(): styles{{
        {'x', ConsoleColor::Default},       // Пусто
        {'#', ConsoleColor::Default},       // Заблокировано
        {'~', ConsoleColor::Cyan},          // Замедляет на 2 шага
        {'*', ConsoleColor::Blue},          // Замедляет на 3 шага
        {'P', ConsoleColor::BrightYellow},  // Игрок
        {'E', ConsoleColor::Default},       // Враг
        {'F', ConsoleColor::Magenta},       // Завод
        {'f', ConsoleColor::BrightBlack},   // Разрушенный завод
        {'E', ConsoleColor::Red},           // Подсветка врагов
        {'#', ConsoleColor::BrightRed},     // Подсветка заблокированного
        {'*', ConsoleColor::BrightBlue},    // Подсветка клеток со статусами
        {'?', ConsoleColor::Default}        // Неизвестность
    }} {}

RenderStyle StandardVisual::get_style(DisplayEntity entity) const{
    int index = int(entity);
    if (index >= this->styles.size()){
        return this->styles[int(DisplayEntity::Unknown)];
    }
    return this->styles[index];
}

bool StandardVisual::is_valid() const{
    return true;
}

std::string StandardVisual::get_error() const{
    return "";
}