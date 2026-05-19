#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <vector>
#include "constants.h"

enum GameState { MENU, PLAYING, PAUSED, GAME_OVER, WIN };
enum PerkType  { PERK_NONE, PERK_LIFE, PERK_SPEED, PERK_WIDE };

struct Block {
    float x, y, w, h;
    bool  alive;
    int   color;
    PerkType perk;
};

struct Perk {
    float x, y, vy;
    PerkType type;
    bool  alive;
};

extern GameState state;
extern float paddleX, paddleY, paddleW;
extern float ballX, ballY, ballVX, ballVY, ballR, baseSpeed, ballSpeed;
extern bool  ballLaunched;
extern int   lives, score, hiScore, menuSel, lastTimeTick;
extern float gameTime, speedTimer;
extern Block blocks[ROWS][COLS];
extern std::vector<Perk> perks;

void initBlocks();
void resetBall();
void startGame();
void update();
void spawnPerk(float x, float y, PerkType t);
void applyPerk(PerkType t);
int  countAlive();
bool circleRect(float cx, float cy, float r, float rx, float ry, float rw, float rh);
int  circleRectSide(float cx, float cy, float r, float rx, float ry, float rw, float rh);

#endif