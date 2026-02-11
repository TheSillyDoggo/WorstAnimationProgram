#include "AnimCell.hpp"

AnimCell::AnimCell()
{
    width = 960;
    height = 540;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glBindTexture(GL_TEXTURE_2D, 0);

    std::vector<unsigned char> data(width * height * 4, 0);
    this->data = data;
}

AnimCell::~AnimCell()
{
    glDeleteTextures(1, &texture);
}

ImTextureID AnimCell::getTexture()
{
    return (ImTextureID)(intptr_t)texture;
}

void AnimCell::setPixels(std::vector<PixelData> data)
{
    for (auto& pixel : data)
    {
        if (pixel.x < 0 || pixel.x > width)
            continue;

        if (pixel.y < 0 || pixel.y > height)
            continue;

        unsigned int offset = (pixel.y * width + pixel.x) * 4;

        this->data[offset] = pixel.r;
        this->data[offset + 1] = pixel.g;
        this->data[offset + 2] = pixel.b;
        this->data[offset + 3] = pixel.a;
    }

    glBindTexture(GL_TEXTURE_2D, texture);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, this->data.data());
}

void AnimCell::fillPixels(ImVec2 from, ImVec2 to, unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    if (from.x > to.x)
    {
        auto f = to.x;
        to.x = from.x;
        from.x = f;
    }

    if (from.y > to.y)
    {
        auto f = to.y;
        to.y = from.y;
        from.y = f;
    }

    if (from.x < 0) from.x = 0;
    if (from.y < 0) from.y = 0;
    if (to.x < 0)   to.x = 0;
    if (to.y < 0)   to.y = 0;

    if (from.x > width) from.x = width;
    if (from.y > height) from.y = height;
    if (to.x > width) to.x = width;
    if (to.y > height) to.y = height;

    for (int y = from.y; y < to.y; y++)
    {
        unsigned int offset = (y * width + from.x) * 4;

        for (int x = from.x; x < to.x; x++)
        {
            data[offset + 0] = r;
            data[offset + 1] = g;
            data[offset + 2] = b;
            data[offset + 3] = a;

            offset += 4;
        }
    }

    glBindTexture(GL_TEXTURE_2D, texture);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, this->data.data());
}