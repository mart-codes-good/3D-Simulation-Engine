#include <GL/glew.h> // window, input, OpenGL functions
#include <GLFW/glfw3.h> // modern OpenGL functons
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include "camera.h"
#include "collisionAABB.h"
#include "playerUI.h"
#include "maps.h"
#include "weapons.h"
#include "entity.h"
#include "model.h"

void updatePlayerPosition(Box *playerBox, Camera *cam){
    playerBox->minX = cam->posX - 0.3f;
    playerBox->maxX = cam->posX + 0.3f;
    playerBox->minY = cam->posY - 2.0f;
    playerBox->maxY = cam->posY;
    playerBox->minZ = cam->posZ - 0.3f;
    playerBox->maxZ = cam->posZ + 0.3f;
}

static bool hitsWall(Box player, Map *map){
    for(int i = 0; i < map->numGeo; i++)
        if(isCollide(player, map->geometry[i])) return true;
    return false;
}

// Standing target, hitbox matches the size of modelDrawBean
static void spawnTarget(float x, float z){
    Box hitbox;
    boxInit(&hitbox, x - 0.3f, x + 0.3f, 0.0f, 1.2f, z - 0.3f, z + 0.3f);
    createEntity((vec3){x, 0.6f, z}, (vec3){0, 0, 0}, hitbox, 100, 1, "target");
}

static void drawEntities(void){
    glColor3f(0.8f, 0.2f, 0.2f);
    for(int i = 0; i < MAX_ENTITIES; i++){
        if(entities[i].active != 1) continue;
        glPushMatrix();
        glTranslatef(entities[i].pos.x, entities[i].pos.y, entities[i].pos.z);
        modelDrawBean();
        glPopMatrix();
    }
}

int main(void){

    if (!glfwInit()) {
        printf("GLFW init failed!\n");
        return -1;
    }
    // Creates a windown
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Collision and FP Camera engine", NULL, NULL);

    if (!window) {
        printf("Window creation failed!\n");
        return -1;
    }

    glfwMakeContextCurrent(window); // Tell OpenGL to draw inside window
    if (glewInit() != GLEW_OK) {
        printf("GLEW init failed!\n");
        return -1;
    }

    // Initialize sound system once
    Sound globalSound;
    soundInit(&globalSound);


    // Initialize GLUT (needed for text rendering) OR ELSE WINDOW WILL CLOSE ITSELF RIGHT AFTER OPENING
    int argc = 1;
    char *argv[1] = { (char*)"App" };
    glutInit(&argc, argv);

    // Initialize player FP camera
    Camera cam;
    camInit(&cam, 0.0f, 2.0f, 5.0f, 6.0f, 90.0f, true);

    // Intialize player UI, stores hp and ammo
    playerUI playerUI;
    playerUiInit(&playerUI, 200, 4, 20); 

    // Also make the players collision/hitbox
    Box playerBox;
    boxInit(&playerBox,
        cam.posX - 0.3f, cam.posX + 0.3f,   // X: left to right
        cam.posY - 2.0f, cam.posY,          // Y: bottom to top (2 units tall)
        cam.posZ - 0.3f, cam.posZ + 0.3f    // Z: front to back
    );

    glEnable(GL_DEPTH_TEST);

    // Set the background color (dark blue-gray)
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    // Intialize revolver to test
    Weapon primary;
    revolverInit(&primary);

    Map map1;
    testMap1Init(&map1);

    spawnTarget(4, -3);
    spawnTarget(-4, -6);
    spawnTarget(0, -10); // behind the wall
    spawnTarget(8, -12);

    double last = glfwGetTime();

     while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(60.0, 1280.0 / 720, 0.1, 100); // DONT TOUCH THIS MARTIN, THIS SHOULD NEVER CHANGE

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // time since last frame, capped so a lag spike cant teleport you
        double now = glfwGetTime();
        float dt = (float)(now - last);
        last = now;
        if(dt > 0.05f) dt = 0.05f;

        float oldX = cam.posX, oldZ = cam.posZ;
        camProcessInput(&cam, window, dt);

        // check each axis alone so you slide along walls instead of sticking
        float newZ = cam.posZ;
        cam.posZ = oldZ;
        updatePlayerPosition(&playerBox, &cam);
        if(hitsWall(playerBox, &map1)) cam.posX = oldX;
        cam.posZ = newZ;
        updatePlayerPosition(&playerBox, &cam);
        if(hitsWall(playerBox, &map1)) cam.posZ = oldZ;

        if(cam.isGravity) // makes you fall after jumping, resets y pos
            cam.posY -= 3.0f * dt;
        updatePlayerPosition(&playerBox, &cam);
        if(isCollide(playerBox, map1.ground))
            cam.posY = map1.ground.maxY + 2.0f;

        weaponReload(&primary, window);
        hitscanShoot(&primary, &cam, &map1, window);
        camApplyView(&cam); // must go before anything is drawn

        testMap1Draw(&map1); // map draw has to go before UI 
        drawEntities();

        playerUI.ammo = primary.clipSize;
        playerUI.reserve = primary.reserve;
        drawPlayerUI(playerUI); 

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // cleans up memoery and closes everything properly
    soundCleanUp(&globalSound);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}