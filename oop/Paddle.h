#ifndef PADDLE_H
#define PADDLE_H

class Paddle {
public:
    float top = 0.2f;
    float bottom = 0.6f;
    float speed = 0.9f;   // Adjust speed as needed
    bool isAI = true;     // AI activated

    // Move functions now accept delta time
    void moveDown(float dt)   { top += speed * dt; bottom += speed * dt; clamp(); }
    void moveUp(float dt) { top -= speed * dt; bottom -= speed * dt; clamp(); }

    // AI function to follow the ball
    void followBall(float ballY, float dt) {
        float center = (top + bottom) / 2.0f;
        if(center > ballY) moveUp(dt);
        else if(center < ballY) moveDown(dt);
    }

private:
    void clamp() {
        if(top < 0) { bottom -= top; top = 0; }
        if(bottom > 1) { top -= (bottom - 1); bottom = 1; }
    }
};

#endif
