#ifndef TILEMAP_H
#define TILEMAP_H

#include <gsKit.h>
#include "input.h"

#define TILE_SIZE   16   /* px por tile en pantalla (GB usaba 8px, escalamos) */
#define MAP_W       20
#define MAP_H       18

/* tipos de tile genéricos - reemplazar/ampliar según tu propio diseño */
typedef enum {
    TILE_GRASS = 0,
    TILE_WALL,
    TILE_PATH,
    TILE_WATER,
    TILE_TALL_GRASS   /* encuentro aleatorio, como en el original */
} TileType;

void tilemap_init(GSGLOBAL *gsGlobal);
void tilemap_load_demo(void);      /* carga un mapa de EJEMPLO, no oficial */
void tilemap_update(PadState *pad);
void tilemap_render(GSGLOBAL *gsGlobal);

#endif
