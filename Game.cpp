#include "Game.h"
#include <tchar.h> 

Game::Game()
    : m_isStarted(false), m_isGameOver(false),
    m_img_stand(nullptr), m_img_run1(nullptr), m_img_run2(nullptr), m_img_ground(nullptr),
    m_img_obs1(nullptr), m_img_obs2(nullptr), m_img_bird_up(nullptr), m_img_bird_down(nullptr),
    m_img_gameover(nullptr), m_img_restart(nullptr),
    m_currentScore(0), m_highScore(0), m_frameCounter(0) {
}

void Game::setResources(const IMAGE& stand, const IMAGE& run1, const IMAGE& run2, const IMAGE& ground,
    const IMAGE& obs1, const IMAGE& obs2, const IMAGE& birdUp, const IMAGE& birdDown,
    const IMAGE& gameover, const IMAGE& restart) {
    m_img_stand = &stand;
    m_img_run1 = &run1;
    m_img_run2 = &run2;
    m_img_ground = &ground;

    m_img_obs1 = &obs1;
    m_img_obs2 = &obs2;
    m_img_bird_up = &birdUp;
    m_img_bird_down = &birdDown;
    m_obsManager.setImages(obs1, obs2, birdUp, birdDown);

    m_img_gameover = &gameover;
    m_img_restart = &restart;
}

void Game::onSpacePressed() {
    if (!m_isStarted && !m_isGameOver) {
        m_isStarted = true;
        m_currentScore = 0;
        m_frameCounter = 0;
    }
    else if (m_isGameOver) {
        restartGame();      // 如果游戏已结束，按下空格直接重开
    }
    else {
        m_dino.Jump();
    }
}

void Game::restartGame() {
    m_isGameOver = false;
    m_isStarted = false;     // 回到等待开始状态
    m_currentScore = 0;
    m_frameCounter = 0;
    m_dino = Dino();         // 重置恐龙坐标
    m_bg = Background();     // 重置背景偏移
    m_obsManager.clear();    // 清除所有障碍物
}

bool Game::checkCollision() const {
    float dX = m_dino.getX();
    float dY = m_dino.getY();

    RECT dinoRect = { (int)dX + 12, (int)dY + 10, (int)dX + 54 - 10, (int)dY + 54 - 10 };

    for (const auto& obs : m_obsManager.getObstacles()) {
        RECT obsRect = { 0 };
        if (obs.type == CACTUS_OBS1) {
            obsRect = { (int)obs.x + 5, (int)(obs.bottomY - obs.h) + 5, (int)obs.x + 41 - 5, (int)obs.bottomY - 5 };
        }
        else if (obs.type == CACTUS_OBS2) {
            obsRect = { (int)obs.x + 5, (int)(obs.bottomY - obs.h) + 5, (int)obs.x + 32 - 5, (int)obs.bottomY - 5 };
        }
        else if (obs.type == BIRD) {
            int h = 38;
            obsRect = { (int)obs.x + 5, (int)(obs.bottomY - h) + 5, (int)obs.x + 54 - 5, (int)obs.bottomY - 5 };
        }

        if (dinoRect.left < obsRect.right && dinoRect.right > obsRect.left &&
            dinoRect.top < obsRect.bottom && dinoRect.bottom > obsRect.top) {
            return true;
        }
    }
    return false;
}

void Game::update() {
    if (m_isStarted && !m_isGameOver) {
        m_bg.Update(BASE_SPEED);
        m_dino.Update();

        m_frameCounter++;
        if (m_frameCounter % 1 == 0) {
            m_currentScore++;
            if (m_currentScore > m_highScore) {
                m_highScore = m_currentScore;
            }
        }

        m_obsManager.update(BASE_SPEED, m_frameCounter);

        if (checkCollision()) {
            m_isGameOver = true;
        }
    }
}

void Game::render() const {
    cleardevice();
    setfillcolor(WHITE);
    solidrectangle(0, 0, WIDTH, HEIGHT);

    m_bg.Draw(*m_img_ground);
    m_obsManager.draw(m_frameCounter);
    m_dino.Draw(*m_img_stand, *m_img_run1, *m_img_run2, m_isStarted);

    TCHAR scoreText[50];
    _stprintf_s(scoreText, 50, _T("HI %05d  %05d"), m_highScore, m_currentScore);

    settextcolor(BLACK);
    setbkmode(TRANSPARENT);
    settextstyle(30, 0, _T("Arial"));
    outtextxy(WIDTH - 220, 30, scoreText);

    if (!m_isStarted && !m_isGameOver) {
        settextstyle(40, 0, _T("Arial"));
        outtextxy(WIDTH / 2 - 160, HEIGHT / 2 + 20, _T("按 [空格键] 开始游戏"));
    }

    if (m_isGameOver) {
        //绘制 Game Over 图片居中
        int gW = m_img_gameover->getwidth();
        int gH = m_img_gameover->getheight();
        putimage((WIDTH - gW) / 2, (HEIGHT - gH) / 2 - 30, m_img_gameover);

        //绘制重启按钮
        int rW = m_img_restart->getwidth();
        int rH = m_img_restart->getheight();
        int btnX = (WIDTH - rW) / 2;
        int btnY = (HEIGHT - rH) / 2 + 40;
        putimage(btnX, btnY, m_img_restart);
    }
}