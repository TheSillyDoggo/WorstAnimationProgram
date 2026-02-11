#pragma once

#include "imgui.h"
#include <vector>
#include "AnimLayer.hpp"

class AnimManager
{
    protected:
        ImVec2 canvasSize = ImVec2(1280, 720);
        unsigned int framesPerSecond = 24;
        std::vector<AnimLayer*> layers = {};
        AnimLayer* selectedLayer = nullptr;
        AnimCell* selectedCell = nullptr;

        unsigned int seekedFrame = 0;
        float delta = 0;
        bool playbackEnabled = false;

    public:
        static AnimManager* get();

        ImVec2 getCanvasSize();
        void setCanvasSize(ImVec2 size);

        AnimLayer* addLayer();
        void removeLayer(AnimLayer* layer);

        void selectLayer(AnimLayer* layer);
        AnimLayer* getSelectedLayer();

        void selectCell(AnimCell* cell);
        AnimCell* getSelectedCell();

        unsigned int getCurrentFrame();
        void setCurrentFrame(int frame);

        void setPlaybackEnabled(bool playback);
        bool isPlaybackEnabled();

        void updatePlayback();

        const std::vector<AnimLayer*>& getLayers();
        unsigned int getMaxFrames();

        std::vector<AnimCell*> getDisplayedCells(unsigned int frame);
};