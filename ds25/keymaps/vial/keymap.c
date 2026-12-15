#include QMK_KEYBOARD_H
#include "leds.c"

void keyboard_pre_init_user(void) {
    setPinOutput(WS2812_DI_PIN); writePinLow(WS2812_DI_PIN); wait_us(100); //复位引脚50以上，避免首灯异常亮绿
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* Layer 0: 基础字母层 (按图微调了边缘修饰键) */
    [0] = LAYOUT(
        MT(MOD_LGUI, KC_Q),  KC_W,              KC_E,              KC_R,              MT(MOD_RGUI, KC_T),
        MT(MOD_LALT, KC_Y),  KC_U,              KC_I,              KC_O,              MT(MOD_RALT, KC_P),
        MT(MOD_LSFT, KC_A),  KC_S,              KC_D,              KC_F,              MT(MOD_RSFT, KC_G),
        MT(MOD_LCTL, KC_H),  KC_J,              KC_K,              KC_L,              MT(MOD_RCTL, KC_N),
        LT(1, KC_Z),         LT(2, KC_X),       LT(3, KC_C),       LT(4, KC_B),       LT(5, KC_M)
    ),

    /* Layer 1: 数字小键盘、符号 */
    [1] = LAYOUT(
        KC_ESC,               KC_PLUS,          KC_MINUS,          KC_ASTERISK,       MT(MOD_RGUI, KC_SLASH),
        KC_BSPC,              KC_7,             KC_8,              KC_9,              MT(MOD_RALT, KC_V),
        KC_SPC,               KC_4,             KC_5,              KC_6,              MT(MOD_RSFT, KC_COMM),
        KC_ENT,               KC_1,             KC_2,              KC_3,              MT(MOD_RCTL, KC_DOT),
        TO(0),                KC_KP_DOT,        KC_0,              KC_TAB,            KC_DEL
    ),

    /* Layer 2: 符号、方向键 */
    [2] = LAYOUT(
        KC_TILD,             KC_DLR,            KC_AMPR,           KC_PIPE,           MT(MOD_RGUI, KC_GRV),
        KC_PGUP,             KC_HOME,           KC_UP,             KC_END,            MT(MOD_RALT, KC_BSLS),
        KC_PGDN,             KC_LEFT,           KC_DOWN,           KC_RGHT,           MT(MOD_RSFT, KC_SCLN),
        KC_COLN,             KC_QUES,           KC_EXLM,           KC_DQUO,           MT(MOD_RCTL, KC_QUOT),
        KC_EQL,              TO(0),             KC_PERC,           KC_AT,             KC_HASH
    ),

    /* Layer 3: 括号与F键层 */
    [3] = LAYOUT(
        KC_F10,              KC_F11,            KC_F12,            KC_LABK,           KC_RGUI,
        KC_F7,               KC_F8,             KC_F9,             KC_LPRN,           KC_RALT,
        KC_F4,               KC_F5,             KC_F6,             KC_LBRC,           KC_RSFT,
        KC_F1,               KC_F2,             KC_F3,             KC_LCBR,           KC_RCTL,
        KC_CAPS,             LCTL(KC_V),        TO(0),             KC_CIRC,           KC_UNDS
    ),

    /* Layer 4: 强修饰键宏 (保持你原样) */
    [4] = LAYOUT(
        C(S(KC_Q)),          C(S(KC_W)),        C(S(KC_E)),        C(S(KC_R)),        C(S(KC_T)),
        C(S(KC_Y)),          C(S(KC_U)),        C(S(KC_I)),        C(S(KC_O)),        C(S(KC_P)),
        C(S(KC_A)),          C(S(KC_S)),        C(S(KC_D)),        C(S(KC_F)),        C(S(KC_G)),
        C(S(KC_H)),          C(S(KC_J)),        C(S(KC_K)),        C(S(KC_L)),        C(S(KC_N)),
        C(S(KC_Z)),          C(S(KC_X)),        C(S(KC_C)),        TO(0),             C(S(KC_M))
    ),

    /* Layer 5: Meh 重度宏 (保持你原样) */
    [5] = LAYOUT(
        MEH(KC_Q),           MEH(KC_W),         MEH(KC_E),         MEH(KC_R),         MEH(KC_T),
        MEH(KC_Y),           MEH(KC_U),         MEH(KC_I),         MEH(KC_O),         MEH(KC_P),
        MEH(KC_A),           MEH(KC_S),         MEH(KC_D),         MEH(KC_F),         MEH(KC_G),
        MEH(KC_H),           MEH(KC_J),         MEH(KC_K),         MEH(KC_L),         MEH(KC_N),
        MEH(KC_Z),           MEH(KC_X),         MEH(KC_C),         MEH(KC_V),         TO(0)
    )
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
            case KC_LABK: SEND_STRING("<>" SS_TAP(X_LEFT)); return false;
            case KC_LPRN: SEND_STRING("()" SS_TAP(X_LEFT)); return false;
            case KC_LBRC: SEND_STRING("[]" SS_TAP(X_LEFT)); return false;
            case KC_LCBR: SEND_STRING("{}" SS_TAP(X_LEFT)); return false;
        }
    }
    return true;
}
