#pragma once

#include <ImGuiSubWindow.hpp>

class TimelineWindow : public ImGuiSubWindow
{
    public:
        static TimelineWindow* create();

        virtual void onDraw();
};