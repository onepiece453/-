#pragma once
#include <vector>
#include "Config.h"

enum ObstacleType {
    CACTUS_OBS1,  // 41*43
    CACTUS_OBS2,  // 32*60
    BIRD          // 飞鸟 54*33 / 54*38
};

struct Obstacle {
    float x;             // 左上角 X 坐标
    float bottomY;       // 底部 Y 坐标 (用于碰撞和精确贴图对齐)
    float w, h;          // 图片宽高
    ObstacleType type;
    bool active;
};

class ObstacleManager {
private:
    std::vector<Obstacle> m_obstacles;

    const IMAGE* m_img_obs1;
    const IMAGE* m_img_obs2;
    const IMAGE* m_img_bird_up;
    const IMAGE* m_img_bird_down;

    float m_nextSpawnTimer; // 生成计时器
    float m_minSpawnGap;    // 最小间距 200
    float m_maxSpawnGap;    // 最大间距 350

    // 生成一组障碍物（包含紧挨着的组合）
    void spawnGroup();
    float m_lastGroupRightX;

public:
    ObstacleManager();
    void setImages(const IMAGE& obs1, const IMAGE& obs2, const IMAGE& birdUp, const IMAGE& birdDown);
    void update(float speed, int frameCounter);
    void draw(int frameCounter) const;

    void clear() { m_obstacles.clear(); }
    const std::vector<Obstacle>& getObstacles() const { return m_obstacles; }
};