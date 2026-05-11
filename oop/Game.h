#ifndef GAME_H
#define GAME_H

#include "Ball.h"
#include "Paddle.h"
#include "Render.h"
#include "Player.h"
#include "Player2.h"
#include "Computer.h"

enum class GameState{MENU,PLAYING,GAME_OVER};

class Game {
public:

    Ball ball;
    Render renderer;
    Player* leftPlayer;
    Player* rightPlayer;

    bool run;
    bool upPressed = false;
    bool downPressed = false;
    bool wPressed = false;
    bool sPressed = false;
    bool leftPlayerControlled=false;
    bool multiplayerMusicPlaying=false;
    bool scoresReset=false;

    HFONT hTitleFont;
    HFONT hMenuFont;
    HFONT hScoreFont;
    HFONT hGameOverFont;

    GameState state;
    GameState lastState;

    int leftScore=0;
    int rightScore=0;

    Game();
    ~Game();

    void update(float dt);
    void draw();
    void checkGameOver();
    void drawMenu();
    void drawGameOver();
    void drawScores();

    void reset();
};

#endif
