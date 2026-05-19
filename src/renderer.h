#ifndef RENDERER_H
#define RENDERER_H

#include "game_logic.h"
#include <string>

void drawRect(float x, float y, float w, float h);
void drawRectOutline(float x, float y, float w, float h);
void drawCircle(float cx, float cy, float r);
void renderText(float x, float y, const std::string& s, void* font = GLUT_BITMAP_HELVETICA_18);
std::string intToStr(int v);

void drawMenu();
void drawGame();
void drawGameOver();
void drawWin();
void drawHUD();
void initStars();

#endif