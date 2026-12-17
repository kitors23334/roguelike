#pragma once

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const float itemHeight = 32.f;
const float startY = 200.f;
const float pauseDelayf = 0.2f; // задержка

// import
extern int selectedIndex;
extern int score;
extern int reviveCount;
extern bool Menu_Start;
extern bool Menu_Restart;
extern bool Menu_death;
extern bool isGameStarted;
extern bool isTouchingLeft;
extern bool isTouchingRight;

extern int Alice;
extern int Bob;
extern int Carol;
extern int Dave;
extern int Eve;