#define _CRT_SECURE_NO_WARNINGS
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <GL/freeglut.h>
#include <cmath>
#include <stdio.h>
GLuint grassTex, skyTex, rockTex, reliefTex;
float angleY = 0;

//loader textura
GLuint loadTexture(const char* filename)
{
    int width, height, channels;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 3);

    if (!data) {
        printf("NU gaseste: %s\n", filename);
        return 0;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0,
        GL_RGB, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    return texture;
}

// teren
void drawGround()
{
    glBindTexture(GL_TEXTURE_2D, grassTex);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(-50, 0, -50);
    glTexCoord2f(5, 0); glVertex3f(50, 0, -50);
    glTexCoord2f(5, 5); glVertex3f(50, 0, 50);
    glTexCoord2f(0, 5); glVertex3f(-50, 0, 50);
    glEnd();
}

// cer
void drawSkybox()
{
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, skyTex);
    glColor3f(1, 1, 1);

    float s = 60;

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(-s, 0, -s);
    glTexCoord2f(1, 0); glVertex3f(s, 0, -s);
    glTexCoord2f(1, 1); glVertex3f(s, s, -s);
    glTexCoord2f(0, 1); glVertex3f(-s, s, -s);
    glEnd();

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(-s, 0, s);
    glTexCoord2f(1, 0); glVertex3f(s, 0, s);
    glTexCoord2f(1, 1); glVertex3f(s, s, s);
    glTexCoord2f(0, 1); glVertex3f(-s, s, s);
    glEnd();

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(-s, 0, -s);
    glTexCoord2f(1, 0); glVertex3f(-s, 0, s);
    glTexCoord2f(1, 1); glVertex3f(-s, s, s);
    glTexCoord2f(0, 1); glVertex3f(-s, s, -s);
    glEnd();

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(s, 0, -s);
    glTexCoord2f(1, 0); glVertex3f(s, 0, s);
    glTexCoord2f(1, 1); glVertex3f(s, s, s);
    glTexCoord2f(0, 1); glVertex3f(s, s, -s);
    glEnd();

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(-s, s, -s);
    glTexCoord2f(1, 0); glVertex3f(s, s, -s);
    glTexCoord2f(1, 1); glVertex3f(s, s, s);
    glTexCoord2f(0, 1); glVertex3f(-s, s, s);
    glEnd();

    glEnable(GL_LIGHTING);
}

// relief
void drawRelief()
{
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, reliefTex);

    glPushMatrix();
    glTranslatef(15, 2, 5);   // poziție
    glScalef(6, 3, 6);        // mărime

    GLUquadric* q = gluNewQuadric();
    gluQuadricTexture(q, GL_TRUE);

    gluSphere(q, 1, 40, 40);   // deal texturat

    gluDeleteQuadric(q);

    glPopMatrix();

    glEnable(GL_LIGHTING);
}
// muntii
void drawMountains()
{
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, rockTex);

    glBegin(GL_TRIANGLES);

    // munte 1
    glTexCoord2f(0, 0);   glVertex3f(-40, 0, -45);
    glTexCoord2f(0.5, 1); glVertex3f(-20, 15, -45);
    glTexCoord2f(1, 0);   glVertex3f(0, 0, -45);

    // munte 2
    glTexCoord2f(0, 0);   glVertex3f(-10, 0, -45);
    glTexCoord2f(0.5, 1); glVertex3f(10, 18, -45);
    glTexCoord2f(1, 0);   glVertex3f(30, 0, -45);

    glEnd();

    glEnable(GL_LIGHTING);
}
// cerul iar propriu zis
void drawSky()
{
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, skyTex);

    float s = 80;

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0); glVertex3f(-s, -10, -s);
    glTexCoord2f(1, 0); glVertex3f(s, -10, -s);
    glTexCoord2f(1, 1); glVertex3f(s, 40, -s);
    glTexCoord2f(0, 1); glVertex3f(-s, 40, -s);

    glEnd();

    glEnable(GL_LIGHTING);
}
// display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    gluLookAt(20 * sin(angleY), 10, 20 * cos(angleY),
        0, 0, 0,
        0, 1, 0);

  // Ordinea in care trebuie sa fie
    drawSky();
    drawMountains();
    drawGround();
    drawRelief();

    glutSwapBuffers();
}

// reshape
void reshape(int w, int h)
{
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (float)w / h, 1, 200);

    glMatrixMode(GL_MODELVIEW);
}

// tastatura
void keyboard(unsigned char key, int x, int y)
{
    if (key == 'a') angleY -= 0.05f;
    if (key == 'd') angleY += 0.05f;
    glutPostRedisplay();
}

// MAIN
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 600);

    glutCreateWindow("Scena in cub - laborator");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);

    // lumina
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat lightPos[] = { 0,50,50,1 };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    grassTex = loadTexture("grass.bmp");
    skyTex = loadTexture("sky.bmp");
    rockTex = loadTexture("rock.bmp");
    reliefTex = loadTexture("relief.bmp");
   

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
   

    glutMainLoop();
    return 0;
}