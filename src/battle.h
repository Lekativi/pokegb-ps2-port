#ifndef BATTLE_H
#define BATTLE_H

#include <gsKit.h>
#include "input.h"

void battle_init(GSGLOBAL *gsGlobal);
void battle_start_demo(void);
void battle_update(PadState *pad);
void battle_render(GSGLOBAL *gsGlobal);
int  battle_is_finished(void);

#endif
