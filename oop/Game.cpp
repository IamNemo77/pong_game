#include <Windows.h>
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")
#include "Game.h"
#include <string>
#include <cstdlib>
#include "Player.h"
#include "Player2.h"
#include "Computer.h"

// Constructor
Game::Game() : leftScore(0), rightScore(0), run(true), state(GameState::MENU), lastState(GameState::MENU) {
    renderer.initBuffer();
    ball.init(renderer.width / 2.0f, renderer.height / 2.0f, 800.0f);
    multiplayerMusicPlaying=false;

    //mciSendString("open \"hit.wav\" type waveaudio alias hit", NULL, 0, NULL);
    //mciSendString("open \"miss.wav\" type waveaudio alias miss", NULL, 0, NULL);

    hTitleFont = CreateFont(45, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, TEXT("Courier New"));

    hMenuFont = CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, TEXT("Courier New"));

    hScoreFont = CreateFont(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, TEXT("Courier New"));

    hGameOverFont = CreateFont(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, TEXT("Courier New"));
    
    leftPlayer = new Computer();
    rightPlayer = new Player2();
}

Game::~Game() {
    DeleteObject(hTitleFont);
    DeleteObject(hMenuFont);
    DeleteObject(hScoreFont);
    DeleteObject(hGameOverFont);
    
    delete leftPlayer;
    delete rightPlayer;
}

// Update game objects
void Game::update(float dt) {

    if (wPressed || sPressed) {
        Computer* leftAI = dynamic_cast<Computer*>(leftPlayer);
        if(leftAI) leftAI->isAI = false; // switch to player control
        leftPlayerControlled = true; // for game over messages     
        if (!scoresReset)
        {
            leftScore=0;
            rightScore=0;
            scoresReset=true;
        }
    }

    // Update left paddle
    Computer* leftAI = dynamic_cast<Computer*>(leftPlayer);
    if(leftAI) leftAI->update(dt, ball.y, wPressed, sPressed);

    // Update right paddle
    Player2* human = dynamic_cast<Player2*>(rightPlayer);
    if(human) human->update(dt, ball.y, upPressed, downPressed);

    ball.update(dt,
        0.05f*renderer.width, 0.05f*renderer.width + 0.01f*renderer.width,
        leftPlayer->paddle.top*renderer.height, leftPlayer->paddle.bottom*renderer.height,
        0.95f*renderer.width - 0.01f*renderer.width, 0.95f*renderer.width,
        rightPlayer->paddle.top*renderer.height, rightPlayer->paddle.bottom*renderer.height,
        renderer.width, renderer.height,
        leftScore, rightScore);
}

// Draw paddles and ball
void Game::draw() {
    renderer.drawBackground();
    renderer.drawBall(ball);
    renderer.drawScaledRect(0.05f, leftPlayer->paddle.top, 0.05f+0.01f, leftPlayer->paddle.bottom, 0xFFFFFFFF);
    renderer.drawScaledRect(0.95f-0.01f, rightPlayer->paddle.top, 0.95f, rightPlayer->paddle.bottom, 0xFFFFFFFF);
    drawScores();
    
    if (leftPlayerControlled)
    {
        renderer.drawText(L"Player 2", renderer.width/2 + 315, renderer.height/2-30 , hMenuFont, RGB(255,255,255));
        renderer.drawText(L"Player 1", renderer.width/2 - 420, renderer.height/2-30 , hMenuFont, RGB(255,255,255));
    }
    else{
        renderer.drawText(L"Player", renderer.width/2 + 340, renderer.height/2-30 , hMenuFont, RGB(255,255,255));
        renderer.drawText(L"Computer", renderer.width/2 - 420, renderer.height/2 -30, hMenuFont, RGB(255,255,255));
    }
}

void Game::drawScores() {
    
    int xOffset = 50; 
    int yOffset = 50; 

    std::wstring left = std::to_wstring(leftScore);
    std::wstring right = std::to_wstring(rightScore);

    renderer.drawText(left, renderer.width / 2 - xOffset - 20, yOffset, hScoreFont, RGB(255,255,255));
    renderer.drawText(right, renderer.width / 2 + xOffset, yOffset, hScoreFont, RGB(255,255,255));
}

// Check if game over
void Game::checkGameOver() {
    const int WIN_SCORE = 10;
    if (leftScore >= WIN_SCORE) {
        if(leftPlayerControlled) {
            PlaySound(TEXT("victory.wav"), NULL, SND_FILENAME | SND_ASYNC);
            //mciSendString("open \"victory.wav\" type waveaudio alias victory", NULL, 0, NULL);
            //mciSendString("play victory from 0", NULL, 0, NULL);
            //mciSendString("close victory", NULL, 0, NULL);
        }
        if(!leftPlayerControlled) {
            PlaySound(TEXT("Elevatormusic.wav"), NULL, SND_FILENAME | SND_ASYNC);
            //mciSendString("open \"Elevatormusic.wav\" type waveaudio alias Elevatormusic", NULL, 0, NULL);
            //mciSendString("play Elevatormusic from 0", NULL, 0, NULL);
            //mciSendString("close Elevatormusic", NULL, 0, NULL);
        }
        state = GameState::GAME_OVER;
    }
    if (rightScore >= WIN_SCORE) {
        PlaySound(TEXT("victory.wav"), NULL, SND_FILENAME | SND_ASYNC);
        //mciSendString("open \"victory.wav\" type waveaudio alias victory", NULL, 0, NULL);
        //mciSendString("play victory from 0", NULL, 0, NULL);
        //mciSendString("close victory", NULL, 0, NULL);
        state = GameState::GAME_OVER;
    }
}

// Draw Game Over screen
void Game::drawGameOver() {
    renderer.drawBackground();

    std::wstring winner; 
    if(leftScore>=10){
        if(leftPlayerControlled) winner=L"Player 1 Wins!";
        else winner= L"Computer Wins!";
    }else if(rightScore>=10){
        if(!leftPlayerControlled) winner=L"Player _ Wins!";
        else winner=L"Player 2 Wins!";
    }
    
    renderer.drawText(winner, renderer.width/2 - 112, renderer.height/2 - 50, hGameOverFont, RGB(255,255,255));

    std::wstring instruction = L"Press ENTER to return to Menu";
    renderer.drawText(instruction, renderer.width/2 - 190, renderer.height/2 + 50, hMenuFont, RGB(255,255,255));
}

// Draw Menu
void Game::drawMenu() {
    renderer.drawBackground();
    
    renderer.drawText(L"Pong Game", renderer.width/2 - 105, renderer.height/3, hTitleFont, RGB(255,255,255));
    renderer.drawText(L"Press ENTER to Start", renderer.width/2 - 132, renderer.height/2 + 10, hMenuFont, RGB(255,255,255));
    renderer.drawText(L"Press ESC to Quit", renderer.width/2 - 110, renderer.height/2 + 50, hMenuFont, RGB(255,255,255));
    renderer.drawText(L"Press W or S to Enter the Multiplayer Mode once the game is started", renderer.width/2 - 437, renderer.height/2 + 150, hMenuFont, RGB(255,255,255));
}

void Game::reset() {
    // Reset scores
    leftScore = 0;
    rightScore = 0;

    // Reset paddles
    leftPlayer->paddle.top = 0.2f;
    leftPlayer->paddle.bottom = 0.6f;
    rightPlayer->paddle.top = 0.2f;
    rightPlayer->paddle.bottom = 0.6f;

    // Reset ball to center
    ball.init(renderer.width / 2.0f, renderer.height / 2.0f, 800.0f);

    //Reset AI
    Computer* leftAI = dynamic_cast<Computer*>(leftPlayer);
    if(leftAI) leftAI->isAI = true;
    leftPlayerControlled = false;
    multiplayerMusicPlaying = false;

    // Reset game state
    state = GameState::MENU;

}
