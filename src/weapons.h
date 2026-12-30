#ifndef WEAPONS_H
#define WEAPONS_H

#include <GLFW/glfw3.h>
#include <stdbool.h>
#include "sound.h"
#include "camera.h"
#include "maps.h"


/*
hud model
sound
hitscan or projectile
dmg, reserve ammo
fire rate, criticalhits enabled or no
weapon type 
*/

typedef struct{
    
    char type; // h - hitscan, p - projectile, e explosive projectile 
    float dmg;
    int clipSize;
    int reserve;
    bool isGravityWpn; // for projectile weapons, is it affected by gravity 
    bool criticalHits; // random critical hit chance, can be adjusted if guranteed ex: headshotable weapons
    const char *shootSound; // paths to sound files
    const char *equipSound;

}
Weapon;

void revolverInit(Weapon *revolver);

// Shoots on click, damages the closest entity unless a wall is in the way
void hitscanShoot(Weapon *wpn, Camera *cam, Map *map, GLFWwindow *window);

// Refills the clip from reserve when R is pressed
void weaponReload(Weapon *wpn, GLFWwindow *window);

void rocketLauncherInit(Weapon *RPG);

void projectileShoot(Weapon wpn, GLFWwindow *window);

#endif