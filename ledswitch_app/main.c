/*
 * LED Switch (zaher.led): an ON / OFF switch and an LED on the screen that lights up when it is ON.
 *
 * Touch the switch (or the LED) to turn it on or off. Pad: A toggles, X exits.
 * Built on edu_ui (apps/education/common): 800x480 surface, scaled to the screen by the launcher.
 */
#include <stdbool.h>
#include "edu_ui.h"

PAPP_MANIFEST(.id = "zaher.led", .name = "LED Switch", .version = PAPP_APP_VERSION, .main_stack = 16384);

enum { ID_SWITCH = 1, ID_LED };

#define LED_X   230                     /* LED centre */
#define LED_Y   290
#define LED_R   86
#define SW_X    450                     /* switch: a pill with a sliding knob */
#define SW_Y    236
#define SW_W    270
#define SW_H    112

#define C_LED_ON   UI_RGB(0xFF3B30)
#define C_LED_HOT  UI_RGB(0xFFB3A8)
#define C_LED_OFF  UI_RGB(0x3A1414)

static bool s_on, s_quit;

static void act(int id, int x)
{
    (void)x;
    switch (id) {
    case ID_SWITCH:
    case ID_LED: s_on = !s_on; break;
    case UI_ID_CLOSE: s_quit = true; break;
    }
}

static void draw_led(void)
{
    if (s_on) {                                         /* glow: wide faint rings */
        for (int i = 6; i >= 1; i--)
            ui_disc(LED_X, LED_Y, LED_R + i * 14, C_LED_ON, 22);
    }
    ui_disc(LED_X, LED_Y, LED_R + 8, UI_RGB(0x2A3550), 255);          /* the LED's rim */
    ui_disc(LED_X, LED_Y, LED_R, s_on ? C_LED_ON : C_LED_OFF, 255);
    if (s_on) ui_disc(LED_X, LED_Y, LED_R * 0.55f, ui_mix(C_LED_ON, C_LED_HOT, 140), 200);
    ui_disc(LED_X - LED_R * 0.35f, LED_Y - LED_R * 0.38f, LED_R * 0.22f, C_TEXT, s_on ? 170 : 50);  /* shine */
    ui_text_c(ui_large, LED_X, LED_Y + LED_R + 62, s_on ? "ON" : "OFF", s_on ? C_LED_ON : C_FAINT);
    ui_hit(LED_X - LED_R, LED_Y - LED_R, LED_R * 2, LED_R * 2, ID_LED, UI_TAP);
}

static void draw_switch(void)
{
    uint16_t track = s_on ? C_GREEN : C_RAISED;
    ui_rrect(SW_X - 4, SW_Y - 4, SW_W + 8, SW_H + 8, (SW_H + 8) / 2, C_BORDER);
    ui_rrect(SW_X, SW_Y, SW_W, SW_H, SW_H / 2, ui_pressed_color(ID_SWITCH, track));

    float kr = SW_H / 2 - 10;                           /* knob: right when ON, left when OFF */
    float kx = s_on ? SW_X + SW_W - SW_H / 2 : SW_X + SW_H / 2;
    ui_disc(kx, SW_Y + SW_H / 2 + 3, kr, UI_RGB(0x000000), 70);       /* shadow */
    ui_disc(kx, SW_Y + SW_H / 2, kr, C_TEXT, 255);

    /* the word on the free side of the track */
    int tx = s_on ? SW_X + (SW_W - SW_H) / 2 + 4 : SW_X + SW_H + (SW_W - SW_H) / 2 - 4;
    ui_text_c(ui_large, tx, SW_Y + SW_H / 2, s_on ? "ON" : "OFF", s_on ? C_BG : C_DIM);
    ui_hit(SW_X, SW_Y, SW_W, SW_H, ID_SWITCH, UI_TAP);

    ui_text_c(ui_small, SW_X + SW_W / 2, SW_Y + SW_H + 48, "Tap the switch or the LED", C_FAINT);
    ui_text_c(ui_small, SW_X + SW_W / 2, SW_Y + SW_H + 78, "Pad: A = toggle, X = exit", C_FAINT);
}

static void draw(papp_surface_t *s)
{
    ui_begin(s);
    ui_bar("LED Switch", NULL, 0, 0, s_on ? "The LED is ON" : "The LED is OFF", s_on ? C_GREEN : C_FAINT, false);
    draw_led();
    draw_switch();
    ui_end(s);
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    papp_surface_t *s = ui_open();
    if (!s) return 1;

    uint32_t prev = 0xFFFFFFFFu;                        /* nothing counts as pressed until released once */
    while (!papp_exit_requested() && !s_quit) {
        papp_gamepad_t gp = { 0 };
        papp_input_gamepad(0, &gp);
        uint32_t press = gp.buttons & ~prev;
        prev = gp.buttons;
        if (press & PAPP_BTN_X) break;
        if (press & PAPP_BTN_A) s_on = !s_on;

        ui_touch(s, act);
        draw(s);
    }
    papp_disp_surface_destroy(s);
    return 0;
}
