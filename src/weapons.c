#include "weapons.h"
#include "camera.h"
#include "hitscan.h"
#include <GLFW/glfw3.h>


void revolverInit(Weapon *revolver){
   
    revolver->type = 'h'; // hitscan
    revolver->dmg = 40.0f;
    revolver->clipSize = 6;
    revolver->reserve = 6 * 4;
    revolver->isGravityWpn = false;
    revolver->criticalHits = true;
    revolver->shootSound = "assets/revolverShootSound.wav";
    revolver->equipSound = "assets/sounds/revolverEquipSound.wav";

}

#include <math.h>      
#include "entity.h"

void hitscanShoot(Weapon *wpn, Camera *cam, GLFWwindow *window){
    static bool wasDown = false;
    bool down = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    bool clicked = down && !wasDown; // one shot per click
    wasDown = down;
    if(!clicked || wpn->clipSize <= 0) return;

    wpn->clipSize--;
    soundPlay(wpn->shootSound);

    float yaw = cam->angleX * M_PI / 180.0f, pitch = cam->angleY * M_PI / 180.0f;
    Ray ray;
    rayInit(&ray, cosf(pitch)*sinf(yaw), sinf(pitch), -cosf(pitch)*cosf(yaw));

    for(int i = 0; i < MAX_ENTITIES; i++){
        Entity *e = &entities[i];
        if(e->active != 1 || !hitscanIsHit(ray, *cam, e->collider)) continue;
        e->health -= (int)wpn->dmg;
        if(e->health <= 0) e->active = 0;
        break;
    }
}