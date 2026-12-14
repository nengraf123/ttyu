#pragma once

#include "lib.hpp"

class ttyu {
public:
    void loop();

private:
    void vert(std::string& sum, int px, int py);
    void frag(std::string& sum, int x1, int y1, int x2, int y2);
    void rotatePoint(int x, int y, double cx, double cy, double cosA, double sinA,
                     int& rx, int& ry);
    void parseInput(const char* data, std::size_t len);
    std::string background();
    void Init();
    void Close();

    int terminalWidth = 80;
    int terminalHeight = 24;
    int x = 0, y = 0;

    int mouseX_ = -1;
    int mouseY_ = -1;
    bool mouseVisible_ = false;
    bool mouseDown_ = false;
    bool quit_ = false;
    std::string input_;
    int mousePx_ = -1;
    int mousePy_ = -1;
    int cellPixelWidth_ = 0;
    int cellPixelHeight_ = 0;
};
