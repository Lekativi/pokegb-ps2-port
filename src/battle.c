#include "battle.h"
#include <string.h>
#include <stdlib.h>

/* Estructura genérica de "criatura". Los valores son de EJEMPLO,
 * no corresponden a ninguna criatura de un juego con copyright. */
typedef struct {
    char name[16];
    int hp, max_hp;
    int atk, def, spd;
    int move_power[2];
    char move_name[2][16];
} Creature;

typedef enum {
    BSTATE_INTRO,
    BSTATE_PLAYER_MENU,
    BSTATE_PLAYER_ATTACK,
    BSTATE_ENEMY_ATTACK,
    BSTATE_WIN,
    BSTATE_LOSE,
    BSTATE_DONE
} BattleState;

static Creature player_c;
static Creature enemy_c;
static BattleState bstate;
static int cursor = 0;
static int text_timer = 0;

void battle_init(GSGLOBAL *gsGlobal) {
    (void)gsGlobal;
}

void battle_start_demo(void) {
    strcpy(player_c.name, "SPARK");
    player_c.hp = player_c.max_hp = 28;
    player_c.atk = 12; player_c.def = 8; player_c.spd = 14;
    strcpy(player_c.move_name[0], "TACKLE");
    player_c.move_power[0] = 8;
    strcpy(player_c.move_name[1], "SPARK");
    player_c.move_power[1] = 12;

    strcpy(enemy_c.name, "MOSSLING");
    enemy_c.hp = enemy_c.max_hp = 22;
    enemy_c.atk = 9; enemy_c.def = 7; enemy_c.spd = 10;
    strcpy(enemy_c.move_name[0], "VINE");
    enemy_c.move_power[0] = 7;
    strcpy(enemy_c.move_name[1], "TACKLE");
    enemy_c.move_power[1] = 6;

    bstate = BSTATE_INTRO;
    cursor = 0;
    text_timer = 30;
}

static int roll_damage(Creature *att, Creature *def, int move_idx) {
    int base = att->move_power[move_idx];
    int dmg = base + (att->atk - def->def) / 2;
    if (dmg < 1) dmg = 1;
    /* variación aleatoria leve, como en juegos de la época */
    dmg += (rand() % 3) - 1;
    if (dmg < 1) dmg = 1;
    return dmg;
}

void battle_update(PadState *pad) {
    switch (bstate) {
        case BSTATE_INTRO:
            if (--text_timer <= 0) bstate = BSTATE_PLAYER_MENU;
            break;

        case BSTATE_PLAYER_MENU:
            if (pad->up || pad->down) cursor ^= 1;
            if (pad->pressed_cross) bstate = BSTATE_PLAYER_ATTACK;
            break;

        case BSTATE_PLAYER_ATTACK: {
            int dmg = roll_damage(&player_c, &enemy_c, cursor);
            enemy_c.hp -= dmg;
            if (enemy_c.hp <= 0) { enemy_c.hp = 0; bstate = BSTATE_WIN; }
            else bstate = BSTATE_ENEMY_ATTACK;
            text_timer = 30;
            break;
        }

        case BSTATE_ENEMY_ATTACK: {
            int move = rand() % 2;
            int dmg = roll_damage(&enemy_c, &player_c, move);
            player_c.hp -= dmg;
            if (player_c.hp <= 0) { player_c.hp = 0; bstate = BSTATE_LOSE; }
            else bstate = BSTATE_PLAYER_MENU;
            break;
        }

        case BSTATE_WIN:
        case BSTATE_LOSE:
            if (--text_timer <= 0) bstate = BSTATE_DONE;
            if (text_timer == 30) text_timer = 60;
            break;

        case BSTATE_DONE:
        default:
            break;
    }
}

int battle_is_finished(void) {
    return bstate == BSTATE_DONE;
}

/* Render simplificado: barras de HP y texto de estado.
 * Para texto real necesitás una fuente bitmap cargada en gsKit
 * (fuera del alcance de este esqueleto). Acá solo dibujamos las
 * barras de vida como referencia visual. */
void battle_render(GSGLOBAL *gsGlobal) {
    u64 bg = GS_SETREG_RGBA(0x10,0x10,0x30,0x80);
    gsKit_prim_quad(gsGlobal, 0,0, 640,0, 0,448, 640,448, 1, bg);

    /* barra HP enemigo */
    int ew = (enemy_c.hp * 150) / enemy_c.max_hp;
    u64 hpcolor = GS_SETREG_RGBA(0x30,0xd0,0x30,0x80);
    gsKit_prim_quad(gsGlobal, 400,60, 400+150,60, 400,75, 400+150,75,
                     1, GS_SETREG_RGBA(0x40,0x40,0x40,0x80));
    gsKit_prim_quad(gsGlobal, 400,60, 400+ew,60, 400,75, 400+ew,75,
                     1, hpcolor);

    /* barra HP jugador */
    int pw = (player_c.hp * 150) / player_c.max_hp;
    gsKit_prim_quad(gsGlobal, 100,350, 100+150,350, 100,365, 100+150,365,
                     1, GS_SETREG_RGBA(0x40,0x40,0x40,0x80));
    gsKit_prim_quad(gsGlobal, 100,350, 100+pw,350, 100,365, 100+pw,365,
                     1, hpcolor);
}
