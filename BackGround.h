#pragma once
#include "Config.h"

class Background {
private:
    float m_offsetX;     // 地面偏移量
    float m_cloud1X;     // 云朵1 X坐标
    float m_cloud2X;     // 云朵2 X坐标

public:
    Background();
    void Update(float speed);
    void Draw(const IMAGE& img_ground) const;
};