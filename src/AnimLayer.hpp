#pragma once

#include "AnimCell.hpp"
#include <map>

class AnimLayer
{
    protected:
        std::map<unsigned int, AnimCell*> cells = {};
    
    public:
        bool hasCell(unsigned int frame);

        AnimCell* addCell(unsigned int frame);
        AnimCell* getCell(unsigned int frame);
        void delCell(unsigned int frame);

        unsigned int getLastCellPos();

        AnimCell* getDisplayedCell(unsigned int frame);
};