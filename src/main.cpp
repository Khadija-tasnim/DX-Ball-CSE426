#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "game_logic.h"
#include "renderer.h"

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    switch(state){case MENU:drawMenu();break;case PLAYING:case PAUSED:drawGame();break;case GAME_OVER:drawGameOver();break;case WIN:drawWin();break;}
    glutSwapBuffers();
}

void idle(){static int lf=0;int n=glutGet(GLUT_ELAPSED_TIME);if(n-lf<16)return;lf=n;update();glutPostRedisplay();}

void reshape(int w,int h){glViewport(0,0,w,h);glMatrixMode(GL_PROJECTION);glLoadIdentity();gluOrtho2D(0,WIN_W,0,WIN_H);glMatrixMode(GL_MODELVIEW);}

void keyboard(unsigned char key,int,int){
    switch(key){
        case 'w':case 'W':if(state==MENU)menuSel=(menuSel+1)%2;break;
        case 's':case 'S':if(state==MENU){menuSel=(menuSel+1)%2;}break;
        case '\r':case '\n':if(state==MENU){if(menuSel==0)startGame();else exit(0);}break;
        case 'r':case 'R':if(state==GAME_OVER||state==WIN)startGame();break;
        case 'p':case 'P':if(state==PLAYING)state=PAUSED;else if(state==PAUSED){state=PLAYING;lastTimeTick=glutGet(GLUT_ELAPSED_TIME);}break;
        case ' ':if(state==PLAYING&&!ballLaunched){ballLaunched=true;ballVY=ballSpeed*sinf(3.14159265f/3.f);ballVX=ballSpeed*cosf(3.14159265f/3.f);}break;
        case 27:if(state==PLAYING||state==PAUSED||state==GAME_OVER||state==WIN)state=MENU;else exit(0);break;
        case 'q':case 'Q':exit(0);
    }
}

void specialKeys(int key,int,int){if(state!=PLAYING)return;float s=18.f;if(key==GLUT_KEY_LEFT)paddleX=std::max(0.f,paddleX-s);if(key==GLUT_KEY_RIGHT)paddleX=std::min((float)WIN_W-paddleW,paddleX+s);if(!ballLaunched)ballX=paddleX+paddleW/2.f;}

void mouseMotion(int x,int y){if(state!=PLAYING)return;paddleX=x-paddleW/2.f;if(paddleX<0)paddleX=0;if(paddleX+paddleW>WIN_W)paddleX=WIN_W-paddleW;if(!ballLaunched)ballX=paddleX+paddleW/2.f;}

void mouseClick(int button,int bs,int,int){if(state==PLAYING&&button==GLUT_LEFT_BUTTON&&bs==GLUT_DOWN&&!ballLaunched){ballLaunched=true;ballVY=ballSpeed*sinf(3.14159265f/3.f);ballVX=ballSpeed*cosf(3.14159265f/3.f);}}

int main(int argc,char** argv){
    srand((unsigned)time(nullptr));
    glutInit(&argc,argv);glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);glutInitWindowSize(WIN_W,WIN_H);glutCreateWindow("DX Ball - CSE 426");
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(display);glutReshapeFunc(reshape);glutIdleFunc(idle);glutKeyboardFunc(keyboard);glutSpecialFunc(specialKeys);glutPassiveMotionFunc(mouseMotion);glutMouseFunc(mouseClick);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();gluOrtho2D(0,WIN_W,0,WIN_H);glMatrixMode(GL_MODELVIEW);
    glutMainLoop();return 0;
}