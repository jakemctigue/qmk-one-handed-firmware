// Copyright 2025 — Sofle Choc Maltron-B Vial-QMK
// SPDX-License-Identifier: GPL-2.0-or-later
// Left-half standalone, Pro Micro RP2040, 7 layers, 32 single-row combos,
// SOCD on GAME layer, cat-lock, Q+W+E game entry, 50ms pulse.

#include QMK_KEYBOARD_H
#include "action_layer.h"
#include "process_combo.h"
#include "process_tap_dance.h"
#include "rgb_matrix.h"
#include "oled_driver.h"
#include "wpm.h"
#include <string.h>
#include <stdio.h>

// ============================================================
//  Layer enum
// ============================================================
enum sofle_layers {
    _BASE = 0,
    _NUM,
    _SYM,
    _NAV,
    _CFG,
    _CAT,
    _GAME,
};

// ============================================================
//  Custom keycodes
// ============================================================
enum custom_keycodes {
    CK_ENC = SAFE_RANGE,   // encoder push — per-layer action
    CK_GAMETOG,            // toggle _GAME layer
    CK_CATTOG,             // toggle _CAT layer
};

// ============================================================
//  Tap-dance enum (12 entries, _GAME layer only)
// ============================================================
enum tap_dance_ids {
    TDX_1 = 0, TDX_2, TDX_3, TDX_4, TDX_5,
    TDX_R, TDX_T, TDX_Y, TDX_G, TDX_F, TDX_Z, TDX_X,
};

// ============================================================
//  Combo enum
// ============================================================
enum combo_ids {
    CMB_DOT = 0, CMB_COMMA, CMB_APOS, CMB_SEMI, CMB_COLON,
    CMB_EXCL, CMB_QUES, CMB_DQUOT, CMB_SLASH, CMB_BSLASH,
    CMB_TAB, CMB_ESC, CMB_DEL, CMB_CAPS, CMB_SALL,
    CMB_UNDO, CMB_COPY, CMB_PASTE, CMB_CUT,
    CMB_PAREN, CMB_BRACK, CMB_BRACE, CMB_ANGLE,
    CMB_ARROW, CMB_DCOL, CMB_NEQ, CMB_EEQ,
    CMB_GTE, CMB_LTE, CMB_AND, CMB_OR,
    CMB_INC,
    COMBO_LENGTH
};

// ============================================================
//  Keymaps — LAYOUT macro, right half all KC_NO (left-only build)
//  Sofle Choc LAYOUT order: 6 cols repeated L/R, 5 rows,
//  then 5 thumb keys L + 5 thumb keys R.
// ============================================================
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

// ----------------------------------------------------------
// Layer 0 — BASE (frequency-optimized, all 26 letters)
// Row 0: P  B  V  K  J  X          (rarest 6 — top row)
// Row 1: N  R  D  U  L  A          (mid-high frequency)
// Row 2: S  T  H  E  I  O  (HOME)  THE = inward roll ring→mid→idx
// Row 3: M  F  Y  G  C  W          (home-row mods: GUI ALT CTL SFT)
// Thumb: Z  ENT  LT(NUM,SPC)  LT(SYM,BSPC)  Q
// Punctuation and operators on combos (see combo section):
// every chord is one row, columns 1-4, rows 1-3, none on row 0
// ----------------------------------------------------------
[_BASE] = LAYOUT(
    KC_P,    KC_B,    KC_V,    KC_K,    KC_J,    KC_X,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_N,    KC_R,    KC_D,    KC_U,    KC_L,    KC_A,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_S,    KC_T,    KC_H,    KC_E,    KC_I,    KC_O,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    LGUI_T(KC_M), LALT_T(KC_F), LCTL_T(KC_Y), LSFT_T(KC_G), KC_C, KC_W,
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_Z,    KC_ENT,  LT(_NUM,KC_SPC), LT(_SYM,KC_BSPC), KC_Q,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

// ----------------------------------------------------------
// Layer 1 — NUM (redesigned)
// Row 0: 1  2  3  4  5  6       shift = ! @ # $ % ^
// Row 1: 7  8  9  .  +  ENT     shift = & * ( . +
// Row 2: F1 F2 F3 F4 F5 F6
// Row 3: GUI ALT CTL SFT *  -   (GACS order, no numbers)
// Thumb: 0  _  _  _  NAV
// ----------------------------------------------------------
[_NUM] = LAYOUT(
    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_7,    KC_8,    KC_9,    KC_DOT,  KC_PLUS, KC_ENT,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, KC_ASTR, KC_MINS,
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_0,    KC_TRNS, KC_TRNS, KC_TRNS, MO(_NAV),
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

// ----------------------------------------------------------
// Layer 2 — SYM
// Row 0: KC_NO x6  (dead keys — no output)
// Row 1: `  ^  &  *  (  )
// Row 2: "  -  =  [  ]  \     (HOME ROW)
// Row 3: ?  _  +  {  }  |
// Thumb: GUI ALT CTL NAV HELD
// ----------------------------------------------------------
[_SYM] = LAYOUT(
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_GRV,  KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_DQUO, KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_QUES, KC_UNDS, KC_PLUS, KC_LCBR, KC_RCBR, KC_PIPE,
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_LGUI, KC_LALT, KC_LCTL, MO(_NAV), KC_TRNS,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

// ----------------------------------------------------------
// Layer 3 — NAV
// Row 0: ESC HOME UP  END  PGUP INS
// Row 1: TAB LEFT DOWN RGHT PGDN DEL
// Row 2: BTN1 MS_L MS_D MS_R BTN2 BTN3
// Row 3: GUI ALT CTL SFT CFG  CAPS
// Thumb: _ _ _ _ _
// ----------------------------------------------------------
[_NAV] = LAYOUT(
    KC_ESC,  KC_HOME, KC_UP,   KC_END,  KC_PGUP, KC_INS,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_TAB,  KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, KC_DEL,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    MS_BTN1, MS_LEFT, MS_DOWN, MS_RGHT, MS_BTN2, MS_BTN3,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, MO(_CFG),KC_CAPS,
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

// ----------------------------------------------------------
// Layer 4 — CFG (RGB / boot / custom keycodes)
// ----------------------------------------------------------
[_CFG] = LAYOUT(
    QK_BOOT, EE_CLR,  RM_TOGG, RM_NEXT, RM_HUEU, RM_HUED,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_F1,   KC_F2,   KC_F3,   KC_F4,   RM_VALU, RM_VALD,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_F5,   KC_F6,   KC_F7,   KC_F8,   RM_SATU, RM_SATD,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_F9,   KC_F10,  KC_F11,  KC_F12,  CK_GAMETOG, CK_CATTOG,
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

// ----------------------------------------------------------
// Layer 5 — CAT (all keys dead, cat-lock active)
// Only CK_CATTOG on row 3 col 5 to unlock.
// ----------------------------------------------------------
[_CAT] = LAYOUT(
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   CK_CATTOG,
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,

    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

// ----------------------------------------------------------
// Layer 6 — GAME (WASD diamond, SOCD, tap-dance on surround)
// Row 0: ESC  TD1  TD2  TD3  TD4  TD5
// Row 1: TAB  Q    W    E    TDR  TDT
// Row 2: SFT  A    S    D    TDF  TDG
// Row 3: CTL  TDZ  TDX  C    V    TDY
// Thumb: GTOG ALT  SPC  ENT  BSPC
// Entry: Q+W+E held 500ms on any layer
// Exit:  hold encoder 500ms, or CK_GAMETOG
// ----------------------------------------------------------
[_GAME] = LAYOUT(
    KC_ESC,    TD(TDX_1), TD(TDX_2), TD(TDX_3), TD(TDX_4), TD(TDX_5),
    KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,

    KC_TAB,    KC_Q,      KC_W,      KC_E,      TD(TDX_R), TD(TDX_T),
    KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,

    KC_LSFT,   KC_A,      KC_S,      KC_D,      TD(TDX_F), TD(TDX_G),
    KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,

    KC_LCTL,   TD(TDX_Z), TD(TDX_X), KC_C,      KC_V,      TD(TDX_Y),
    CK_ENC,  KC_NO,   // encoder press (left), encoder press (right)
    KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO,

    CK_GAMETOG, KC_LALT,  KC_SPC,    KC_ENT,    KC_BSPC,
    KC_NO,     KC_NO,     KC_NO,     KC_NO,     KC_NO
),

};

// ============================================================
//  Encoder map — per layer
// ============================================================
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_NUM]  = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN) },
    [_SYM]  = { ENCODER_CCW_CW(KC_LEFT, KC_RGHT) },
    [_NAV]  = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU) },
    [_CFG]  = { ENCODER_CCW_CW(RM_VALD, RM_VALU)  },
    [_CAT]  = { ENCODER_CCW_CW(KC_NO,   KC_NO)    },
    [_GAME] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  },
};
#endif

// ============================================================
//  Pulse state (50ms magenta on combo trigger key)
// ============================================================
// NO_LED already defined by rgb_matrix_types.h as 255
static uint8_t  pulse_row      = NO_LED;
static uint8_t  pulse_col      = NO_LED;
static uint32_t pulse_until_ms = 0;

static void trigger_pulse(uint8_t row, uint8_t col) {
    pulse_row      = row;
    pulse_col      = col;
    pulse_until_ms = timer_read32() + 50;
}

// LED index lookup — left half only, 29 LEDs
static const uint8_t led_lut[5][6] = {
    { 28, 21, 20, 11, 10,  0 },
    { 27, 22, 19, 12,  9,  1 },
    { 26, 23, 18, 13,  8,  2 },
    { 25, 24, 17, 14,  7,  3 },
    { 16, 15,  6,  5,  4, NO_LED },
};

// ============================================================
//  Combo key arrays (PROGMEM)
//  All punctuation, editing, clipboard, brackets, and operators
//  are combos — every physical key is a letter.
//
//  RULES
//   * Every chord uses keys from ONE row (no cross-row chords).
//   * Chords use columns 1-4 only (never column 0 or 5).
//   * Each row has 4 usable keys = 6 pairs + 4 triples + 1 quad
//     = 11 chords. Rows 2 (home) and 3 are filled first; row 1
//     holds the 10 that do not fit. Row 0 (top) has NO chords.
//   * Overlapping chords are fine: QMK fires the longest chord
//     whose keys all land within COMBO_TERM.
//
//  Chord keys (row, col):
//    R1:  R(1,1) D(1,2) U(1,3) L(1,4)
//    R2:  T(2,1) H(2,2) E(2,3) I(2,4)   HOME
//    R3:  F(3,1) Y(3,2) G(3,3) C(3,4)   F Y G are home-row mods
//
//  Row 3 F Y G are mod-taps, so their chords must use the full
//  mod-tap keycode (QMK matches combo keys on the exact keycode).
// ============================================================
#define CK_F LALT_T(KC_F)
#define CK_Y LCTL_T(KC_Y)
#define CK_G LSFT_T(KC_G)

const uint16_t PROGMEM cmb00[] = { KC_E , KC_I , COMBO_END };  // .        R2 E+I
const uint16_t PROGMEM cmb01[] = { KC_T , KC_H , COMBO_END };  // ,        R2 T+H
const uint16_t PROGMEM cmb02[] = { KC_H , KC_E , COMBO_END };  // '        R2 H+E
const uint16_t PROGMEM cmb03[] = { KC_H , KC_I , COMBO_END };  // ;        R2 H+I
const uint16_t PROGMEM cmb04[] = { KC_T , KC_E , COMBO_END };  // :        R2 T+E
const uint16_t PROGMEM cmb05[] = { KC_H , KC_E , KC_I , COMBO_END };  // !        R2 H+E+I
const uint16_t PROGMEM cmb06[] = { KC_T , KC_I , COMBO_END };  // ?        R2 T+I
const uint16_t PROGMEM cmb07[] = { KC_T , KC_H , KC_E , COMBO_END };  // "        R2 T+H+E
const uint16_t PROGMEM cmb08[] = { KC_R , KC_L , COMBO_END };  // /        R1 R+L
const uint16_t PROGMEM cmb09[] = { KC_D , KC_L , COMBO_END };  // backslash R1 D+L
const uint16_t PROGMEM cmb10[] = { KC_T , KC_H , KC_I , COMBO_END };  // Tab      R2 T+H+I
const uint16_t PROGMEM cmb11[] = { KC_T , KC_E , KC_I , COMBO_END };  // Esc      R2 T+E+I
const uint16_t PROGMEM cmb12[] = { KC_T , KC_H , KC_E , KC_I , COMBO_END };  // Del      R2 T+H+E+I
const uint16_t PROGMEM cmb13[] = { KC_R , KC_D , KC_L , COMBO_END };  // Caps     R1 R+D+L
const uint16_t PROGMEM cmb14[] = { CK_F , CK_Y , CK_G , COMBO_END };  // SelAll   R3 F+Y+G
const uint16_t PROGMEM cmb15[] = { CK_F , CK_Y , COMBO_END };  // Undo     R3 F+Y
const uint16_t PROGMEM cmb16[] = { CK_Y , CK_G , COMBO_END };  // Copy     R3 Y+G
const uint16_t PROGMEM cmb17[] = { CK_Y , KC_C , COMBO_END };  // Paste    R3 Y+C
const uint16_t PROGMEM cmb18[] = { CK_F , CK_G , COMBO_END };  // Cut      R3 F+G
const uint16_t PROGMEM cmb19[] = { KC_R , KC_D , COMBO_END };  // ()       R1 R+D
const uint16_t PROGMEM cmb20[] = { KC_D , KC_U , COMBO_END };  // []       R1 D+U
const uint16_t PROGMEM cmb21[] = { KC_R , KC_U , COMBO_END };  // {}       R1 R+U
const uint16_t PROGMEM cmb22[] = { KC_U , KC_L , COMBO_END };  // <>       R1 U+L
const uint16_t PROGMEM cmb23[] = { CK_F , KC_C , COMBO_END };  // ->       R3 F+C
const uint16_t PROGMEM cmb24[] = { CK_G , KC_C , COMBO_END };  // ::       R3 G+C
const uint16_t PROGMEM cmb25[] = { CK_Y , CK_G , KC_C , COMBO_END };  // !=       R3 Y+G+C
const uint16_t PROGMEM cmb26[] = { CK_F , CK_Y , KC_C , COMBO_END };  // ==       R3 F+Y+C
const uint16_t PROGMEM cmb27[] = { KC_D , KC_U , KC_L , COMBO_END };  // >=       R1 D+U+L
const uint16_t PROGMEM cmb28[] = { KC_R , KC_D , KC_U , COMBO_END };  // <=       R1 R+D+U
const uint16_t PROGMEM cmb29[] = { CK_F , CK_G , KC_C , COMBO_END };  // &&       R3 F+G+C
const uint16_t PROGMEM cmb30[] = { CK_F , CK_Y , CK_G , KC_C , COMBO_END };  // ||       R3 F+Y+G+C
const uint16_t PROGMEM cmb31[] = { KC_R , KC_U , KC_L , COMBO_END };  // #include R1 R+U+L

combo_t key_combos[COMBO_LENGTH] = {
    [CMB_DOT]    = COMBO_ACTION(cmb00),
    [CMB_COMMA]  = COMBO_ACTION(cmb01),
    [CMB_APOS]   = COMBO_ACTION(cmb02),
    [CMB_SEMI]   = COMBO_ACTION(cmb03),
    [CMB_COLON]  = COMBO_ACTION(cmb04),
    [CMB_EXCL]   = COMBO_ACTION(cmb05),
    [CMB_QUES]   = COMBO_ACTION(cmb06),
    [CMB_DQUOT]  = COMBO_ACTION(cmb07),
    [CMB_SLASH]  = COMBO_ACTION(cmb08),
    [CMB_BSLASH] = COMBO_ACTION(cmb09),
    [CMB_TAB]    = COMBO_ACTION(cmb10),
    [CMB_ESC]    = COMBO_ACTION(cmb11),
    [CMB_DEL]    = COMBO_ACTION(cmb12),
    [CMB_CAPS]   = COMBO_ACTION(cmb13),
    [CMB_SALL]   = COMBO_ACTION(cmb14),
    [CMB_UNDO]   = COMBO_ACTION(cmb15),
    [CMB_COPY]   = COMBO_ACTION(cmb16),
    [CMB_PASTE]  = COMBO_ACTION(cmb17),
    [CMB_CUT]    = COMBO_ACTION(cmb18),
    [CMB_PAREN]  = COMBO_ACTION(cmb19),
    [CMB_BRACK]  = COMBO_ACTION(cmb20),
    [CMB_BRACE]  = COMBO_ACTION(cmb21),
    [CMB_ANGLE]  = COMBO_ACTION(cmb22),
    [CMB_ARROW]  = COMBO_ACTION(cmb23),
    [CMB_DCOL]   = COMBO_ACTION(cmb24),
    [CMB_NEQ]    = COMBO_ACTION(cmb25),
    [CMB_EEQ]    = COMBO_ACTION(cmb26),
    [CMB_GTE]    = COMBO_ACTION(cmb27),
    [CMB_LTE]    = COMBO_ACTION(cmb28),
    [CMB_AND]    = COMBO_ACTION(cmb29),
    [CMB_OR]     = COMBO_ACTION(cmb30),
    [CMB_INC]    = COMBO_ACTION(cmb31),
};

// ============================================================
//  Chords fire only on BASE. COMBO_ONLY_FROM_LAYER reads chord keys
//  from BASE on every layer, so without this gate WASD on the GAME
//  layer (physical T H E I) would fire punctuation chords.
// ============================================================
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return get_highest_layer(layer_state | default_layer_state) == _BASE;
}

// ============================================================
//  Combo event handler — fires output + triggers LED pulse
// ============================================================
void process_combo_event(uint16_t combo_index, bool pressed) {
    if (!pressed) return;

    switch (combo_index) {
        // PUNCTUATION — pulse on first key's position
        case CMB_DOT:    tap_code(KC_DOT);         trigger_pulse(2,3); break;
        case CMB_COMMA:  tap_code(KC_COMM);        trigger_pulse(2,1); break;
        case CMB_APOS:   tap_code(KC_QUOT);        trigger_pulse(2,2); break;
        case CMB_SEMI:   tap_code(KC_SCLN);        trigger_pulse(2,2); break;
        case CMB_COLON:  tap_code16(KC_COLN);       trigger_pulse(2,1); break;
        case CMB_EXCL:   tap_code16(KC_EXLM);       trigger_pulse(2,2); break;
        case CMB_QUES:   tap_code16(KC_QUES);        trigger_pulse(2,1); break;
        case CMB_DQUOT:  tap_code16(KC_DQUO);       trigger_pulse(2,1); break;
        case CMB_SLASH:  tap_code(KC_SLSH);        trigger_pulse(1,1); break;
        case CMB_BSLASH: tap_code(KC_BSLS);        trigger_pulse(1,2); break;

        // EDITING
        case CMB_TAB:    tap_code(KC_TAB);         trigger_pulse(2,1); break;
        case CMB_ESC:    tap_code(KC_ESC);         trigger_pulse(2,1); break;
        case CMB_DEL:    tap_code(KC_DEL);         trigger_pulse(2,1); break;
        case CMB_CAPS:   tap_code(KC_CAPS);        trigger_pulse(1,1); break;
        case CMB_SALL:   tap_code16(LCTL(KC_A));   trigger_pulse(3,1); break;

        // CLIPBOARD
        case CMB_UNDO:   tap_code16(LCTL(KC_Z));   trigger_pulse(3,1); break;
        case CMB_COPY:   tap_code16(LCTL(KC_C));   trigger_pulse(3,2); break;
        case CMB_PASTE:  tap_code16(LCTL(KC_V));   trigger_pulse(3,2); break;
        case CMB_CUT:    tap_code16(LCTL(KC_X));   trigger_pulse(3,1); break;

        // BRACKETS — cursor between
        case CMB_PAREN:
            send_string("()");
            tap_code(KC_LEFT);
            trigger_pulse(1,1);
            break;
        case CMB_BRACK:
            send_string("[]");
            tap_code(KC_LEFT);
            trigger_pulse(1,2);
            break;
        case CMB_BRACE:
            send_string("{}");
            tap_code(KC_LEFT);
            trigger_pulse(1,1);
            break;
        case CMB_ANGLE:
            send_string("<>");
            tap_code(KC_LEFT);
            trigger_pulse(1,3);
            break;

        // OPERATORS
        case CMB_ARROW:  send_string("->");        trigger_pulse(3,1); break;
        case CMB_DCOL:   send_string("::");        trigger_pulse(3,3); break;
        case CMB_NEQ:    send_string("!=");        trigger_pulse(3,2); break;
        case CMB_EEQ:    send_string("==");        trigger_pulse(3,1); break;
        case CMB_GTE:    send_string(">=");        trigger_pulse(1,2); break;
        case CMB_LTE:    send_string("<=");        trigger_pulse(1,1); break;
        case CMB_AND:    send_string("&&");        trigger_pulse(3,1); break;
        case CMB_OR:     send_string("||");        trigger_pulse(3,1); break;
        case CMB_INC:    send_string("#include "); trigger_pulse(1,1); break;
    }
}

// ============================================================
//  Tap dance — 12 entries for _GAME layer
//  Single tap: keycode; double tap: F-key equivalent
// ============================================================
tap_dance_action_t tap_dance_actions[] = {
    [TDX_1] = ACTION_TAP_DANCE_DOUBLE(KC_1,  KC_F1),
    [TDX_2] = ACTION_TAP_DANCE_DOUBLE(KC_2,  KC_F2),
    [TDX_3] = ACTION_TAP_DANCE_DOUBLE(KC_3,  KC_F3),
    [TDX_4] = ACTION_TAP_DANCE_DOUBLE(KC_4,  KC_F4),
    [TDX_5] = ACTION_TAP_DANCE_DOUBLE(KC_5,  KC_F5),
    [TDX_R] = ACTION_TAP_DANCE_DOUBLE(KC_R,  KC_F6),
    [TDX_T] = ACTION_TAP_DANCE_DOUBLE(KC_T,  KC_F7),
    [TDX_Y] = ACTION_TAP_DANCE_DOUBLE(KC_Y,  KC_F8),
    [TDX_G] = ACTION_TAP_DANCE_DOUBLE(KC_G,  KC_F9),
    [TDX_F] = ACTION_TAP_DANCE_DOUBLE(KC_F,  KC_F10),
    [TDX_Z] = ACTION_TAP_DANCE_DOUBLE(KC_Z,  KC_F11),
    [TDX_X] = ACTION_TAP_DANCE_DOUBLE(KC_X,  KC_F12),
};

// ============================================================
//  SOCD — last-input-priority on W/S, A/D, Q/E (_GAME only)
// ============================================================
typedef struct {
    uint16_t a, b;
    bool a_held, b_held;
} socd_pair_t;

static socd_pair_t socd[3] = {
    { KC_W, KC_S, false, false },
    { KC_A, KC_D, false, false },
    { KC_Q, KC_E, false, false },
};

static bool socd_handle(uint16_t kc, bool pressed) {
    if (!IS_LAYER_ON(_GAME)) return true;
    for (uint8_t i = 0; i < 3; i++) {
        socd_pair_t *p = &socd[i];
        bool is_a = (kc == p->a);
        bool is_b = (kc == p->b);
        if (!is_a && !is_b) continue;

        if (pressed) {
            if (is_a) p->a_held = true; else p->b_held = true;
            if (is_a && p->b_held) unregister_code(p->b);
            if (is_b && p->a_held) unregister_code(p->a);
            register_code(kc);
        } else {
            if (is_a) p->a_held = false; else p->b_held = false;
            unregister_code(kc);
            if (is_a && p->b_held) register_code(p->b);
            if (is_b && p->a_held) register_code(p->a);
        }
        return false;
    }
    return true;
}

static void socd_release_all(void) {
    for (uint8_t i = 0; i < 3; i++) {
        if (socd[i].a_held) { unregister_code(socd[i].a); socd[i].a_held = false; }
        if (socd[i].b_held) { unregister_code(socd[i].b); socd[i].b_held = false; }
    }
}

// ============================================================
//  Cat-lock — Ctrl+Alt+Shift held alone >= 500ms → _CAT
// ============================================================
static bool     cat_locked    = false;
static uint32_t csa_held_from = 0;

static void catlock_tick(void) {
    uint8_t m   = get_mods();
    uint8_t csa = MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LSFT);
    if ((m & csa) == csa && (m & ~csa) == 0) {
        if (csa_held_from == 0) csa_held_from = timer_read32();
        else if (!cat_locked && timer_elapsed32(csa_held_from) >= 500) {
            cat_locked = true;
            layer_on(_CAT);
            csa_held_from = 0;
        }
    } else {
        csa_held_from = 0;
    }
}

// ============================================================
//  Game entry — Q+W+E held >= 500ms (any layer except _GAME/_CAT)
// ============================================================
static bool     qwe_q = false, qwe_w = false, qwe_e = false;
static uint32_t qwe_from = 0;

static void qwe_track(uint16_t kc, bool pressed) {
    if      (kc == KC_Q) qwe_q = pressed;
    else if (kc == KC_W) qwe_w = pressed;
    else if (kc == KC_E) qwe_e = pressed;
}

static void gameentry_tick(void) {
    if (IS_LAYER_ON(_GAME) || IS_LAYER_ON(_CAT)) { qwe_from = 0; return; }
    if (qwe_q && qwe_w && qwe_e) {
        if (qwe_from == 0) qwe_from = timer_read32();
        else if (timer_elapsed32(qwe_from) >= 500) {
            layer_move(_GAME);
            qwe_from = 0;
        }
    } else {
        qwe_from = 0;
    }
}

// ============================================================
//  Encoder push — long press (>= 500ms) exits _GAME
// ============================================================
static uint32_t enc_pressed_at = 0;

// ============================================================
//  process_record_user
// ============================================================
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Track Q/W/E for game-entry detection
    qwe_track(keycode, record->event.pressed);

    // Cat-lock gate — eat everything except CK_CATTOG
    if (cat_locked && keycode != CK_CATTOG &&
        keycode != KC_LCTL && keycode != KC_LALT && keycode != KC_LSFT) {
        return false;
    }

    // SOCD intercept for GAME layer
    if (!socd_handle(keycode, record->event.pressed)) return false;

    switch (keycode) {

        case CK_ENC:
            if (record->event.pressed) {
                enc_pressed_at = timer_read32();
            } else {
                if (IS_LAYER_ON(_GAME) && timer_elapsed32(enc_pressed_at) >= 500) {
                    socd_release_all();
                    layer_off(_GAME);
                } else {
                    // Short press: per-layer action
                    uint8_t layer = get_highest_layer(layer_state);
                    switch (layer) {
                        case _NUM:  tap_code(KC_ENT);  break;
                        case _SYM:  tap_code(KC_TAB);  break;
                        case _NAV:  tap_code(MS_BTN3); break;
                        case _CFG:  rgb_matrix_toggle(); break;
                        default:    tap_code(KC_MUTE); break;
                    }
                }
                enc_pressed_at = 0;
            }
            return false;

        case CK_GAMETOG:
            if (record->event.pressed) {
                if (IS_LAYER_ON(_GAME)) { socd_release_all(); layer_off(_GAME); }
                else                    { layer_move(_GAME); }
            }
            return false;

        case CK_CATTOG:
            if (record->event.pressed) {
                if (cat_locked) { cat_locked = false; layer_off(_CAT); }
                else            { cat_locked = true;  layer_on(_CAT);  }
            }
            return false;
    }
    return true;
}

// ============================================================
//  housekeeping_task_user — runs every matrix scan
// ============================================================
void housekeeping_task_user(void) {
    catlock_tick();
    gameentry_tick();
}

// ============================================================
//  layer_state_set_user — RGB mode per layer + SOCD cleanup
// ============================================================
layer_state_t layer_state_set_user(layer_state_t state) {
    static uint8_t prev = _BASE;
    uint8_t now = get_highest_layer(state);

    if (prev == _GAME && now != _GAME) {
        socd_release_all();
    }
    prev = now;

    switch (now) {
        case _BASE:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(0, 255, 200);
            break;
        case _NUM:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(21, 255, 200);
            break;
        case _SYM:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(43, 255, 200);
            break;
        case _NAV:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(85, 255, 200);
            break;
        case _CFG:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(170, 255, 200);
            break;
        case _CAT:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(213, 255, 200);
            break;
        case _GAME:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
            rgb_matrix_sethsv_noeeprom(191, 255, 140);
            break;
    }
    return state;
}

// ============================================================
//  RGB Matrix indicators — per-key overrides
// ============================================================
static void hsv_led(uint8_t led, uint8_t h, uint8_t s, uint8_t v) {
    if (led == NO_LED) return;
    HSV hsv = {h, s, v};
    RGB rgb = hsv_to_rgb(hsv);
    rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);

    // Cat-lock: left LEDs violet, right LEDs off
    if (cat_locked || layer == _CAT) {
        for (uint8_t i = led_min; i < led_max; i++) {
            if (i < 29) hsv_led(i, 213, 255, 200);
            else        rgb_matrix_set_color(i, 0, 0, 0);
        }
        // Still paint pulse on top
        goto pulse;
    }

    // GAME layer per-key colors
    if (layer == _GAME) {
        // WASD: burnt yellow (hue 30)
        uint8_t wasd[4][2] = {{1,2},{2,1},{2,2},{2,3}}; // W A S D
        for (uint8_t i = 0; i < 4; i++) {
            uint8_t led = led_lut[wasd[i][0]][wasd[i][1]];
            if (led >= led_min && led < led_max && led != NO_LED)
                hsv_led(led, 30, 255, 220);
        }
        // Q E and surrounding: burnt orange (hue 15)
        uint8_t ring[8][2] = {
            {0,1},{0,2},{0,3},{0,4},{0,5}, // row 0
            {1,1},{1,4},{1,5}              // Q, TDR, TDT
        };
        for (uint8_t i = 0; i < 8; i++) {
            uint8_t led = led_lut[ring[i][0]][ring[i][1]];
            if (led >= led_min && led < led_max && led != NO_LED)
                hsv_led(led, 15, 255, 160);
        }
        // Number row: ice white (hue 140, low sat)
        for (uint8_t c = 1; c < 6; c++) {
            uint8_t led = led_lut[0][c];
            if (led >= led_min && led < led_max && led != NO_LED)
                hsv_led(led, 140, 30, 255);
        }
        // Thumb T5 (BSPC col 4): ice yellow
        { uint8_t led = led_lut[4][4];
          if (led >= led_min && led < led_max && led != NO_LED)
              hsv_led(led, 38, 30, 255); }
        // Thumbs T1-T4: ice white
        for (uint8_t c = 0; c < 4; c++) {
            uint8_t led = led_lut[4][c];
            if (led >= led_min && led < led_max && led != NO_LED)
                hsv_led(led, 140, 30, 255);
        }
        // Mod column (ESC/TAB/SFT/CTL): deep purple
        uint8_t mods[4][2] = {{0,0},{1,0},{2,0},{3,0}};
        for (uint8_t i = 0; i < 4; i++) {
            uint8_t led = led_lut[mods[i][0]][mods[i][1]];
            if (led >= led_min && led < led_max && led != NO_LED)
                hsv_led(led, 191, 255, 130);
        }
    }

pulse:
    // 50ms pulse — magenta on trigger key
    if (pulse_row != NO_LED && timer_elapsed32(pulse_until_ms - 50) < 50) {
        uint8_t led = (pulse_row < 5 && pulse_col < 6) ? led_lut[pulse_row][pulse_col] : NO_LED;
        if (led != NO_LED && led >= led_min && led < led_max) {
            rgb_matrix_set_color(led, 255, 0, 255);
        }
    } else if (timer_elapsed32(pulse_until_ms - 50) >= 50) {
        pulse_row = NO_LED;
    }

    return false;
}

// ============================================================
//  OLED
// ============================================================
#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

// 24x24 bitmaps — 3 page rows x 24 bytes each = 72 bytes
// Page format: each byte = 8 vertical pixels, LSB = top

static const char PROGMEM bmp_base[72] = {
    // Keyboard icon — row of keys outline
    0x00,0x00,0xFE,0x82,0x82,0x82,0xFE,0x00,0x00,0xFE,0x82,0x82,
    0x82,0xFE,0x00,0x00,0xFE,0x82,0x82,0x82,0xFE,0x00,0x00,0x00,
    0x00,0x00,0xFF,0x81,0x81,0x81,0xFF,0x00,0x00,0xFF,0x81,0x81,
    0x81,0xFF,0x00,0x00,0xFF,0x81,0x81,0x81,0xFF,0x00,0x00,0x00,
    0x00,0x00,0x3F,0x20,0x20,0x20,0x3F,0x00,0x00,0x3F,0x20,0x20,
    0x20,0x3F,0x00,0x00,0x3F,0x20,0x20,0x20,0x3F,0x00,0x00,0x00,
};

static const char PROGMEM bmp_num[72] = {
    // Large "1 2 3" digit suggestion
    0x00,0x04,0xFE,0x00,0xE2,0x92,0x92,0x8E,0x00,0xF8,0x24,0x22,
    0x24,0xF8,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0xFF,0x00,0x07,0x04,0x04,0x07,0x00,0x07,0x04,0x04,
    0x07,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x3F,0x00,0x38,0x20,0x20,0x38,0x00,0x38,0x20,0x20,
    0x38,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static const char PROGMEM bmp_sym[72] = {
    // Dollar-sign-like symbol
    0x00,0x44,0x44,0xFE,0x44,0x44,0x00,0x38,0x44,0x44,0x38,0x00,
    0x38,0x44,0x44,0x38,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x11,0x11,0x7F,0x11,0x11,0x00,0x0E,0x11,0x11,0x0E,0x00,
    0x0E,0x11,0x11,0x0E,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static const char PROGMEM bmp_nav[72] = {
    // Arrow cross
    0x00,0x00,0x00,0x80,0xC0,0xE0,0xC0,0x80,0x00,0xE0,0x00,0xE0,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x01,0x03,0xFF,0x03,0x01,0x00,0xFF,0x00,0xFF,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x01,0x03,0x01,0x00,0x00,0x03,0x00,0x03,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static const char PROGMEM bmp_cfg[72] = {
    // Gear/wrench suggestion
    0x00,0xC0,0xF0,0xFC,0xF0,0xC0,0x00,0xFC,0x02,0x02,0x02,0xFC,
    0x00,0xC0,0xF0,0xFC,0xF0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x03,0x0F,0x3F,0x0F,0x03,0x00,0x3F,0x20,0x20,0x20,0x3F,
    0x00,0x03,0x0F,0x3F,0x0F,0x03,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static const char PROGMEM bmp_cat[72] = {
    // Cat ears + face outline
    0x00,0xE0,0xF0,0xF8,0xF0,0xE0,0x00,0xF8,0x04,0x02,0x02,0x04,
    0xF8,0x00,0xE0,0xF0,0xF8,0xF0,0xE0,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x01,0xFF,0x01,0x00,0x00,0xFF,0x00,0x66,0x00,0xFF,
    0x00,0x00,0x00,0x01,0xFF,0x01,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x07,0x00,0x00,0x00,0x07,0x04,0x04,0x04,0x07,
    0x00,0x00,0x00,0x00,0x07,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static const char PROGMEM bmp_game[72] = {
    // Gamepad outline
    0x00,0xF0,0xF8,0xFC,0x04,0xE4,0xE4,0x04,0xFC,0xFC,0x04,0xE4,
    0xE4,0x04,0xFC,0xF8,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0xFF,0xFF,0xFF,0xE0,0xE3,0xE3,0xE0,0xFF,0xFF,0xE0,0xE3,
    0xE3,0xE0,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x0F,0x1F,0x3F,0x00,0x07,0x07,0x00,0x3F,0x3F,0x00,0x07,
    0x07,0x00,0x3F,0x1F,0x0F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static void render_bitmap(const char *bmp) {
    for (uint8_t page = 0; page < 3; page++) {
        oled_set_cursor(0, page);
        oled_write_raw_P(bmp + page * 24, 24);
    }
}

static void render_wpm(void) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%3u", get_current_wpm());
    oled_set_cursor(0, 14);
    oled_write_P(PSTR("WPM"), false);
    oled_set_cursor(0, 15);
    oled_write(buf, false);
}

static void render_socd_indicator(void) {
    // Show which SOCD pair is conflicting (both held)
    oled_set_cursor(0, 11);
    if (socd[0].a_held && socd[0].b_held) oled_write_P(PSTR("WS   "), true);
    else if (socd[1].a_held && socd[1].b_held) oled_write_P(PSTR("AD   "), true);
    else if (socd[2].a_held && socd[2].b_held) oled_write_P(PSTR("QE   "), true);
    else oled_write_P(PSTR("     "), false);
}

bool oled_task_user(void) {
    uint8_t layer = get_highest_layer(layer_state);

    switch (layer) {
        case _BASE: render_bitmap(bmp_base);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("BASE "), false);
                    break;
        case _NUM:  render_bitmap(bmp_num);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("NUM  "), false);
                    break;
        case _SYM:  render_bitmap(bmp_sym);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("SYM  "), false);
                    break;
        case _NAV:  render_bitmap(bmp_nav);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("NAV  "), false);
                    break;
        case _CFG:  render_bitmap(bmp_cfg);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("CFG  "), false);
                    break;
        case _CAT:  render_bitmap(bmp_cat);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("LOCK "), true);
                    oled_set_cursor(0, 5);
                    oled_write_P(PSTR("CAT  "), true);
                    break;
        case _GAME: render_bitmap(bmp_game);
                    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("GAME "), false);
                    oled_set_cursor(0, 5);
                    oled_write_P(PSTR("WASD "), false);
                    render_socd_indicator();
                    break;
        default:    oled_set_cursor(0, 4);
                    oled_write_P(PSTR("???? "), false);
                    break;
    }

    render_wpm();
    return false;
}

#endif // OLED_ENABLE

// ============================================================
//  keyboard_post_init_user — set initial RGB
// ============================================================
void keyboard_post_init_user(void) {
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_GRADIENT_UP_DOWN);
    rgb_matrix_sethsv_noeeprom(0, 255, 200);
}
