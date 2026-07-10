#include <GL/glut.h>

#include <math.h>

#include <algorithm>

#include <vector>

#include <iostream>

#include <GL/gl.h>

#include <windows.h>

#include <cstdlib>



using namespace std;


vector<vector<bool>> building1Windows;
vector<vector<bool>> building2Windows;
vector<vector<bool>> building3Windows;
vector<vector<bool>> building4Windows;

// Global variables

float tree1= 3.0f;

float tree2= 10.0f;

float tree3= 17.0f;

float tree4= 24.0f;

float tree5= 31.0f;

float tree6= 38.0f;

float tree7= 45.0f;

float tree8= 52.0f;

float tree9= 59.0f;

float tree10= 66.0f;

float tree11= 73.0f;

float tree12= 80.0f;

float tree13= 87.0f;

float tree14= 94.0f;



float cloud1 = 20.0f;

float cloud2 = 75.0f;



float plane = 220;



float sun = 100.0f;

float moon = 200.0f;

float skyRed = 0.5f, skyGreen = 0.8f, skyBlue = 0.9f;

bool nightMode = false;



float boat1_x = 10.0f;

float boat2_x = 40.0f;

float boat3_x = 70.0f;



float car1_x = 10.0f;

float car2_x = 40.0f;

float car3_x = 70.0f;

GLfloat speed = 0.5f;

const float SPEED_CHANGE_FACTOR = 0.4f;



// Nuclear reactor variables

float smoke1_y = 45.0f;

float smoke2_y = 45.0f;

float smoke1_size = 1.0f;

float smoke2_size = 1.0f;

float smoke1_alpha = 0.7f;

float smoke2_alpha = 0.7f;



void initGL() {

    glClearColor(0.5f, 0.8f, 0.9f, 1.0f);

    glMatrixMode(GL_PROJECTION);

    gluOrtho2D(0.0, 100.0, 0.0, 100.0);

    glEnable(GL_BLEND);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

}



void circle(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy) {

    glBegin(GL_POLYGON);

    glVertex2f(cx, cy);

    for (int i = 0; i <= 360; i++) {

        float angle = i * 3.1416 / 180;

        float x = rx * cos(angle);

        float y = ry * sin(angle);

        glVertex2f((x + cx), (y + cy));

    }

    glEnd();

}



void drawRectangle(float x1, float y1, float x2, float y2) {

    glBegin(GL_QUADS);

    glVertex2f(x1, y1);

    glVertex2f(x2, y1);

    glVertex2f(x2, y2);

    glVertex2f(x1, y2);

    glEnd();

}



void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {

    glBegin(GL_TRIANGLES);

    glVertex2f(x1, y1);

    glVertex2f(x2, y2);

    glVertex2f(x3, y3);

    glEnd();

}



void drawtreeC(float x,float y, float length, float r) {

    glColor3f(0.36f, 0.25f, 0.20f);

    glRectf(x, 24.0f, x+1, 30.0f);

    glColor3f(0.0f, 1.0f, 0.0f);

    circle(5.0f, 5.0f, x+0.50f, 35.0f);

}



float angle = 0.0f;



void drawWheel(float x, float y) {

    glPushMatrix();

    glTranslatef(x, y, 0.0f);

    glRotatef(angle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.0f, 0.0f, 0.0f);



    glBegin(GL_POLYGON);

    const int num_segments = 30;

    for (int i = 0; i < num_segments; i++) {

        float theta = 2.0f * 3.14159f * float(i) / float(num_segments);

        float x_circle = 3.0f * cosf(theta);

        float y_circle = 3.0f * sinf(theta);

        glVertex2f(x_circle, y_circle);

    }

    glEnd();



    glPopMatrix();

}



void drawplane(float x,float y) {

    glColor3ub(212, 205, 187);

    drawRectangle(x-5, 82.0f, x+9, 87.0f);

    drawTriangle(x-9, 82.0f, x-5, 82.0f, x-5, 87.0f);

    drawTriangle(x-8, 83.0f, x-5, 83.0f, x-5, 86.0f);

    drawTriangle(x+9 , 82.0f, x+11, 87.0f, x+9, 87.0f);

    drawTriangle(x-5 , 84.0f, x-1, 84.0f, x+3, 73.0f);

    drawTriangle(x-5 , 84.0f, x-1, 84.0f, x+3, 95.0f);

    drawRectangle(x+9, 87.0f, x+10, 90.0f);

    glColor3ub(255, 215, 0);

    drawTriangle(x-8.0f, 83.0f, x-5, 83.0f, x-5, 86.0f);

}



void drawCar(float x, float y, float length, float height, float r, float g, float b) {

    glColor3f(r, g, b);

    glRectf(x, y, x + length + 2, y + height - 5);



    glColor3f(0.0f, 0.8f, 1.0f);

    glBegin(GL_POLYGON);

    glVertex2f(x + 3.0f, y + height / 2);

    glVertex2f(x + length - 3.0f, y + height / 2);

    glVertex2f(x + length - 7.0f, y + height);

    glVertex2f(x + 7.0f, y + height);

    glEnd();



    glColor3f(0.0f, 0.0f, 0.0f);

    glRectf(x + 10, y + 5, x + length - 9, y + height);

    glColor3f(1.0f, 1.0f, 0.0f);

    glRectf(x + 19, y + 3, x + length + 2, y + height - 5);



    drawWheel(x + 5.0f, y);

    drawWheel(x + length - 5.0f, y);

}



void drawboat(float x, float x1, float y1, float x2, float y2, float x3, float y3) {

    glColor3f(0.6f, 0.3f, 0.0f);

    drawRectangle(x1+x-5.0f, 10.0f, x1+x+5.0f, 16.0f);

    drawTriangle(x1+x-5.0f, 10.0f, x1+x-5.0f, 16.0f, x1+x-13.0f, 16.0f);

    drawTriangle(x1+x+5.0f, 10.0f, x1+x+5.0f, 16.0f, x1+x+13.0f, 16.0f);

    glColor3f(0.36f, 0.25f, 0.20f);

    drawTriangle(x1+x-3.0f, 22.0f, x1+x-3.0f, 16.0f, x1+x-6.0f, 16.0f);

    drawTriangle(x1+x+3.0f, 16.0f, x1+x+3.0f, 22.0f, x1+x+6.0f, 16.0f);

    glColor3f(0.0f, 0.0f, 0.0f);

    drawTriangle(x1+x-2.0f, 21.0f, x1+x-2.0f, 16.0f, x1+x-5.0f, 16.0f);

    drawTriangle(x1+x+2.0f, 16.0f, x1+x+2.0f, 21.0f, x1+x+5.0f, 16.0f);

    glColor3f(0.36f, 0.25f, 0.20f);

    drawRectangle(x1+x-3.0f, 16.0f, x1+x+3.0f,22.0f);

}



void drawsun(float x,float y, float length, float r) {

    glColor3f(1.0f, 1.0f, 0.0f);

    circle(5.0f, 5.0f, sun, 95.0f);

}



void drawMoon() {

    glColor3f(0.9f, 0.9f, 0.9f);

    circle(5.0f, 5.0f, moon, 95.0f);

}



void drawclouds(float x,float y, float length, float r) {

    if(nightMode) {

        glColor3f(0.7f, 0.7f, 0.8f);

    } else {

        glColor3f(1.0f, 1.0f, 1.0f);

    }

    circle(5.0f, 5.0f, length, 85);

    circle(5.0f, 4.0f, length-5, 85);

    circle(5.0f, 4.0f, length+5, 85);

}



void drawNuclearReactor(float x, float y, float smoke_y, float smoke_size, float smoke_alpha) {

    // Reactor base

    glColor3f(0.5f, 0.5f, 0.5f);

    drawRectangle(x, y, x + 8, y + 15);



    // Reactor dome

    glColor3f(0.7f, 0.7f, 0.8f);

    circle(4.0f, 6.0f, x + 4, y + 15);



    // Smoke

    glColor4f(0.8f, 0.8f, 0.8f, smoke_alpha);

    circle(3.0f * smoke_size, 2.0f * smoke_size, x + 4, y + 15 + smoke_y);

    circle(2.0f * smoke_size, 3.0f * smoke_size, x + 2, y + 18 + smoke_y);

    circle(2.0f * smoke_size, 3.0f * smoke_size, x + 6, y + 20 + smoke_y);



    // Cooling towers

    glColor3f(0.6f, 0.6f, 0.6f);

    drawRectangle(x - 5, y, x - 3, y + 20);

    drawRectangle(x + 11, y, x + 13, y + 20);



    // Details

    glColor3f(0.3f, 0.3f, 0.3f);

    for (float i = y + 2; i < y + 15; i += 3) {

        glRectf(x, i, x + 8, i + 0.5f);

    }

}



void drawCity() {

    // Ground/road

    glColor3f(0.3f, 0.3f, 0.3f);

    glRectf(0.0f, 0.0f, 100.0f, 20.0f);



    // Catwalk

    glColor3f(0.75f, 0.75f, 0.75f);

    glRectf(0.0f, 20.0f, 100.0f, 25.0f);



    glColor3f(0.0f, 0.5f, 0.0f);

    glRectf(0.0f, 23.0f, 100.0f, 25.0f);



    glColor3f(1.0f, 1.0f, 1.0f);

    for (float i = 0.0f; i < 100.0f; i += 10.0f) {

        glRectf(i, 9.0f, i + 5.0f, 11.0f);

    }



    // Buildings

    if (nightMode) {

        glColor3f(0.1f, 0.1f, 0.1f);

    } else {

        glColor3f(0.0f, 0.0f, 0.0f);

    }

    glRectf(0.0f, 25.0f, 16.0f, 70.0f);



    if (nightMode) {

        glColor3ub(100, 100, 100);

    } else {

        glColor3ub(169, 169, 169);

    }

    glRectf(0.0f, 25.0f, 0.5f, 70.0f);

    glRectf(16.0f, 25.0f, 16.5f, 80.0f);



    if (nightMode) {

        glColor3f(0.3f, 0.0f, 0.0f);

    } else {

        glColor3f(0.6f, 0.0f, 0.0f);

    }

    glRectf(16.0f, 25.0f, 31.0f, 90.0f);



    if (nightMode) {

        glColor3f(0.7f, 0.6f, 0.0f);

    } else {

        glColor3f(1.0f, 0.84f, 0.0f);

    }

    glRectf(31.0f, 25.0f, 51.0f, 80.0f);



    glColor3f(0.5f, 0.0f, 0.5f);

    glRectf(31.0f, 80.0f, 51.0f, 82.0f);



    if (nightMode) {

        glColor3f(0.5f, 0.3f, 0.1f);

    } else {

        glColor3f(0.8f, 0.5f, 0.2f);

    }

    glRectf(65.0f, 25.0f, 85.0f, 60.0f);



    glColor3f(0.2f, 0.2f, 0.2f);

    glRectf(56.0f, 80.0f, 59.0f, 95.0f);



    if (nightMode) {

        glColor3ub(100, 100, 100);

    } else {

        glColor3ub(192, 192, 192);

    }

    glRectf(55.0f, 25.0f, 60.0f, 80.0f);



    glColor3f(1.0f, 0.27f, 0.0f);

    glRectf(57.0f, 95.0f, 58.0f, 100.0f);



    if (nightMode) {

        glColor3ub(100, 100, 100);

    } else {

        glColor3ub(169, 169, 169);

    }

    glRectf(0.0f, 70.0f, 16.0f, 72.0f);

    glRectf(16.0f, 25.0f, 16.5f, 90.0f);

    glRectf(16.0f, 90.0f, 31.0f, 91.0f);

    glRectf(31.0f, 80.0f, 51.0f, 82.0f);

    glRectf(31.0f, 25.0f, 31.5f, 82.0f);

    glRectf(65.0f, 25.0f, 65.5f, 60.0f);

    glRectf(85.0f, 25.0f, 85.5f, 60.0f);

    glRectf(65.0f, 60.0f, 85.5f, 62.0f);



    // Windows

    if (nightMode) {
    glColor3f(1.0f, 1.0f, 0.8f);

    float x = 1.0f;
    for (size_t i = 0; i < building1Windows.size(); ++i, x += 3.0f) {
        float y = 30.0f;
        for (size_t j = 0; j < building1Windows[i].size(); ++j, y += 10.0f) {
            if (building1Windows[i][j]) {
                glRectf(x, y, x + 2.0f, y + 5.0f);
            }
        }
    }

    x = 17.0f;
    for (size_t i = 0; i < building2Windows.size(); ++i, x += 5.0f) {
        float y = 26.0f;
        for (size_t j = 0; j < building2Windows[i].size(); ++j, y += 8.0f) {
            if (building2Windows[i][j]) {
                glRectf(x, y, x + 2.0f, y + 5.0f);
            }
        }
    }

    x = 32.0f;
    for (size_t i = 0; i < building3Windows.size(); ++i, x += 5.0f) {
        float y = 26.0f;
        for (size_t j = 0; j < building3Windows[i].size(); ++j, y += 8.0f) {
            if (building3Windows[i][j]) {
                glRectf(x, y, x + 2.0f, y + 5.0f);
            }
        }
    }

    x = 66.0f;
    for (size_t i = 0; i < building4Windows.size(); ++i, x += 5.0f) {
        float y = 26.0f;
        for (size_t j = 0; j < building4Windows[i].size(); ++j, y += 8.0f) {
            if (building4Windows[i][j]) {
                glRectf(x, y, x + 2.0f, y + 5.0f);
            }
        }
    }
}



        else {

        glColor3f(1.0f, 1.0f, 0.0f);

        for (float x = 1.0f; x < 14.0f; x += 3.0f) {

            for (float y = 30.0f; y < 65.0f; y += 10.0f) {

                glRectf(x, y, x + 2.0f, y + 5.0f);

            }

        }



        for (float x = 17.0f; x < 30.0f; x += 5.0f) {

            for (float y = 26.0f; y < 89.0f; y += 8.0f) {

                glRectf(x, y, x + 2.0f, y + 5.0f);

            }

        }



        for (float x = 32.0f; x < 49.0f; x += 5.0f) {

            for (float y = 26.0f; y < 79.0f; y += 8.0f) {

                glRectf(x, y, x + 2.0f, y + 5.0f);

            }

        }



        for (float x = 66.0f; x < 84.0f; x += 5.0f) {

            for (float y = 26.0f; y < 55.0f; y += 8.0f) {

                glRectf(x, y, x + 2.0f, y + 5.0f);

            }

        }

    }



    // Draw sun or moon

    if (nightMode) {

        drawMoon();

    } else {

        drawsun(sun, 0.0, 0.0, 0.0);

    }



    drawclouds(0.0, 0.0, cloud1, 0.0);

    drawclouds(0.0, 0.0, cloud2, 0.0);

    drawplane(plane, 0.0f);



    // Draw nuclear reactors on the right side

    drawNuclearReactor(90.0f, 25.0f, smoke1_y, smoke1_size, smoke1_alpha);

    drawNuclearReactor(70.0f, 25.0f, smoke2_y, smoke2_size, smoke2_alpha);



    drawCar(car1_x, 5.0f, 20.0f, 10.0f, 1.0f, 0.0f, 0.0f);

    drawCar(car2_x, 5.0f, 20.0f, 10.0f, 0.0f, 0.0f, 1.0f);

    drawCar(car3_x, 5.0f, 20.0f, 10.0f, 0.0f, 1.0f, 0.0f);



    drawtreeC(tree1, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree2, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree3, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree4, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree5, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree6, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree7, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree8, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree9, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree10, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree11, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree12, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree13, 0.0f, 0.0f, 0.0f);

    drawtreeC(tree14, 0.0f, 0.0f, 0.0f);

}



void display() {

    glClear(GL_COLOR_BUFFER_BIT);



    if (nightMode) {

        glClearColor(0.1f, 0.1f, 0.2f, 1.0f);

    } else {

        glClearColor(skyRed, skyGreen, skyBlue, 1.0f);

    }



    glPushMatrix();

    drawCity();

    glPopMatrix();



    glFlush();

}



void update(int value) {

    sun -= speed;

    moon -= speed;



    if (sun < -20) sun = 120;

    if (moon < -20) moon = 120;



    // Update sky color based on sun/moon position

    if (!nightMode) {

        if (sun > 80 || sun < 20) { // Dawn/dusk

            skyRed = 0.8f;

            skyGreen = 0.6f;

            skyBlue = 0.4f;

        } else { // Daytime

            skyRed = 0.5f;

            skyGreen = 0.8f;

            skyBlue = 0.9f;

        }

    }



    cloud1 += speed;

    cloud2 += speed;

    if (cloud1 > 110) cloud1 = -20;

    if (cloud2 > 110) cloud2 = -20;



    car1_x += speed;

    car2_x += speed;

    car3_x += speed;

    if (car1_x > 100) car1_x = -20;

    if (car2_x > 100) car2_x = -20;

    if (car3_x > 100) car3_x = -20;



    plane -= 2 * speed;

    if (plane < -100) plane = 100;



    // Update wheel rotation

    angle += speed * 10;

    if (angle > 360) angle -= 360;



    // Update smoke animation

    smoke1_y += 0.1f;

    smoke2_y += 0.1f;

    smoke1_size += 0.005f;

    smoke2_size += 0.005f;

    smoke1_alpha -= 0.002f;

    smoke2_alpha -= 0.002f;



    if (smoke1_y > 30 || smoke1_alpha <= 0) {

        smoke1_y = 0;

        smoke1_size = 1.0f;

        smoke1_alpha = 0.7f;

    }

    if (smoke2_y > 30 || smoke2_alpha <= 0) {

        smoke2_y = 0;

        smoke2_size = 1.0f;

        smoke2_alpha = 0.7f;

    }



    glutPostRedisplay();

    glutTimerFunc(30, update, 0);

}



void handleMouse(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {

        speed += SPEED_CHANGE_FACTOR;

    }

    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {

        speed = std::max(0.0f, speed - SPEED_CHANGE_FACTOR);

    }



    if (speed > 3.0f) {

        speed = 3.0f;

    } else if (speed < 0.0f) {

        speed = 0.0f;

    }



    glutPostRedisplay();

}



void Keyboardpress(unsigned char key, int x, int y) {

    switch (key) {

        case ' ':

            speed = 0.0f;

            break;

        case 's':

            speed = 0.1f;

            break;

        case 'n':

        case 'N':

            nightMode = !nightMode;

            if (nightMode) {

                glClearColor(0.1f, 0.1f, 0.2f, 1.0f);

            } else {

                glClearColor(skyRed, skyGreen, skyBlue, 1.0f);

            }

            break;

        case 'r':

        case 'R':

            speed += 0.5f;

            if (speed > 3.0f) speed = 3.0f;

            break;

        default:

            break;

    }

    glutPostRedisplay();

}

void generateNightWindows() {
    building1Windows.clear();
    for (float x = 1.0f; x < 14.0f; x += 3.0f) {
        vector<bool> row;
        for (float y = 30.0f; y < 65.0f; y += 10.0f) {
            row.push_back(rand() % 3 == 0);
        }
        building1Windows.push_back(row);
    }

    building2Windows.clear();
    for (float x = 17.0f; x < 30.0f; x += 5.0f) {
        vector<bool> row;
        for (float y = 26.0f; y < 89.0f; y += 8.0f) {
            row.push_back(rand() % 3 == 0);
        }
        building2Windows.push_back(row);
    }

    building3Windows.clear();
    for (float x = 32.0f; x < 49.0f; x += 5.0f) {
        vector<bool> row;
        for (float y = 26.0f; y < 79.0f; y += 8.0f) {
            row.push_back(rand() % 3 == 0);
        }
        building3Windows.push_back(row);
    }

    building4Windows.clear();
    for (float x = 66.0f; x < 84.0f; x += 5.0f) {
        vector<bool> row;
        for (float y = 26.0f; y < 55.0f; y += 8.0f) {
            row.push_back(rand() % 3 == 0);
        }
        building4Windows.push_back(row);
    }
}

int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);

    glutInitWindowSize(960, 540);

    glutCreateWindow("City scenery with Nuclear Reactors");




    initGL();

    generateNightWindows();

    glutDisplayFunc(display);

    glutTimerFunc(30, update, 0);

    glutMouseFunc(handleMouse);

    glutKeyboardFunc(Keyboardpress);



    glutMainLoop();

    return 0;

}


