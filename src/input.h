#ifndef INPUT_H
#define INPUT_H

typedef struct {
    int up, down, left, right;
    int pressed_cross;   /* botón X: confirmar / interactuar */
    int pressed_circle;  /* botón O: cancelar / atrás */
    int pressed_start;   /* pausa / menú */
} PadState;

void input_init(void);
void input_poll(PadState *out);

#endif
