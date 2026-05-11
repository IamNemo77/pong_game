#include "Render.h"

// Define the function outside with Render:: prefix
void Render::initBuffer() {
    if(hMemDC) DeleteDC(hMemDC);
    if(hBitmap) DeleteObject(hBitmap);

    hMemDC = CreateCompatibleDC(NULL);

    // Create a bitmap matching window size
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;   // top-down DIB
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    hBitmap = CreateDIBSection(hMemDC, &bmi, DIB_RGB_COLORS, &memory, NULL, 0);
    SelectObject(hMemDC, hBitmap);
}

void Render::drawBackground() {
    HBRUSH bgBrush = CreateSolidBrush(RGB(0,128,0)); // green court
    RECT rect = {0,0,width,height};
    FillRect(hMemDC, &rect, bgBrush);
    DeleteObject(bgBrush);

    // Draw middle line
    HBRUSH lineBrush = CreateSolidBrush(RGB(255,255,255));
    int lineY = height / 2;
    RECT lineRect = {0, lineY, width, lineY + 2};
    FillRect(hMemDC, &lineRect, lineBrush);
    DeleteObject(lineBrush);
}


// Draw a single ball
void Render::drawBall(Ball& ball) {
    Ellipse(hMemDC, (int)(ball.x - ball.radius), (int)(ball.y - ball.radius), (int)(ball.x + ball.radius), (int)(ball.y + ball.radius));
}

// Draw a rectangle using ratios
void Render::drawScaledRect(float x0_ratio, float y0_ratio, float x1_ratio, float y1_ratio, unsigned int color) {
    int x0 = (int)(x0_ratio * width);
    int y0 = (int)(y0_ratio * height);
    int x1 = (int)(x1_ratio * width);
    int y1 = (int)(y1_ratio * height);

    HBRUSH brush = CreateSolidBrush(RGB(
        (color >> 16) & 0xFF, 
        (color >> 8) & 0xFF, 
        color & 0xFF
    ));
    RECT rect = { x0, y0, x1, y1 };
    FillRect(hMemDC, &rect, brush);
    DeleteObject(brush);
}


void Render::drawText(const std::wstring& text, int x, int y, HFONT font, COLORREF color) {
    if(!hMemDC) return;

    HFONT oldFont = (HFONT)SelectObject(hMemDC, font);
    SetTextColor(hMemDC, color);
    SetBkMode(hMemDC, TRANSPARENT);
    TextOutW(hMemDC, x, y, text.c_str(), (int)text.size());
    SelectObject(hMemDC, oldFont);
}



