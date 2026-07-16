#pragma once
#include <graphics.h>

// 游戏窗口尺寸
const int WIDTH = 800;
const int HEIGHT = 300;

// 物理与位置常量
const int GROUND_Y = 260;      // 地面高度 (与原代码一致)
const int DINO_Y_OFFSET = 5;  // 恐龙Y轴向下偏移20像素
const int DINO_HEIGHT = 54;    // 恐龙图片高度 (50*54)
const float GRAVITY = 0.4f;    // 重力加速度
const float JUMP_SPEED = -10.0f; // 跳跃初速度 (计算后实际跳跃高度约 83 像素)
const float BASE_SPEED = 7.0f; // 初始背景滚动速度