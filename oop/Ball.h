#ifndef BALL_H
#define BALL_H

#include <random>
#include <cmath>

class Ball {
public:
    float x, y;
    float vx, vy;
    float radius;
    unsigned int color;

    Ball() : x(0), y(0), vx(0), vy(0), radius(10), color(0xFFFFFFFF) {}

    void init(float startX, float startY, float speed) {
        x = startX; y = startY;
        radius = 10;
        color = 0xFFFFFFFF;

        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dir(0,1);

        vx = (dir(rng) == 0 ? 1 : -1) * speed;
        vy = (dir(rng) == 0 ? 1 : -1) * speed;
    }

    void update(float dt,
                float leftX0, float leftX1, float leftY0, float leftY1,
                float rightX0, float rightX1, float rightY0, float rightY1,
                int screenW, int screenH,
                int& leftScore, int& rightScore) {
        x += vx * dt;
        y += vy * dt;

        if(y - radius < 0) { y = radius; vy *= -1; }
        if(y + radius > screenH) { y = screenH - radius; vy *= -1; }

        if(x - radius <= 0) { rightScore++;
            //PlaySound(TEXT("miss.wav"), NULL, SND_ASYNC | SND_NODEFAULT);
            //mciSendString("open \"miss.wav\" type waveaudio alias miss", NULL, 0, NULL);
            mciSendString("play miss from 0", NULL, 0, NULL);
            //mciSendString("close miss", NULL, 0, NULL);
            init(screenW/2.0f, screenH/2.0f, fabs(vx)); return; }
        if(x + radius >= screenW) { leftScore++;
            //PlaySound(TEXT("miss.wav"), NULL, SND_ASYNC | SND_NODEFAULT); 
            //mciSendString("open \"miss.wav\" type waveaudio alias miss", NULL, 0, NULL);
            //mciSendString("play miss from 0", NULL, 0, NULL);
            //mciSendString("close miss", NULL, 0, NULL);
            init(screenW/2.0f, screenH/2.0f, fabs(vx)); return; }

        // Left paddle collision
        if(x - radius <= leftX1 && x - radius >= leftX0 && y + radius >= leftY0 && y - radius <= leftY1) { 
            x = leftX1 + radius; vx *= -1; 
            //PlaySound(TEXT("hit.wav"), NULL, SND_ASYNC | SND_NODEFAULT);
            //mciSendString("open \"hit.wav\" type waveaudio alias hit", NULL, 0, NULL);
            //mciSendString("play hit from 0", NULL, 0, NULL);
            //mciSendString("close hit", NULL, 0, NULL);
        }

        // Right paddle collision
        if(x + radius >= rightX0 && x + radius <= rightX1 && y + radius >= rightY0 && y - radius <= rightY1) { 
            x = rightX0 - radius; vx *= -1;
            //PlaySound(TEXT("hit.wav"), NULL, SND_ASYNC | SND_NODEFAULT);
            //mciSendString("open \"hit.wav\" type waveaudio alias hit", NULL, 0, NULL);
            //mciSendString("play hit from 0", NULL, 0, NULL);
            //mciSendString("close hit", NULL, 0, NULL);
        }
    }
};

#endif
