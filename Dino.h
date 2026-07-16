#pragma once
#include "Config.h"

class Dino {
private:
    float m_x, m_y, m_vy;
    bool m_isJumping;
    int m_frameCounter; // 用于动画切换计数

public:
    Dino();
    void Jump();
    void Update();
    void Draw(const IMAGE& img_stand, const IMAGE& img_run1, const IMAGE& img_run2, bool isGameStarted) const;
    
    float getX() const { return m_x; }
    float getY() const { return m_y; }
};