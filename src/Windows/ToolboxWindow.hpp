#pragma once

#include <ImGuiSubWindow.hpp>

enum class ToolboxTool
{
    None,
    Brush,
    Pencil,
    Rubber,
    Fill,
};

class ToolboxWindow : public ImGuiSubWindow
{
    protected:
        friend class CanvasManager;

        static inline ToolboxWindow* instance = nullptr;
        ToolboxTool tool = ToolboxTool::None;
        unsigned int colourR = 255;
        unsigned int colourG = 255;
        unsigned int colourB = 255;
        unsigned int colourA = 255;
        int thickness = 1;

    public:
        static ToolboxWindow* create();
        static ToolboxWindow* get();

        ToolboxTool getTool();
        void setTool(ToolboxTool tool);

        void drawForTool(ToolboxTool tool, std::string text);

        virtual void onDraw();
};