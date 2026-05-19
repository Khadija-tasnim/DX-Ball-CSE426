#include "renderer.h"
#include <GL/glut.h>
#include <cmath>
#include <sstream>
#include <vector>

extern float blockColors[6][3];

void drawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x,y); glVertex2f(x+w,y); glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();
}

void drawRectOutline(float x, float y, float w, float h) {
    glBegin(GL_LINE_LOOP);
    glVertex2f(x,y); glVertex2f(x+w,y); glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();
}

void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=36;i++){float a=i*2.f*3.14159265f/36.f; glVertex2f(cx+cosf(a)*r,cy+sinf(a)*r);}
    glEnd();
}

void renderText(float x, float y, const std::string& s, void* font) {
    glRasterPos2f(x,y);
    for(char c:s) glutBitmapCharacter(font,c);
}

std::string intToStr(int v){std::ostringstream ss; ss<<v; return ss.str();}

struct Star{float x,y,r,brightness;};
static std::vector<Star> menuStars;
static bool starsInit=false;

void initStars(){if(starsInit)return; starsInit=true;
    for(int i=0;i<120;i++){Star s; s.x=rand()%WIN_W; s.y=rand()%WIN_H;
        s.r=0.5f+(rand()%3)*0.5f; s.brightness=0.3f+(rand()%7)*0.1f; menuStars.push_back(s);}}

void drawMenuButton(float cx, float cy, float w, float h, const std::string& label, bool hl) {
    float x=cx-w/2.f, y=cy-h/2.f;
    glColor4f(0,0,0,0.5f); drawRect(x+3,y-3,w,h);
    glColor3f(hl?0.18f:0.10f, hl?0.55f:0.12f, hl?1.0f:0.28f); drawRect(x,y,w,h);
    glColor4f(1,1,1,hl?0.25f:0.08f); drawRect(x+2,y+h-5,w-4,4);
    glColor3f(hl?0.45f:0.25f, hl?0.80f:0.30f, hl?1.0f:0.55f);
    glLineWidth(2.f); drawRectOutline(x,y,w,h); glLineWidth(1.f);
    glColor3f(1,1,1); float tw=label.size()*9.f; renderText(cx-tw/2.f,cy-6.f,label);
}

void drawMenu() {
    initStars();
    glBegin(GL_QUADS);
    glColor3f(0.02f,0.02f,0.10f); glVertex2f(0,0); glVertex2f(WIN_W,0);
    glColor3f(0.05f,0.03f,0.18f); glVertex2f(WIN_W,WIN_H); glVertex2f(0,WIN_H);
    glEnd();
    for(auto& s:menuStars){glColor3f(s.brightness,s.brightness,s.brightness+0.1f); drawCircle(s.x,s.y,s.r);}
    
    float bc[3][3]={{0.7f,0.15f,0.15f},{0.8f,0.45f,0.05f},{0.55f,0.10f,0.75f}};
    for(int c=0;c<14;c++){float bx=c*58.f-4.f;
        for(int row=0;row<2;row++){float by=row==0?WIN_H-28:8; float*cl=bc[c%3];
            glColor3f(cl[0],cl[1],cl[2]); drawRect(bx,by,52,20);
            glColor4f(1,1,1,0.15f); drawRect(bx+2,by+17,48,3);
            glColor3f(cl[0]*0.5f,cl[1]*0.5f,cl[2]*0.5f); drawRectOutline(bx,by,52,20);}}
    
    glColor4f(0.05f,0.05f,0.25f,0.85f); drawRect(140,430,520,90);
    glColor3f(0.20f,0.40f,0.90f); glLineWidth(2.f); drawRectOutline(140,430,520,90); glLineWidth(1.f);
    glColor3f(0.40f,0.60f,1.0f); drawRectOutline(144,434,512,82);
    glColor3f(1.0f,0.85f,0.10f); renderText(220,482,"D X   B A L L",GLUT_BITMAP_TIMES_ROMAN_24);
    glColor3f(0.55f,0.75f,1.0f); renderText(255,450,"B r e a k o u t   A d v e n t u r e",GLUT_BITMAP_HELVETICA_12);
    
    glColor4f(0.60f,0.45f,0.0f,0.35f); drawRect(270,400,260,26);
    glColor3f(0.3f,0.22f,0.0f); drawRectOutline(270,400,260,26);
    glColor3f(1.0f,0.85f,0.20f); renderText(295,408,"BEST SCORE:  "+intToStr(hiScore));
    drawMenuButton(400,340,220,42,"  PLAY GAME",menuSel==0);
    drawMenuButton(400,285,220,42,"    QUIT",menuSel==1);
    glColor3f(0.45f,0.45f,0.60f);
    renderText(295,248,"Use  W/S  or  Arrow Keys  to select",GLUT_BITMAP_HELVETICA_12);
    renderText(330,230,"Press  ENTER  or  S  to confirm",GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.20f,0.25f,0.45f); glBegin(GL_LINES); glVertex2f(150,220); glVertex2f(650,220); glEnd();
    glColor4f(0.06f,0.06f,0.18f,0.85f); drawRect(150,100,500,112);
    glColor3f(0.20f,0.25f,0.45f); drawRectOutline(150,100,500,112);
    glColor3f(0.70f,0.80f,1.0f); renderText(165,195,"HOW TO PLAY",GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.65f,0.65f,0.75f);
    renderText(165,175,"Mouse / Arrow Keys   Move Paddle",GLUT_BITMAP_HELVETICA_12);
    renderText(165,157,"Space / Left Click   Launch Ball",GLUT_BITMAP_HELVETICA_12);
    renderText(165,139,"P                   Pause Game",GLUT_BITMAP_HELVETICA_12);
    renderText(165,121,"ESC                 Return to Menu",GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.90f,0.70f,1.0f); renderText(430,195,"POWERUPS",GLUT_BITMAP_HELVETICA_12);
    glColor3f(1.f,0.4f,0.7f); drawRect(430,174,14,10);
    glColor3f(0.75f,0.75f,0.85f); renderText(450,175,"Extra Life",GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.2f,0.9f,1.f); drawRect(430,156,14,10);
    renderText(450,157,"Speed Up",GLUT_BITMAP_HELVETICA_12);
    glColor3f(1.f,0.7f,0.2f); drawRect(430,138,14,10);
    renderText(450,139,"Wide Paddle",GLUT_BITMAP_HELVETICA_12);
}

void drawHUD() {
    glColor3f(0.9f,0.9f,0.9f);
    renderText(10,10,"Lives: "+intToStr(lives)); renderText(180,10,"Score: "+intToStr(score));
    renderText(380,10,"Time: "+intToStr((int)gameTime)+"s"); renderText(550,10,"Hi: "+intToStr(hiScore));
    glColor3f(0.7f,0.9f,0.7f); renderText(680,10,"Spd:"+intToStr((int)ballSpeed),GLUT_BITMAP_HELVETICA_12);
}

void drawPerkIcon(float x, float y, PerkType t) {
    float sz=8.f;
    switch(t){case PERK_LIFE:glColor3f(1.f,0.4f,0.7f);break;case PERK_SPEED:glColor3f(0.2f,0.9f,1.f);break;case PERK_WIDE:glColor3f(1.f,0.7f,0.2f);break;default:return;}
    drawRect(x-sz,y-sz/2,sz*2,sz);
}

void drawGame() {
    glClearColor(0.04f,0.04f,0.12f,1.f); glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.3f,0.3f,0.4f); glBegin(GL_LINES); glVertex2f(0,35); glVertex2f(WIN_W,35); glEnd();
    for(int r=0;r<ROWS;r++)for(int c=0;c<COLS;c++){Block& b=blocks[r][c]; if(!b.alive)continue;
        float*col=blockColors[b.color]; glColor3f(col[0],col[1],col[2]); drawRect(b.x,b.y,b.w,b.h);
        glColor4f(1,1,1,0.3f); drawRect(b.x+2,b.y+b.h-5,b.w-4,3);
        glColor3f(col[0]*0.5f,col[1]*0.5f,col[2]*0.5f); drawRectOutline(b.x,b.y,b.w,b.h);
        if(b.perk!=PERK_NONE){glColor3f(1,1,1);renderText(b.x+2,b.y+4,"*",GLUT_BITMAP_HELVETICA_12);}}
    for(auto& p:perks){if(!p.alive)continue; drawPerkIcon(p.x,p.y,p.type);}
    glColor3f(0.5f,0.8f,1.f); drawRect(paddleX,paddleY,paddleW,12.f);
    glColor3f(0.8f,1.f,1.f); drawRect(paddleX+4,paddleY+9,paddleW-8,2);
    glColor3f(1.f,1.f,1.f); drawCircle(ballX,ballY,ballR);
    glColor4f(0.6f,0.8f,1.f,0.4f); drawCircle(ballX,ballY,ballR+3);
    if(!ballLaunched){glColor3f(0.8f,0.8f,0.3f);renderText(WIN_W/2-80,paddleY+25,"Press SPACE to launch!",GLUT_BITMAP_HELVETICA_12);}
    drawHUD();
    if(state==PAUSED){glColor4f(0,0,0,0.5f);drawRect(0,0,WIN_W,WIN_H);glColor3f(1.f,0.9f,0.2f);renderText(340,320,"PAUSED",GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(0.9f,0.9f,0.9f);renderText(310,280,"Press P to Resume",GLUT_BITMAP_HELVETICA_18);renderText(310,250,"Press ESC for Menu",GLUT_BITMAP_HELVETICA_18);}
}

void drawGameOver() {
    glClearColor(0.08f,0.02f,0.02f,1.f);glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.f,0.3f,0.3f);renderText(300,370,"GAME OVER",GLUT_BITMAP_TIMES_ROMAN_24);
    glColor3f(0.9f,0.9f,0.9f);renderText(290,320,"Score: "+intToStr(score));renderText(290,290,"Hi-Score: "+intToStr(hiScore));
    renderText(290,250,"Time: "+intToStr((int)gameTime)+"s");glColor3f(0.4f,1.f,0.5f);renderText(290,200,"[R] Play Again    [ESC] Menu");
}

void drawWin() {
    glClearColor(0.02f,0.10f,0.04f,1.f);glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.3f,1.f,0.4f);renderText(290,380,"YOU WIN!",GLUT_BITMAP_TIMES_ROMAN_24);
    glColor3f(1.f,0.9f,0.2f);renderText(250,330,"Score: "+intToStr(score));renderText(250,300,"Hi-Score: "+intToStr(hiScore));
    renderText(250,270,"Time: "+intToStr((int)gameTime)+"s");glColor3f(0.6f,0.9f,1.f);renderText(250,220,"[R] Play Again    [ESC] Menu");
}