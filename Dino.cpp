#include "Dino.h"

Dino::Dino()
    : m_x(30), m_y(GROUND_Y - DINO_HEIGHT + DINO_Y_OFFSET), m_vy(0), m_isJumping(false), m_frameCounter(0) {
}

void Dino::Jump() {
    if (!m_isJumping) {
        m_vy = JUMP_SPEED;
        m_isJumping = true;
    }
}

void Dino::Update() {
    // 跳跃物理逻辑
    if (m_isJumping) {
        m_vy += GRAVITY;
        m_y += m_vy;
        
        if (m_y >= GROUND_Y - DINO_HEIGHT + DINO_Y_OFFSET) {
            m_y = GROUND_Y - DINO_HEIGHT + DINO_Y_OFFSET;
            m_isJumping = false;
            m_vy = 0;
        }
    }
    // 跑步动画帧计数自增
    m_frameCounter++;
}

void Dino::Draw(const IMAGE& img_stand, const IMAGE& img_run1, const IMAGE& img_run2, bool isGameStarted) const {
    // 如果在跳跃，或者游戏还没开始，一直播放站立图
    if (m_isJumping || !isGameStarted) {
        putimage((int)m_x, (int)m_y, &img_stand);
    }
    else {
        // 游戏开始且未跳跃时，交替播放跑步图 (每 6 帧切换一次)
        if ((m_frameCounter / 6) % 2 == 0) {
            putimage((int)m_x, (int)m_y, &img_run1);
        }
        else {
            putimage((int)m_x, (int)m_y, &img_run2);
        }
    }
}