#include "AnimLayer.hpp"

bool AnimLayer::hasCell(unsigned int frame)
{
    return cells.contains(frame);
}

AnimCell* AnimLayer::addCell(unsigned int frame)
{
    if (hasCell(frame))
        return getCell(frame);

    auto cell = new AnimCell();
    cells[frame] = cell;
    return cell;
}

AnimCell* AnimLayer::getCell(unsigned int frame)
{
    if (!hasCell(frame))
        return nullptr;

    return cells[frame];
}

void AnimLayer::delCell(unsigned int frame)
{
    if (!hasCell(frame))
        return;

    auto cell = getCell(frame);
    delete cell;
    cells.erase(frame);
}

AnimCell* AnimLayer::getDisplayedCell(unsigned int frame)
{
    for (int i = frame; i >= 0; i--)
    {
        if (auto cell = getCell(i))
            return cell;
    }
    
    return nullptr;
}

unsigned int AnimLayer::getLastCellPos()
{
    unsigned int pos = 0;

    for (auto& cell : cells)
    {
        pos = std::max<unsigned int>(pos, cell.first);
    }

    return pos;
}