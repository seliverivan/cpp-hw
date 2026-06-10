#pragma once
#include "Vec2.h"

// Ball
constexpr double BALL_DEFAULT_RADIUS = 8.0;
static const Vec2 BALL_DEFAULT_LAUNCH_VEL(150.0, -300.0);

// Platform
constexpr double PLATFORM_MIN_WIDTH = 40.0;
constexpr double PLATFORM_MAX_WIDTH = 200.0;
constexpr double PLATFORM_SIZE_UP_FACTOR = 1.2;
constexpr double PLATFORM_SIZE_DOWN_FACTOR = 0.8;
constexpr double PLATFORM_ANGLE_FACTOR = 1.2;

// Blocks layout
constexpr double BLOCK_HEIGHT = 20.0;
constexpr double BLOCKS_START_Y = 50.0;

// Ball speed modifiers
constexpr double BALL_SPEED_UP_FACTOR = 1.2;
constexpr double BALL_SPEED_DOWN_FACTOR = 0.8;
constexpr double MAX_BALL_SPEED = 800.0;
constexpr double MIN_BALL_SPEED = 100.0;

// Bonuses
constexpr int RANDOM_TRAJ_MIN_MS = 2000;
constexpr int RANDOM_TRAJ_MAX_MS = 5000;
constexpr double SPEED_UP_FACTOR = 1.2;     
constexpr double MAX_SPEED_AFTER_BOOST = 1000.0;

// Rules
constexpr int PHYSICS_SUBSTEPS = 4;
constexpr double MAX_DT = 0.025;
constexpr int MAX_MISSES = 3;

// Window
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

// Model constructor consts
constexpr double PLATFORM_INIT_WIDTH = 120.0;
constexpr double PLATFORM_INIT_HEIGHT = 20.0;
constexpr double PLATFORM_INIT_SPEED = 500.0;
constexpr double PLATFORM_OFFSET_X_FROM_CENTER = 60.0;   
constexpr double PLATFORM_OFFSET_Y_FROM_BOTTOM = 40.0;   

// Level geometry (createLevel)
constexpr int EASY_ROWS = 3;
constexpr int EASY_COLS = 6;
constexpr int NORMAL_ROWS = 5;
constexpr int NORMAL_COLS = 8;
constexpr int HARD_ROWS = 7;
constexpr int HARD_COLS = 10;

// Random trajectory fallback speed
constexpr double MIN_SPEED_FOR_RANDOM_TRAJ = 50.0;
constexpr double DEFAULT_SPEED_FOR_RANDOM_TRAJ = 200.0;

// Circle drawing
constexpr int CIRCLE_SEGMENTS = 32;

// Minimum radius for drawing (clamp)
constexpr double MIN_DRAW_RADIUS = 5.0;
constexpr double DEFAULT_DRAW_RADIUS = 8.0;   
 
// Angle distribution
constexpr double MIN_ANGLE_IN_DISTRIB = 15.0;
constexpr double MAX_ANGLE_IN_DISTRIB = 75.0;