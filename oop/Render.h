#ifndef RENDER_H
#define RENDER_H

#include <Windows.h>
#include "Ball.h"

class Render {
public:
    int width, height;
    void* memory;

    HDC hMemDC = nullptr;
    HBITMAP hBitmap = nullptr;
    BITMAPINFO bitmap_info={};

    Render() : width(1280), height(720) {}

    void initBuffer();


    void drawBackground();

    void drawBall(Ball& ball);
    void drawScaledRect(float x0, float y0, float x1, float y1, unsigned int color);
    void drawText(const std::wstring& text, int x, int y, HFONT font, COLORREF color);
};

#endif
