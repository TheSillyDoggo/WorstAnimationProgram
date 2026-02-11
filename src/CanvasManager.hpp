#pragma once

#include "imgui.h"

class CanvasManager
{
    protected:
        float zoom = 1.0f;
        ImVec2 canvasPos = ImVec2(0, 0);

    public:
        static CanvasManager* get();

        void updateClick(ImVec2 bottomLeft, ImVec2 topRight);
        ImVec2 posToCanvas(ImVec2 pos, ImVec2 bottomLeft, ImVec2 topRight);

        void visit();
};