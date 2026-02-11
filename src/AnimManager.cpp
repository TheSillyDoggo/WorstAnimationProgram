#include "AnimManager.hpp"

AnimManager* AnimManager::get()
{
    static AnimManager* instance = nullptr;

    if (!instance)
        instance = new AnimManager();

    return instance;
}

ImVec2 AnimManager::getCanvasSize()
{
    return canvasSize;
}

void AnimManager::setCanvasSize(ImVec2 size)
{
    this->canvasSize = size;
}

AnimLayer* AnimManager::addLayer()
{
    auto l = new AnimLayer();

    layers.push_back(l);

    return l;
}

void AnimManager::removeLayer(AnimLayer* layer)
{

}

const std::vector<AnimLayer*>& AnimManager::getLayers()
{
    return layers;
}

void AnimManager::selectLayer(AnimLayer* layer)
{
    this->selectedLayer = layer;
}

AnimLayer* AnimManager::getSelectedLayer()
{
    return selectedLayer;
}

void AnimManager::selectCell(AnimCell* cell)
{
    this->selectedCell = cell;
}

AnimCell* AnimManager::getSelectedCell()
{
    return selectedCell;
}

std::vector<AnimCell*> AnimManager::getDisplayedCells(unsigned int frame)
{
    std::vector<AnimCell*> cells = {};

    for (auto& layer : layers)
    {
        if (auto cell = layer->getDisplayedCell(frame))
            cells.push_back(cell);
    }

    return cells;
}

unsigned int AnimManager::getCurrentFrame()
{
    return seekedFrame;
}

void AnimManager::setCurrentFrame(int frame)
{
    if (frame < 0)
        frame = getMaxFrames();

    if (frame > getMaxFrames() - 1)
        frame = 0;

    this->seekedFrame = frame;
}

void AnimManager::updatePlayback()
{
    if (ImGui::IsKeyPressed(ImGuiKey_Space))
        playbackEnabled = !playbackEnabled;

    if (ImGui::IsKeyPressed(ImGuiKey_Q))
        setCurrentFrame(seekedFrame - 1);

    if (ImGui::IsKeyPressed(ImGuiKey_E))
        setCurrentFrame(seekedFrame + 1);

    if (!playbackEnabled)
        return;

    delta += ImGui::GetIO().DeltaTime;
    if (delta > 1.0f / framesPerSecond)
    {
        delta -= (1.0f / framesPerSecond);
        setCurrentFrame(seekedFrame + 1);

        if (seekedFrame > getMaxFrames())
            setCurrentFrame(0);
    }
}

void AnimManager::setPlaybackEnabled(bool playback)
{
    this->playbackEnabled = playback;
}

bool AnimManager::isPlaybackEnabled()
{
    return this->playbackEnabled;
}

unsigned int AnimManager::getMaxFrames()
{
    unsigned int frames = 0;

    for (auto& layer : layers)
    {
        frames = std::max<unsigned int>(frames, layer->getLastCellPos());
    }

    return std::max<unsigned int>(24, frames + 2);
}