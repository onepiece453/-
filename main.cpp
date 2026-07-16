#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <Windows.h> 
#include "Game.h" 

using namespace std;

IMAGE img_dino_stand;
IMAGE img_dino_run1;
IMAGE img_dino_run2;
IMAGE img_ground;
IMAGE img_obs1;
IMAGE img_obs2;
IMAGE img_bird_up;
IMAGE img_bird_down;
IMAGE img_gameover;
IMAGE img_restart;

void initResources() {
    loadimage(&img_dino_stand, _T("resources\\Dino_stand.png"));
    loadimage(&img_dino_run1, _T("resources\\Dino1.png"));
    loadimage(&img_dino_run2, _T("resources\\Dino2.png"));
    loadimage(&img_ground, _T("resources\\Ground.png"));
    loadimage(&img_obs1, _T("resources\\obs1.png"));
    loadimage(&img_obs2, _T("resources\\obs2.png"));
    loadimage(&img_bird_up, _T("resources\\bird1.png"));
    loadimage(&img_bird_down, _T("resources\\bird2.png"));
    loadimage(&img_gameover, _T("resources\\GameOver.png"));
    loadimage(&img_restart, _T("resources\\restart.png"));
}

int main() {
    initgraph(WIDTH, HEIGHT);
    BeginBatchDraw();
    initResources();

    Game game;
    game.setResources(img_dino_stand, img_dino_run1, img_dino_run2, img_ground,
        img_obs1, img_obs2, img_bird_up, img_bird_down,
        img_gameover, img_restart);

    int rW = img_restart.getwidth();
    int rH = img_restart.getheight();
    int restartBtnX = (WIDTH - rW) / 2;
    int restartBtnY = (HEIGHT - rH) / 2 + 40;
    RECT restartRect = { restartBtnX, restartBtnY, restartBtnX + rW, restartBtnY + rH };

    bool prevSpace = false;
    bool prevUp = false;

    while (true) {
        bool curSpace = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
        bool curUp = (GetAsyncKeyState(VK_UP) & 0x8000) != 0;

        if ((curSpace && !prevSpace) || (curUp && !prevUp)) {
            game.onSpacePressed();
        }

        // 更新上一帧的按键状态
        prevSpace = curSpace;
        prevUp = curUp;

        ExMessage msg;
        while (peekmessage(&msg, EM_MOUSE)) {
            if (msg.message == WM_LBUTTONDOWN) {
                if (game.isGameOver() &&
                    msg.x >= restartRect.left && msg.x <= restartRect.right &&
                    msg.y >= restartRect.top && msg.y <= restartRect.bottom) {
                    game.restartGame();
                }
            }
        }
        //逻辑更新
        game.update();
        //画面绘制
        game.render();
        FlushBatchDraw();

        Sleep(16);
    }

    EndBatchDraw();
    closegraph();
    return 0;
}