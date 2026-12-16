#ifndef STANDARD_VISUAL_H
#define STANDARD_VISUAL_H

#include "RenderStyle.h"

#include <string>

class StandardVisual{
    private:
        RenderStyles styles;
    public:
        StandardVisual();
        RenderStyle get_style(DisplayEntity entity) const;
        bool is_valid() const;
        std::string get_error() const;
};

#endif
