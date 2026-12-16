#ifndef CUSTOM_VISUAL_H
#define CUSTOM_VISUAL_H

#include "RenderStyle.h"

#include <string>
#include <fstream>
#include <sstream>

class CustomVisual{
    private:
        RenderStyles styles;
        bool valid = false;
        std::string error;
    public:
        CustomVisual(const std::string& visual = "visual.txt");
        bool load(const std::string& visual);
        bool parse_entity(const std::string& name, DisplayEntity& entity) const;
        bool parse_color(const std::string& name, ConsoleColor& color) const;
        RenderStyle get_style(DisplayEntity entity) const;
        bool is_valid() const;
        std::string get_error() const;
    };

#endif