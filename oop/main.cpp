#include <Windows.h>
#include "Game.h"
#include <string>
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")

// Global pointer to Game instance
Game* g_game = nullptr;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            g_game = (Game*)((LPCREATESTRUCT)lParam)->lpCreateParams;
        } break;

        case WM_SIZE: {
            if (!g_game) break;
            RECT rect;
            GetClientRect(hwnd, &rect);
            int newWidth  = rect.right - rect.left;
            int newHeight = rect.bottom - rect.top;
            if (newWidth <= 0 || newHeight <= 0) break;
            g_game->renderer.width = rect.right - rect.left;
            g_game->renderer.height = rect.bottom - rect.top;
            g_game->renderer.initBuffer();
        } break;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            

            ValidateRect(hwnd, NULL);
            
            return 0; 
        }

        case WM_DESTROY: {
            if (g_game) g_game->run = false;
            PostQuitMessage(0);
            return 0;
        }

        case WM_KEYDOWN:
            if (!g_game) break;
            switch (wParam) {
                case VK_UP: g_game->upPressed = true; break;
                case VK_DOWN: g_game->downPressed = true; break;
                case 0x57: // W
                case 0x53: // S
                    g_game->wPressed = (wParam == 0x57);
                    g_game->sPressed = (wParam == 0x53);

                    if (!g_game->multiplayerMusicPlaying) {
                        if (g_game->state==GameState::PLAYING && (g_game->wPressed || g_game->sPressed))
                        {
                            PlaySound(TEXT("Monkeys.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
                            g_game->multiplayerMusicPlaying = true;
                        }
                        //mciSendString("open \"Monkeys.wav\" type waveaudio alias multiplayerBgm", NULL, 0, NULL);
                        //mciSendString("play multiplayerBgm repeat", NULL, 0, NULL);
                    }
                    break;

                case VK_RETURN:
                    //PlaySound(TEXT("enter.wav"), NULL, SND_FILENAME | SND_ASYNC);
                    if(g_game->state == GameState::MENU) {g_game->state = GameState::PLAYING; }
                    else if (g_game->state==GameState::GAME_OVER) {g_game->reset(); }
                    break;
                case VK_ESCAPE: 
                    //PlaySound(TEXT("enter.wav"), NULL, SND_FILENAME | SND_ASYNC);
                    g_game->run = false; 
                    break;
            }
            break;

        case WM_KEYUP:
            if(!g_game) break;
            switch (wParam) {
                case VK_UP: g_game->upPressed = false; break;
                case VK_DOWN: g_game->downPressed = false; break;
                case 0x57: g_game->wPressed = false; break;
                case 0x53: g_game->sPressed = false; break;
            }
            break;
        }
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int) {

    PlaySound(TEXT("DRIVE.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    //mciSendString("open \"DRIVE.wav\" type waveaudio alias bgm", NULL, 0, NULL);
    //mciSendString("play bgm repeat", NULL, 0, NULL);


    Game game;
    g_game = &game;

    // Create window class
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "PongClass";
    RegisterClass(&wc);

    // Create window
    HWND hwnd = CreateWindowEx(
        0, wc.lpszClassName, "Pong Game",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        game.renderer.width, game.renderer.height,
        nullptr, nullptr, hInst, &game
    );

    // Initialize ball after window exists
    game.ball.init(game.renderer.width / 2.0f, game.renderer.height / 2.0f, 800.0f);

    // Timing setup
    LARGE_INTEGER freq, lastTime;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&lastTime);

    while(game.run) {
        // Handle Windows messages
        MSG msg;
        while(PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);
        float dt = (float)(currentTime.QuadPart - lastTime.QuadPart) / (float)freq.QuadPart;
        lastTime = currentTime;
        if(dt > 0.05f) dt = 0.05f; // clamp large dt

        if (game.state == GameState::MENU && game.lastState != GameState::MENU) {
            PlaySound(TEXT("DRIVE.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
            //mciSendString("open \"DRIVE.wav\" type waveaudio alias bgm", NULL, 0, NULL);
            //mciSendString("play bgm repeat", NULL, 0, NULL);

            game.multiplayerMusicPlaying=false;
        }

        game.lastState = game.state;

        // Game state logic
        switch(game.state) {
            case GameState::MENU:       game.drawMenu(); break;
            case GameState::PLAYING:    game.update(dt); game.checkGameOver(); game.draw(); break;
            case GameState::GAME_OVER:  game.drawGameOver(); break;
        }

        HDC hdc = GetDC(hwnd);
        BitBlt(hdc, 0, 0, game.renderer.width, game.renderer.height, game.renderer.hMemDC, 0, 0, SRCCOPY);
        ReleaseDC(hwnd, hdc);

    }

    //mciSendString("close hit", NULL, 0, NULL);
    //mciSendString("close miss", NULL, 0, NULL);

    return 0;
}
