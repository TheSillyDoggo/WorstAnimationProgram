#pragma once

#include <GL/gl.h>
#include "imgui.h"
#include <vector>

struct PixelData
{
    unsigned int x, y;
    unsigned char r, g, b, a;
};

class AnimCell
{
    protected:
        GLuint texture;
        std::vector<unsigned char> data;
        int width = 0;
        int height = 0;

    public:
        AnimCell();
        ~AnimCell();

        ImTextureID getTexture();

        void setPixels(std::vector<PixelData> data);
        void fillPixels(ImVec2 from, ImVec2 to, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
};