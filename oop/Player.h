#ifndef PLAYER_H
#define PLAYER_H

#include "Paddle.h"

class Player {
public:
    Paddle paddle;

    virtual void update(float dt, float ballY, bool, bool) = 0;
    virtual ~Player() {}
};

#endif
