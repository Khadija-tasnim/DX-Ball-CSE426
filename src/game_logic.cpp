#include "game_logic.h"
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

GameState state = MENU;
float paddleX = WIN_W / 2.f - 50.f, paddleY = 30.f, paddleW = 100.f;
float ballX, ballY, ballVX, ballVY, ballR = 8.f, baseSpeed = 3.0f, ballSpeed = baseSpeed;
bool  ballLaunched = false;
int   lives = 3, score = 0, hiScore = 0, menuSel = 0, lastTimeTick = 0;
float gameTime = 0.f, speedTimer = 0.f;
Block blocks[ROWS][COLS];
std::vector<Perk> perks;

void initBlocks() {
    PerkType pt[3] = {PERK_LIFE, PERK_SPEED, PERK_WIDE};
    for (int r=0; r<ROWS; r++)
        for (int c=0; c<COLS; c++) {
            blocks[r][c].x = BLOCK_START_X + c*(BLOCK_W+BLOCK_PAD);
            blocks[r][c].y = BLOCK_START_Y - r*(BLOCK_H+BLOCK_PAD);
            blocks[r][c].w = BLOCK_W; blocks[r][c].h = BLOCK_H;
            blocks[r][c].alive = true; blocks[r][c].color = r%6;
            int rnd = rand()%10;
            blocks[r][c].perk = (rnd<2) ? pt[rand()%3] : PERK_NONE;
        }
}

void resetBall() {
    ballX = paddleX + paddleW/2.f;
    ballY = paddleY + 12.f + ballR + 1.f;
    float angle = 3.14159265f/4.f + (rand()%30-15)*3.14159265f/180.f;
    ballVX = ballSpeed*cosf(angle); ballVY = ballSpeed*sinf(angle);
    ballLaunched = false;
}

void startGame() {
    lives=3; score=0; gameTime=0.f; speedTimer=0.f; ballSpeed=baseSpeed;
    paddleW=100.f; paddleX=WIN_W/2.f-paddleW/2.f;
    perks.clear(); initBlocks(); resetBall();
    state=PLAYING; lastTimeTick=glutGet(GLUT_ELAPSED_TIME);
}

bool circleRect(float cx, float cy, float r, float rx, float ry, float rw, float rh) {
    float nx = cx<rx ? rx : (cx>rx+rw ? rx+rw : cx);
    float ny = cy<ry ? ry : (cy>ry+rh ? ry+rh : cy);
    float dx=cx-nx, dy=cy-ny;
    return dx*dx+dy*dy < r*r;
}

int circleRectSide(float cx, float cy, float r, float rx, float ry, float rw, float rh) {
    if(!circleRect(cx,cy,r,rx,ry,rw,rh)) return 0;
    float ot=(cy+r)-ry, ob=(ry+rh)-(cy-r), ol=(cx+r)-rx, orr=(rx+rw)-(cx-r);
    return (std::min(ot,ob) < std::min(ol,orr)) ? 1 : 2;
}

void spawnPerk(float x, float y, PerkType t) {
    Perk p; p.x=x; p.y=y; p.vy=-1.0f; p.type=t; p.alive=true;
    perks.push_back(p);
}

void applyPerk(PerkType t) {
    switch(t) {
        case PERK_LIFE: lives++; score+=50; break;
        case PERK_SPEED:
            ballSpeed = std::min(ballSpeed+0.8f, 5.f);
            { float m=sqrtf(ballVX*ballVX+ballVY*ballVY);
              if(m>0){ballVX=ballVX/m*ballSpeed; ballVY=ballVY/m*ballSpeed;} }
            score+=30; break;
        case PERK_WIDE: paddleW=std::min(paddleW+30.f,200.f); score+=20; break;
        default: break;
    }
}

int countAlive() {
    int n=0;
    for(int r=0;r<ROWS;r++) for(int c=0;c<COLS;c++) if(blocks[r][c].alive) n++;
    return n;
}

void update() {
    if(state!=PLAYING) return;
    int now=glutGet(GLUT_ELAPSED_TIME);
    float dt=(now-lastTimeTick)/1000.f; lastTimeTick=now;
    gameTime+=dt; speedTimer+=dt;

    if(speedTimer>=15.f) {
        speedTimer=0.f;
        ballSpeed=std::min(ballSpeed+0.2f,6.f);
        float m=sqrtf(ballVX*ballVX+ballVY*ballVY);
        if(m>0&&ballLaunched){ballVX=ballVX/m*ballSpeed;ballVY=ballVY/m*ballSpeed;}
    }

    if(!ballLaunched){ballX=paddleX+paddleW/2.f; return;}

    ballX+=ballVX; ballY+=ballVY;
    if(ballX-ballR<0){ballX=ballR; ballVX=fabsf(ballVX);}
    if(ballX+ballR>WIN_W){ballX=WIN_W-ballR; ballVX=-fabsf(ballVX);}
    if(ballY+ballR>WIN_H){ballY=WIN_H-ballR; ballVY=-fabsf(ballVY);}

    if(ballY-ballR<0) {
        lives--;
        if(lives<=0){if(score>hiScore)hiScore=score; state=GAME_OVER;}
        else resetBall();
        return;
    }

    if(circleRect(ballX,ballY,ballR,paddleX,paddleY,paddleW,12.f)) {
        ballVY=fabsf(ballVY);
        float rel=(ballX-paddleX)/paddleW-0.5f;
        ballVX=ballSpeed*sinf(rel*2.f);
        float m=sqrtf(ballVX*ballVX+ballVY*ballVY);
        if(m>0){ballVX=ballVX/m*ballSpeed;ballVY=ballVY/m*ballSpeed;}
        if(ballVY<0.3f)ballVY=0.3f;
    }

    for(int r=0;r<ROWS;r++) for(int c=0;c<COLS;c++) {
        Block& b=blocks[r][c]; if(!b.alive)continue;
        int side=circleRectSide(ballX,ballY,ballR,b.x,b.y,b.w,b.h);
        if(side){b.alive=false; score+=10+r*5;
            if(b.perk!=PERK_NONE)spawnPerk(b.x+b.w/2,b.y,b.perk);
            if(side==1)ballVY=-ballVY; else ballVX=-ballVX;}
    }

    for(auto& p:perks){if(!p.alive)continue; p.y+=p.vy;
        if(p.y<0){p.alive=false;continue;}
        if(p.x>paddleX&&p.x<paddleX+paddleW&&p.y<paddleY+12.f&&p.y>paddleY)
        {applyPerk(p.type); p.alive=false;}}

    if(countAlive()==0){if(score>hiScore)hiScore=score; state=WIN;}
}