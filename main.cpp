#include <GL/glut.h>
#include <stdlib.h>
#include <cmath>
#include "vector.h"


#define PI 3.14159265358979323

static int slices = 16;
static int stacks = 16;

int N =10;

/* GLUT callback Handlers */

static void resize(int width, int height)
{
    const float ar = (float) width / (float) height;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-ar, ar, -2.0, 2.0, 2.0, 10.0);

    glMatrixMode(GL_MODELVIEW);

}

float  ConvAnguloARadianes(float angulo)
{
    return 2*PI*angulo/360.0;

}

void DibujarLinea(Vector p0, Vector p1)
{
    glBegin(GL_LINES);
        glVertex2f(p0.x, p0.y);
        glVertex2f(p1.x, p1.y);
    glEnd();
}

void DibujarArbol(float longTronco, int nivel, Vector p0, float angulo)
{
    if (nivel <= 0) return;

    float anguloRad = ConvAnguloARadianes(angulo);

    Vector p1;
    p1.x = p0.x + longTronco*cos(anguloRad);
    p1.y = p0.y + longTronco*sin(anguloRad);

    if (nivel == 1){
        //glColor3b(41,158,47);
        glColor3b(0,255,0);
        DibujarLinea( p0, p1);
    }
    else { //nivel > 1
        glColor3b(41,158,47);
        //glColor3b(136,99,85);
        DibujarLinea( p0,  p1);

        //Dibuja sub arbol izquierda
        DibujarArbol(longTronco*0.9, nivel-1, p1, angulo+10);
        //Dibuja sub arbol derecho
        DibujarArbol(longTronco*0.9, nivel-1, p1, angulo-10);
    }
}



static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity() ;
    gluLookAt(0.0, 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    Vector p0(0,-1,0);
    DibujarArbol(1, N, p0, 90);

    glFlush();

    glutSwapBuffers();
}


static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27 :
        case 'q':
            exit(0);
            break;

        case '+':
            N++;
            break;

        case '-':

                N--;

            break;
    }

    glutPostRedisplay();
}

/* Program entry point */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitWindowSize(1024,1024);
    glutInitWindowPosition(10,10);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Arbol");

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);

    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);

    glutMainLoop();

    return EXIT_SUCCESS;
}
