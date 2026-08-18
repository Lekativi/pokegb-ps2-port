#include "input.h"
#include <libpad.h>
#include <string.h>

static char padBuf[256] __attribute__((aligned(64)));
static int port = 0, slot = 0;

void input_init(void) {
    padInit(0);
    padPortOpen(port, slot, padBuf);

    /* esperar a que el pad esté listo */
    int state;
    do {
        state = padGetState(port, slot);
    } while (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1);
}

void input_poll(PadState *out) {
    memset(out, 0, sizeof(PadState));

    struct padButtonStatus buttons;
    int ret = padRead(port, slot, &buttons);
    if (ret == 0) return;

    u32 paddata = 0xffff ^ buttons.btns;

    out->up     = (paddata & PAD_UP)    ? 1 : 0;
    out->down   = (paddata & PAD_DOWN)  ? 1 : 0;
    out->left   = (paddata & PAD_LEFT)  ? 1 : 0;
    out->right  = (paddata & PAD_RIGHT) ? 1 : 0;

    out->pressed_cross  = (paddata & PAD_CROSS)  ? 1 : 0;
    out->pressed_circle = (paddata & PAD_CIRCLE) ? 1 : 0;
    out->pressed_start  = (paddata & PAD_START)  ? 1 : 0;
}
