#pragma once
#include "Dino.h"
#include "Background.h"
#include "Obstacle.h" // 【新增】

class Game {
private:
    Dino m_dino;
    Background m_bg;
    ObstacleManager m_obsManager;

    bool m_isStarted; // 标记游戏是否已开始
    bool m_isGameOver;

    // 图片指针（用于传参到渲染函数）
    const IMAGE* m_img_stand;
    const IMAGE* m_img_run1;
    const IMAGE* m_img_run2;
    const IMAGE* m_img_ground;
    const IMAGE* m_img_obs1;
    const IMAGE* m_img_obs2;
    const IMAGE* m_img_bird_up;
    const IMAGE* m_img_bird_down;

    const IMAGE* m_img_gameover;
    const IMAGE* m_img_restart;
    RECT m_restartBtnRect{}; // 【修正】使用 {} 进行默认初始化，消除未初始化警告

    // 分数与计时
    int m_currentScore;
    int m_highScore;
    int m_frameCounter;

    bool checkCollision() const;

public:
    Game();

    void setResources(const IMAGE& stand, const IMAGE& run1, const IMAGE& run2, const IMAGE& ground,
        const IMAGE& obs1, const IMAGE& obs2, const IMAGE& birdUp, const IMAGE& birdDown,
        const IMAGE& gameover, const IMAGE& restart);

    void onSpacePressed(); // 处理空格键输入
    void restartGame();
    void update();
    void render() const;

    //供 main.cpp 鼠标点击判断使用
    RECT getRestartRect() const { return m_restartBtnRect; }
    bool isGameOver() const { return m_isGameOver; }
};