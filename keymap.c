#include <stdint.h>
#include QMK_KEYBOARD_H
#include "version.h"
#include "i18n.h"
#define MOON_LED_LEVEL LED_LEVEL
#define ML_SAFE_RANGE SAFE_RANGE

enum custom_keycodes {
  RGB_SLD = ML_SAFE_RANGE,
  ST_MACRO_0,
  ST_MACRO_1,
  ST_MACRO_2,
  ST_MACRO_3,
  ST_MACRO_4,
  ST_MACRO_5,
  ST_USB_0,
  ST_USB_1,
  ST_USB_2,
  ST_USB_3,
  ST_USB_FOLLOW_TOGGLE,
  MON_O, MON_L, MON_DOT,
  MON_Y, MON_N,
  MON_U, MON_M,
  MON_I, MON_K, MON_COMMA,
};



enum tap_dance_codes {
  DANCE_0,
  DANCE_1,
  DANCE_2,
  DANCE_3,
  DANCE_4,
  DANCE_5,
  DANCE_6,
  DANCE_7,
};

#define DUAL_FUNC_0 LT(8, KC_X)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_moonlander(
    KC_GRAVE,       KC_1,           KC_2,           KC_3,           KC_4,           KC_5,           KC_LCBR,                                        KC_RCBR,        KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           KC_DELETE,
    TD(DANCE_0),    KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,           KC_LBRC,                                        KC_RBRC,        KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           KC_MINUS,
    KC_RIGHT_CTRL,  KC_A,           KC_S,           KC_D,           KC_F,           KC_G,           KC_LPRN,                                                                        KC_RPRN,        KC_H,           KC_J,           KC_K,           KC_L,           KC_SCLN,        KC_QUOTE,
    KC_LEFT_SHIFT,  KC_Z,           KC_X,           KC_C,           KC_V,           KC_B,                                           KC_N,           KC_M,           KC_COMMA,       KC_DOT,         KC_SLASH,       KC_EQUAL,
    TD(DANCE_1),    KC_PC_COPY,     KC_PC_PASTE,    KC_LEFT_GUI,    LSFT(KC_RIGHT_CTRL),KC_RIGHT_ALT,                                                                                                   KC_RIGHT_CTRL,  KC_LEFT,        KC_DOWN,        KC_UP,          KC_RIGHT,       KC_BSLS,
    KC_BSPC,        MT(MOD_LSFT, KC_TAB),KC_ESCAPE,                      TD(DANCE_2),    KC_ENTER,       KC_SPACE
  ),
  [1] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    TG(6),          KC_MAC_COPY,    KC_MAC_PASTE,   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, DUAL_FUNC_0,                    TD(DANCE_3),    KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [2] = LAYOUT_moonlander(
    KC_F12,         KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_F6,                                          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    TD(DANCE_4),    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_RIGHT_CTRL,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_NO,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_LEFT_SHIFT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [3] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_BTN1,                                     KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    TD(DANCE_5),    KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_F10,                                         KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_F11,                                                                         KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [4] = LAYOUT_moonlander(
    KC_F3,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    TD(DANCE_6),    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_1,           KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [5] = LAYOUT_moonlander(
    KC_F12,         KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_F6,                                          TD(DANCE_7),    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_NO,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_RIGHT_CTRL,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_NO,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_LEFT_SHIFT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [6] = LAYOUT_moonlander(
    ST_MACRO_0,     ST_MACRO_1,     ST_MACRO_2,     ST_MACRO_3,     ST_MACRO_4,     KC_TRANSPARENT, ST_MACRO_5,                                     KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    TO(7),          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, MON_Y,          MON_U,          MON_I,          MON_O,          KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, ST_USB_0,       ST_USB_1,       ST_USB_2,       ST_USB_3,       KC_TRANSPARENT, ST_USB_FOLLOW_TOGGLE,                                                                       KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, MON_K,          MON_L,          KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 MON_N,          MON_M,          MON_COMMA,      MON_DOT,        KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [7] = LAYOUT_moonlander(
    KC_0,           KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_LEFT_ALT,    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_LEFT_CTRL,   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    TO(0),          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
};



extern rgb_config_t rgb_matrix_config;

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}


const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [0] = { {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255} },

    [1] = { {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255}, {139,255,255} },

    [2] = { {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255}, {200,255,255} },

    [3] = { {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {236,255,255}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {236,255,255}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {236,255,255}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {236,255,255}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {236,255,255}, {47,248,242}, {47,248,242}, {236,255,255}, {236,255,255}, {236,255,255}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242}, {47,248,242} },

    [4] = { {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200}, {103,255,200} },

    [5] = { {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179}, {7,111,179} },

    [6] = {
        [0] = {133,255,255}, [1] = {0,255,255}, [4] = {133,255,255},
        // KVM inputs and USB follow toggle
        [5] = {133,255,255}, [10] = {133,255,255}, [15] = {133,255,255}, [20] = {133,255,255},
        [29] = {133,255,255}, [31] = {73,255,94},
        // USB inputs
        [7] = {73,255,94}, [12] = {73,255,94}, [17] = {73,255,94}, [22] = {73,255,94},
        // Y/N, U/M, I/K/comma, O/L/period
        [62] = {28,255,200}, [64] = {28,255,200},
        [57] = {155,255,200}, [59] = {155,255,200},
        [52] = {224,255,200}, [53] = {224,255,200}, [54] = {224,255,200},
        [47] = {191,255,200}, [48] = {191,255,200}, [49] = {191,255,200},
    },

    [7] = { {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,255,255}, {0,0,0}, {0,255,255}, {0,0,0}, {0,0,0}, {0,255,255}, {0,0,0}, {0,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

};

void set_layer_color(int layer) {
  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color( i, 0, 0, 0 );
    } else {
        RGB rgb = hsv_to_rgb( hsv );
        float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
        rgb_matrix_set_color( i, f * rgb.r, f * rgb.g, f * rgb.b );
    }
  }
}

bool rgb_matrix_indicators_user(void) {
  if (rawhid_state.rgb_control) {
      return false;
  }
  if (keyboard_config.disable_layer_led) { return false; }
  switch (biton32(layer_state)) {
    case 0:
      set_layer_color(0);
      break;
    case 1:
      set_layer_color(1);
      break;
    case 2:
      set_layer_color(2);
      break;
    case 3:
      set_layer_color(3);
      break;
    case 4:
      set_layer_color(4);
      break;
    case 5:
      set_layer_color(5);
      break;
    case 6:
      set_layer_color(6);
      break;
    case 7:
      set_layer_color(7);
      break;
    default:
      if (rgb_matrix_get_flags() == LED_FLAG_NONE)
        rgb_matrix_set_color_all(0, 0, 0);
      break;
  }
  return true;
}

keymap_config_t keymap_config;

static bool all_keys_released(void) {
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        if (matrix_get_row(row)) return false;
    }
    return true;
}

static void send_kvm_command(uint8_t key) {
    // The KVM expects standard six-key reports.
    bool nkro = keymap_config.nkro;
    keymap_config.nkro = false;
    tap_code(KC_LEFT_CTRL);
    tap_code(KC_LEFT_CTRL);
    tap_code(key);
    keymap_config.nkro = nkro;
}

// Reserve the QMK user EEPROM word for the last explicit PC selection.
#define KVM_INPUT_TAG 0x4B564D00u

static uint8_t saved_kvm_input(void) {
    uint32_t saved = eeconfig_read_user();
    uint8_t key = (uint8_t)saved;
    if (saved != (KVM_INPUT_TAG | key)) return KC_NO;
    return (key >= KC_1 && key <= KC_4) || key == KC_0 ? key : KC_NO;
}

static void select_pc(uint16_t keycode) {
    static const uint8_t inputs[] = {KC_0, KC_1, KC_2, KC_3, KC_4};
    uint8_t key = inputs[keycode - ST_MACRO_0];
    eeconfig_update_user(KVM_INPUT_TAG | key);
    send_kvm_command(key);
    // PCs 0 and 4 keep the current layout.
    if (key == KC_1) layer_move(0);
    if (key == KC_2 || key == KC_3) layer_move(1);
}

enum route_phase { IDLE, WAIT_RELEASE, USB_CONNECT, MONITOR_CONNECT, MONITOR_DOWN, RESTORE, RECONNECT };
static struct {
    enum route_phase phase;
    uint16_t action;
    uint8_t restore;
    uint32_t started;
    uint16_t delay;
} route;

static void schedule_route(enum route_phase phase, uint16_t delay) {
    route.phase = phase;
    route.started = timer_read32();
    route.delay = delay;
}

// Keep scanning but discard temporary-host events before QMK queues tap-holds.
bool should_process_keypress(void) {
    return is_keyboard_master() && (route.phase == IDLE || route.phase == WAIT_RELEASE ||
                                   (route.phase == MONITOR_DOWN && route.restore == KC_1));
}

static void press_monitor_key(void) {
    register_code16(route.action);
    schedule_route(MONITOR_DOWN, 20);
}

static void release_monitor_key(void) {
    unregister_code16(route.action);
    if (route.restore == KC_1) route.phase = IDLE;
    else schedule_route(RESTORE, MONITOR_RESTORE_MS);
}

static void start_route(uint16_t keycode) {
    route.phase = IDLE;
    if (keycode >= ST_MACRO_0 && keycode <= ST_MACRO_4) {
        select_pc(keycode);
        return;
    }
    if (keycode == ST_USB_FOLLOW_TOGGLE) {
        send_kvm_command(KC_F7);
        return;
    }

    route.restore = saved_kvm_input();
    if (route.restore == KC_NO) return; // No known return destination yet.
    if (keycode >= ST_USB_0 && keycode <= ST_USB_3) {
        send_kvm_command(KC_1 + (keycode - ST_USB_0));
        schedule_route(USB_CONNECT, KVM_SWITCH_DELAY_MS);
    } else {
        static const uint16_t hotkeys[] = {
            KC_F13, KC_F14, KC_F15,               // O L .
            KC_F17, KC_F19,                       // Y N
            KC_F20, KC_F22,                       // U M
            KC_F23, KC_F24, S(KC_F23)            // I K comma
        };
        route.action = hotkeys[keycode - MON_O];
        if (route.restore == KC_1) {
            press_monitor_key();
        } else {
            send_kvm_command(KC_1);
            schedule_route(MONITOR_CONNECT, MONITOR_CONNECT_MS);
        }
    }
}

void housekeeping_task_user(void) {
    if (route.phase == IDLE) return;
    uint32_t elapsed = timer_elapsed32(route.started);
    if (route.phase == WAIT_RELEASE) {
        if (elapsed >= route.delay) {
            route.phase = IDLE;
        } else if (all_keys_released() && !has_anykey() && !get_mods() &&
                   !get_weak_mods() && !get_oneshot_mods()) {
            start_route(route.action);
        }
        return;
    }
    if (elapsed < route.delay) return;
    switch (route.phase) {
        case USB_CONNECT:
            send_kvm_command(KC_U);
            schedule_route(RESTORE, KVM_SWITCH_DELAY_MS);
            break;
        case MONITOR_CONNECT:
            press_monitor_key();
            break;
        case MONITOR_DOWN:
            release_monitor_key();
            break;
        case RESTORE:
            send_kvm_command(route.restore);
            schedule_route(RECONNECT, KVM_SWITCH_DELAY_MS);
            break;
        case RECONNECT:
            // Consume releases for any keys pressed while switching.
            if (all_keys_released()) route.phase = IDLE;
            break;
        default:
            break;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    // Typing cancels a pending request. A local hotkey can finish early.
    if (route.phase == WAIT_RELEASE) route.phase = IDLE;
    if (route.phase == MONITOR_DOWN && route.restore == KC_1) release_monitor_key();
    if (keycode == TD(DANCE_1) || keycode == TG(6)) {
        // Toggle immediately. Windows still tracks the second hold for Mac mode.
        layer_invert(6);
    } else if (layer_state_is(6)) {
        layer_off(6);
    }
  }
  switch (keycode) {
  case TG(6):
    // Suppress QMK's toggle on release.
    return false;
  case ST_MACRO_0 ... ST_MACRO_4:
  case ST_USB_0 ... ST_USB_3:
  case ST_USB_FOLLOW_TOGGLE:
  case MON_O ... MON_COMMA:
    if (record->event.pressed && route.phase == IDLE) {
        route.action = keycode;
        schedule_route(WAIT_RELEASE, KVM_RELEASE_TIMEOUT_MS);
    }
    return false;
  case QK_MODS ... QK_MODS_MAX:
    // Mouse keys with modifiers work inconsistently across operating systems, this makes sure that modifiers are always
    // applied to the mouse key that was pressed.
    if (IS_MOUSE_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode))) {
    if (record->event.pressed) {
        add_mods(QK_MODS_GET_MODS(keycode));
        send_keyboard_report();
        wait_ms(2);
        register_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
        return false;
      } else {
        wait_ms(2);
        del_mods(QK_MODS_GET_MODS(keycode));
      }
    }
    break;
    case ST_MACRO_5:
      if (record->event.pressed && layer_state_is(1)) {
        // Public builds type TEMP. The private builder fills this slot after linking.
        static const char text[129] = "TEMP\0MOONLANDER_MACRO_V1";
        send_string(text);
      }
      return false;

    case DUAL_FUNC_0:
      if (record->tap.count > 0) {
        if (record->event.pressed) {
          register_code16(KC_ESCAPE);
        } else {
          unregister_code16(KC_ESCAPE);
        }
      } else {
        if (record->event.pressed) {
          register_code16(KC_COLN);
        } else {
          unregister_code16(KC_COLN);
        }
      }
      return false;
    case RGB_SLD:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
        }
        return false;
  }
  return true;
}



typedef struct {
    bool is_press_action;
    uint8_t step;
} tap;

enum {
    SINGLE_TAP = 1,
    SINGLE_HOLD,
    DOUBLE_TAP,
    DOUBLE_HOLD,
    DOUBLE_SINGLE_TAP,
    MORE_TAPS
};

static tap dance_state[8];

uint8_t dance_step(tap_dance_state_t *state);

uint8_t dance_step(tap_dance_state_t *state) {
    if (state->count == 1) {
        if (state->interrupted || !state->pressed) return SINGLE_TAP;
        else return SINGLE_HOLD;
    } else if (state->count == 2) {
        if (state->interrupted) return DOUBLE_SINGLE_TAP;
        else if (state->pressed) return DOUBLE_HOLD;
        else return DOUBLE_TAP;
    }
    return MORE_TAPS;
}


void dance_0_finished(tap_dance_state_t *state, void *user_data);
void dance_0_reset(tap_dance_state_t *state, void *user_data);

void dance_0_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[0].step = dance_step(state);
    switch (dance_state[0].step) {
        case SINGLE_HOLD: layer_move(5); break;
        case DOUBLE_TAP: layer_move(3); break;
        case DOUBLE_HOLD: layer_move(2); break;
    }
}

void dance_0_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[0].step) {
    }
    dance_state[0].step = 0;
}
void dance_1_finished(tap_dance_state_t *state, void *user_data) {
    if (dance_step(state) == DOUBLE_HOLD) layer_move(1);
}

void on_dance_2(tap_dance_state_t *state, void *user_data);
void dance_2_finished(tap_dance_state_t *state, void *user_data);
void dance_2_reset(tap_dance_state_t *state, void *user_data);

void on_dance_2(tap_dance_state_t *state, void *user_data) {
    if(state->count == 3) {
        tap_code16(KC_RIGHT_SHIFT);
        tap_code16(KC_RIGHT_SHIFT);
        tap_code16(KC_RIGHT_SHIFT);
    }
    if(state->count > 3) {
        tap_code16(KC_RIGHT_SHIFT);
    }
}

void dance_2_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[2].step = dance_step(state);
    switch (dance_state[2].step) {
        case SINGLE_TAP: register_code16(KC_RIGHT_SHIFT); break;
        case SINGLE_HOLD: register_code16(KC_RIGHT_SHIFT); break;
        case DOUBLE_TAP: register_code16(KC_CAPS); break;
        case DOUBLE_SINGLE_TAP: tap_code16(KC_RIGHT_SHIFT); register_code16(KC_RIGHT_SHIFT);
    }
}

void dance_2_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[2].step) {
        case SINGLE_TAP: unregister_code16(KC_RIGHT_SHIFT); break;
        case SINGLE_HOLD: unregister_code16(KC_RIGHT_SHIFT); break;
        case DOUBLE_TAP: unregister_code16(KC_CAPS); break;
        case DOUBLE_SINGLE_TAP: unregister_code16(KC_RIGHT_SHIFT); break;
    }
    dance_state[2].step = 0;
}
void on_dance_3(tap_dance_state_t *state, void *user_data);
void dance_3_finished(tap_dance_state_t *state, void *user_data);
void dance_3_reset(tap_dance_state_t *state, void *user_data);

void on_dance_3(tap_dance_state_t *state, void *user_data) {
    if(state->count == 3) {
        tap_code16(KC_RIGHT_SHIFT);
        tap_code16(KC_RIGHT_SHIFT);
        tap_code16(KC_RIGHT_SHIFT);
    }
    if(state->count > 3) {
        tap_code16(KC_RIGHT_SHIFT);
    }
}

void dance_3_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[3].step = dance_step(state);
    switch (dance_state[3].step) {
        case SINGLE_TAP: register_code16(KC_RIGHT_SHIFT); break;
        case SINGLE_HOLD: register_code16(KC_RIGHT_SHIFT); break;
        case DOUBLE_TAP: register_code16(KC_RIGHT_SHIFT); register_code16(KC_RIGHT_SHIFT); break;
        case DOUBLE_HOLD: register_code16(KC_CAPS); break;
        case DOUBLE_SINGLE_TAP: tap_code16(KC_RIGHT_SHIFT); register_code16(KC_RIGHT_SHIFT);
    }
}

void dance_3_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[3].step) {
        case SINGLE_TAP: unregister_code16(KC_RIGHT_SHIFT); break;
        case SINGLE_HOLD: unregister_code16(KC_RIGHT_SHIFT); break;
        case DOUBLE_TAP: unregister_code16(KC_RIGHT_SHIFT); break;
        case DOUBLE_HOLD: unregister_code16(KC_CAPS); break;
        case DOUBLE_SINGLE_TAP: unregister_code16(KC_RIGHT_SHIFT); break;
    }
    dance_state[3].step = 0;
}
void dance_4_finished(tap_dance_state_t *state, void *user_data);
void dance_4_reset(tap_dance_state_t *state, void *user_data);

void dance_4_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[4].step = dance_step(state);
    switch (dance_state[4].step) {
        case DOUBLE_HOLD: layer_move(0); break;
    }
}

void dance_4_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[4].step) {
    }
    dance_state[4].step = 0;
}
void dance_5_finished(tap_dance_state_t *state, void *user_data);
void dance_5_reset(tap_dance_state_t *state, void *user_data);

void dance_5_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[5].step = dance_step(state);
    switch (dance_state[5].step) {
        case DOUBLE_HOLD: layer_move(0); break;
    }
}

void dance_5_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[5].step) {
    }
    dance_state[5].step = 0;
}
void dance_6_finished(tap_dance_state_t *state, void *user_data);
void dance_6_reset(tap_dance_state_t *state, void *user_data);

void dance_6_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[6].step = dance_step(state);
    switch (dance_state[6].step) {
        case DOUBLE_HOLD: layer_move(0); break;
    }
}

void dance_6_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[6].step) {
    }
    dance_state[6].step = 0;
}
void dance_7_finished(tap_dance_state_t *state, void *user_data);
void dance_7_reset(tap_dance_state_t *state, void *user_data);

void dance_7_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[7].step = dance_step(state);
    switch (dance_state[7].step) {
        case DOUBLE_HOLD: layer_move(0); break;
    }
}

void dance_7_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[7].step) {
    }
    dance_state[7].step = 0;
}

tap_dance_action_t tap_dance_actions[] = {
        [DANCE_0] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_0_finished, dance_0_reset),
        [DANCE_1] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_1_finished, NULL),
        [DANCE_2] = ACTION_TAP_DANCE_FN_ADVANCED(on_dance_2, dance_2_finished, dance_2_reset),
        [DANCE_3] = ACTION_TAP_DANCE_FN_ADVANCED(on_dance_3, dance_3_finished, dance_3_reset),
        [DANCE_4] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_4_finished, dance_4_reset),
        [DANCE_5] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_5_finished, dance_5_reset),
        [DANCE_6] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_6_finished, dance_6_reset),
        [DANCE_7] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_7_finished, dance_7_reset),
};
