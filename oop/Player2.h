#ifndef PLAYER2_H
#define PLAYER2_H

#include "Player.h"
#include <Windows.h>

class Player2 : public Player {
public:

    void update(float dt, float ballY, bool upPressed, bool downPressed) override {
        if (upPressed) paddle.moveUp(dt);
        if (downPressed) paddle.moveDown(dt);
    }
};

#endif
