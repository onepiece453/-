#include "Background.h"

Background::Background()
    : m_offsetX(0), m_cloud1X(120.0f), m_cloud2X(650.0f) {
}

void Background::Update(float speed) {
    m_offsetX -= speed;
    m_cloud1X -= speed * 0.5f; // 云朵流动速度比地面慢，产生景深感
    m_cloud2X -= speed * 0.5f;

    // 云朵移出屏幕后，循环回到右侧
    if (m_cloud1X < -150) m_cloud1X = WIDTH + 150;
    if (m_cloud2X < -150) m_cloud2X = WIDTH + 150;
}

void Background::Draw(const IMAGE& img_ground) const {
    // 1. 绘制云朵（从你原有的代码提取，并加入了坐标变量）
    setfillcolor(LIGHTGRAY);
    // 云1
    fillcircle((int)m_cloud1X, 50, 25);
    fillcircle((int)m_cloud1X + 20, 35, 30);
    fillcircle((int)m_cloud1X + 40, 50, 25);
    fillcircle((int)m_cloud1X + 20, 55, 20);
    // 云2
    fillcircle((int)m_cloud2X, 80, 20);
    fillcircle((int)m_cloud2X + 20, 65, 25);
    fillcircle((int)m_cloud2X + 40, 80, 20);
    fillcircle((int)m_cloud2X + 20, 85, 15);

    // 2. 绘制地面（循环平铺）
    int w = img_ground.getwidth();
    int offset = (int)m_offsetX % w;
    // 从左侧多画一个图块，确保屏幕内绝对无缝
    for (int i = -w; i < WIDTH + w; i += w) {
        putimage(i + offset, GROUND_Y, &img_ground);
    }
}