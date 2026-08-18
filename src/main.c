/*
 * main.c
 * Motor genérico estilo "GB RPG" para PS2
 * Máquina de estados: OVERWORLD -> BATTLE -> MENU
 *
 * Este es un ESQUELETO GENÉRICO. No contiene contenido de ningún juego
 * comercial (mapas, sprites, textos o datos de criaturas propios de
 * Pokémon u otro título con copyright). Reemplazá los assets y datos
 * de ejemplo por los tuyos.
 */

#include <stdio.h>
#include <tamtypes.h>
#include <kernel.h>
#include <gsKit.h>
#include <dmaKit.h>
#include <gsInline.h>

#include "input.h"
#include "tilemap.h"
#include "battle.h"

typedef enum {
    STATE_OVERWORLD,
    STATE_BATTLE,
    STATE_MENU
} GameState;

static GSGLOBAL *gsGlobal;

static void init_video(void) {
    gsGlobal = gsKit_init_global();

    gsGlobal->Mode = GS_MODE_NTSC;
    gsGlobal->Interlace = GS_INTERLACED;
    gsGlobal->Field = GS_FIELD;
    gsGlobal->Width = 640;
    gsGlobal->Height = 448;
    gsGlobal->PSM = GS_PSM_CT24;
    gsGlobal->PSMZ = GS_PSMZ_16S;
    gsGlobal->ZBuffering = GS_SETTING_OFF;
    gsGlobal->DoubleBuffering = GS_SETTING_ON;
    gsGlobal->PrimAlphaEnable = GS_SETTING_ON;

    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
                D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);

    gsKit_init_screen(gsGlobal);
    gsKit_mode_switch(gsGlobal, GS_ONESHOT);
    gsKit_clear(gsGlobal, GS_SETREG_RGBA(0x00, 0x00, 0x00, 0x00));
}

int main(int argc, char *argv[]) {
    init_video();
    input_init();
    tilemap_init(gsGlobal);
    battle_init(gsGlobal);

    GameState state = STATE_OVERWORLD;
    PadState pad;

    /* Mapa de ejemplo genérico (ver tilemap.c) */
    tilemap_load_demo();

    while (1) {
        input_poll(&pad);

        switch (state) {
            case STATE_OVERWORLD:
                tilemap_update(&pad);
                tilemap_render(gsGlobal);

                /* Trigger de ejemplo: X abre una batalla de prueba */
                if (pad.pressed_cross) {
                    battle_start_demo();
                    state = STATE_BATTLE;
                }
                break;

            case STATE_BATTLE:
                battle_update(&pad);
                battle_render(gsGlobal);

                if (battle_is_finished()) {
                    state = STATE_OVERWORLD;
                }
                break;

            case STATE_MENU:
                /* placeholder para menú de pausa/inventario */
                state = STATE_OVERWORLD;
                break;
        }

        gsKit_queue_exec(gsGlobal);
        gsKit_sync_flip(gsGlobal);
    }

    return 0;
}
