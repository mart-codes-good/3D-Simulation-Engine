#include <math.h>
#include "weapons.h"
#include "camera.h"
#include "hitscan.h"
#include "entity.h"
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

void hitscanShoot(Weapon *wpn, Camera *cam, Map *map, GLFWwindow *window){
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

    float dist, closest = INFINITY;
    Entity *target = NULL;

    // walls block the shot
    for(int i = 0; i < map->numGeo; i++)
        if(hitscanIsHit(ray, *cam, map->geometry[i], &dist) && dist < closest)
            closest = dist;

    // only an entity closer than every wall can be hit
    for(int i = 0; i < MAX_ENTITIES; i++){
        Entity *e = &entities[i];
        if(e->active == 1 && hitscanIsHit(ray, *cam, e->collider, &dist) && dist < closest){
            closest = dist;
            target = e;
        }
    }

    if(target){
        target->health -= (int)wpn->dmg;
        if(target->health <= 0) target->active = 0; // frees the slot
    }
}

void weaponReload(Weapon *wpn, GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_R) != GLFW_PRESS) return;

    int need = 6 - wpn->clipSize;
    if(need > wpn->reserve) need = wpn->reserve;
    wpn->clipSize += need;
    wpn->reserve -= need;
}
