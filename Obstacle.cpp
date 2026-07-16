#include "Obstacle.h"
#include <cstdlib>
#include <ctime>
#include <algorithm> 

ObstacleManager::ObstacleManager()
    : m_img_obs1(nullptr), m_img_obs2(nullptr), m_img_bird_up(nullptr), m_img_bird_down(nullptr),
    m_nextSpawnTimer(100.0f), m_minSpawnGap(280.0f), m_maxSpawnGap(400.0f),
    m_lastGroupRightX(0.0f) {
    srand((unsigned)time(NULL));
}

void ObstacleManager::setImages(const IMAGE& obs1, const IMAGE& obs2, const IMAGE& birdUp, const IMAGE& birdDown) {
    m_img_obs1 = &obs1;
    m_img_obs2 = &obs2;
    m_img_bird_up = &birdUp;
    m_img_bird_down = &birdDown;
}

void ObstacleManager::spawnGroup() {
    int typeRand = rand() % 3;
    float lastRightX = 0.0f; // 【记录】本组最后生成的物体的右边缘 X 坐标

    if (typeRand < 2) {
        // --- 生成地面障碍物 ---
        int count = rand() % 3 + 1;
        float currentX = (float)WIDTH;

        for (int i = 0; i < count; i++) {
            Obstacle obs;
            obs.type = (typeRand == 0) ? CACTUS_OBS1 : CACTUS_OBS2;
            obs.x = currentX;

            if (obs.type == CACTUS_OBS1) {
                obs.w = 41; obs.h = 43;
                obs.bottomY = (float)GROUND_Y + DINO_Y_OFFSET;
            }
            else {
                obs.w = 32; obs.h = 60;
                obs.bottomY = (float)GROUND_Y + DINO_Y_OFFSET;
            }
            obs.active = true;
            m_obstacles.push_back(obs);

            // 更新当前这一组的右端坐标
            lastRightX = obs.x + obs.w;
            currentX += obs.w + 5.0f;
        }
    }
    else {
        // --- 生成飞鸟障碍物 ---
        Obstacle obs;
        obs.type = BIRD;
        obs.w = 54;
        obs.x = (float)WIDTH;
        obs.active = true;

        int heightType = rand() % 3;
        if (heightType == 0) {
            obs.bottomY = (float)GROUND_Y;
        }
        else if (heightType == 1) {
            obs.bottomY = (float)(GROUND_Y - DINO_HEIGHT / 2);
        }
        else {
            obs.bottomY = (float)(GROUND_Y - DINO_HEIGHT - 5);
        }
        m_obstacles.push_back(obs);
        // 记录飞鸟的右端坐标
        lastRightX = obs.x + obs.w;
    }

    //保存这组的右边界供下一组计算用
    m_lastGroupRightX = lastRightX;

    //根据上一组的右边界，精确计算下一组所需的等待距离
    //基础间隔：200 ~ 350 像素
    float gap = m_minSpawnGap + (rand() % (int)(m_maxSpawnGap - m_minSpawnGap));
    //真实需要的等待距离 = 基础间隔 + 上一组比屏幕多出来的宽度
    float requiredDelay = gap + (m_lastGroupRightX - WIDTH);
    
    m_nextSpawnTimer = (requiredDelay > 0) ? requiredDelay : gap;
}

void ObstacleManager::update(float speed, int frameCounter) {
    // 1. 更新已存在的障碍物位置
    for (auto it = m_obstacles.begin(); it != m_obstacles.end(); ) {
        it->x -= speed;
        if (it->x + it->w < 0) {
            it = m_obstacles.erase(it); // 超出左边界则移出容器
        }
        else {
            ++it;
        }
    }

    // 2. 计时生成新的障碍物
    if (m_obstacles.empty()) {
        // 如果障碍物空了（初期），立刻生成一组，并给予 200 像素的提前量
        m_nextSpawnTimer = 0;
    }
    else {
        m_nextSpawnTimer -= speed; // 因为速度是 6，每帧减 6
    }

    if (m_nextSpawnTimer <= 0) {
        spawnGroup();
    }
}

void ObstacleManager::draw(int frameCounter) const {
    for (const auto& obs : m_obstacles) {
        if (!obs.active) continue;

        if (obs.type == CACTUS_OBS1) {
            // 地面障碍物1，底部对齐
            putimage((int)obs.x, (int)(obs.bottomY - obs.h), m_img_obs1);
        }
        else if (obs.type == CACTUS_OBS2) {
            // 地面障碍物2，底部对齐
            putimage((int)obs.x, (int)(obs.bottomY - obs.h), m_img_obs2);
        }
        else if (obs.type == BIRD) {
            // 飞鸟：根据 frameCounter 每 10 帧切换翅膀状态
            bool isUp = (frameCounter / 8) % 2 == 0;
            const IMAGE& img = isUp ? *m_img_bird_up : *m_img_bird_down;
            int h = isUp ? 33 : 38;
            // 底部对齐绘制
            putimage((int)obs.x, (int)(obs.bottomY - h), &img);
        }
    }
}