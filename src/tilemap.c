#include "tilemap.h"
#include <stdlib.h>

static u8 map[MAP_H][MAP_W];

typedef struct {
    int tile_x, tile_y;   /* posición en tiles */
    int facing;           /* 0=abajo 1=arriba 2=izq 3=der */
    int moving;
    int frame_timer;
} Player;

static Player player;
static int encounter_flag = 0;

static u64 color_for_tile(TileType t) {
    switch (t) {
        case TILE_GRASS:      return GS_SETREG_RGBA(0x50,0xa0,0x50,0x80);
        case TILE_WALL:       return GS_SETREG_RGBA(0x60,0x50,0x40,0x80);
        case TILE_PATH:       return GS_SETREG_RGBA(0xd0,0xc0,0x90,0x80);
        case TILE_WATER:      return GS_SETREG_RGBA(0x40,0x60,0xd0,0x80);
        case TILE_TALL_GRASS: return GS_SETREG_RGBA(0x30,0x80,0x30,0x80);
        default:               return GS_SETREG_RGBA(0,0,0,0x80);
    }
}

void tilemap_init(GSGLOBAL *gsGlobal) {
    (void)gsGlobal;
    player.tile_x = MAP_W / 2;
    player.tile_y = MAP_H / 2;
    player.facing = 0;
    player.moving = 0;
}

/* Mapa de EJEMPLO genérico: un claro con pasto alto y un lago.
 * No corresponde a ningún mapa de un juego con copyright — es solo
 * para probar el motor. Reemplazalo por tu propio diseño. */
void tilemap_load_demo(void) {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (x == 0 || y == 0 || x == MAP_W-1 || y == MAP_H-1)
                map[y][x] = TILE_WALL;
            else
                map[y][x] = TILE_GRASS;
        }
    }

    /* parche de pasto alto (encuentros aleatorios) */
    for (int y = 3; y < 8; y++)
        for (int x = 3; x < 10; x++)
            map[y][x] = TILE_TALL_GRASS;

    /* lago de ejemplo */
    for (int y = 10; y < 14; y++)
        for (int x = 12; x < 17; x++)
            map[y][x] = TILE_WATER;

    /* camino */
    for (int x = 1; x < MAP_W-1; x++)
        map[MAP_H/2][x] = TILE_PATH;
}

static int tile_is_walkable(int x, int y) {
    if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) return 0;
    TileType t = map[y][x];
    return (t != TILE_WALL && t != TILE_WATER);
}

void tilemap_update(PadState *pad) {
    if (player.moving) return; /* movimiento discreto, tile a tile */

    int nx = player.tile_x, ny = player.tile_y;

    if (pad->up)    { ny--; player.facing = 1; }
    else if (pad->down)  { ny++; player.facing = 0; }
    else if (pad->left)  { nx--; player.facing = 2; }
    else if (pad->right) { nx++; player.facing = 3; }
    else return;

    if (tile_is_walkable(nx, ny)) {
        player.tile_x = nx;
        player.tile_y = ny;

        /* encuentro aleatorio clásico estilo GB: chance en pasto alto */
        if (map[ny][nx] == TILE_TALL_GRASS) {
            if ((rand() % 100) < 12) { /* ~12% por paso, ajustable */
                encounter_flag = 1;
            }
        }
    }
}

int tilemap_encounter_triggered(void) {
    int f = encounter_flag;
    encounter_flag = 0;
    return f;
}

void tilemap_render(GSGLOBAL *gsGlobal) {
    /* cámara centrada en el jugador (simplificada: mapa entero cabe en pantalla) */
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            u64 color = color_for_tile((TileType)map[y][x]);
            gsKit_prim_quad(
                gsGlobal,
                x*TILE_SIZE, y*TILE_SIZE,
                x*TILE_SIZE+TILE_SIZE, y*TILE_SIZE,
                x*TILE_SIZE, y*TILE_SIZE+TILE_SIZE,
                x*TILE_SIZE+TILE_SIZE, y*TILE_SIZE+TILE_SIZE,
                1, color
            );
        }
    }

    /* jugador como cuadrado simple (reemplazar por sprite real) */
    u64 pcolor = GS_SETREG_RGBA(0xff,0xff,0xff,0x80);
    int px = player.tile_x * TILE_SIZE;
    int py = player.tile_y * TILE_SIZE;
    gsKit_prim_quad(
        gsGlobal,
        px+2, py+2, px+TILE_SIZE-2, py+2,
        px+2, py+TILE_SIZE-2, px+TILE_SIZE-2, py+TILE_SIZE-2,
        1, pcolor
    );
}
