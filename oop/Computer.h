#ifndef COMPUTER_H
#define COMPUTER_H

#include "Player.h"
#include <cstdlib>

class Computer : public Player {
public:

    bool isAI=true;

    void update(float dt, float ballY,bool upPressed=false, bool downPressed=false) override {
        if(isAI){
            float center = (paddle.top + paddle.bottom) / 2.0f;
            float targetY = ballY / 720.0f;
            float offset = ((rand() % 20) - 10) / 100.0f; 
            targetY+=offset;

            if (center < targetY) paddle.moveDown(dt);
            else if (center > targetY) paddle.moveUp(dt);
        }else{
            if (upPressed) paddle.moveUp(dt);
            if (downPressed) paddle.moveDown(dt);
        }
    }
};

#endif
