#include QMK_KEYBOARD_H

#include "keymap_steno.h"

/************************************
 * states
 ************************************/

enum layers {
	_QWERTY,
	_WRKMN,
	_MOVE,
	_RAISE,
	_LOWER,
	_NUMBERS,
	_ADJUST,
	_STENO
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Qwerty
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │ Tab  │   Q  │   W  │   E  │   R  │   T  │   Y  │   U  │   I  │   O  │   P  │ Del  │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Ctrl*│   A  │   S  │   D  │   F  │   G  │   H  │   J  │   K  │   L  │   ;  │ Bksp │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Shift│   Z  │   X  │   C  │   V  │   B  │   N  │   M  │   ,  │   .  │   /  │RShft │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │      │Number│ GUI  │ Alt  │   Lower*    │    Raise*   │ Move │ RAlt │Steno │RCtrl │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 *
 * ─ Ctrl acts as Esc when tapped.
 * ─ Tapping raise or lower produces space.
 */
[_QWERTY] = LAYOUT(
	KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_DEL,
	LCTL_T(KC_ESC), KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_BSPC,
	KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
	KC_NO, TT(_NUMBERS), KC_LGUI, KC_LALT, LT(_LOWER,KC_ENT), LT(_RAISE,KC_SPC), TT(_MOVE), KC_RALT, KC_NO, KC_RCTL
),

/* Workman
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │ Tab  │   Q  │   D  │   R  │   W  │   B  │   J  │   F  │   U  │   P  │   ;  │ Del  │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Ctrl*│   A  │   S  │   H  │   T  │   G  │   Y  │   N  │   E  │   O  │   I  │ Bksp │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Shift│   Z  │   X  │   M  │   C  │   V  │   K  │   L  │   ,  │   .  │   /  │RShft │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │Qwerty│Number│ GUI  │ Alt  │   Lower*    │    Raise*   │ Move │ RAlt │Steno │RCtrl │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 *
 * ─ Same functionality as Qwerty layer, but with the Workman layout baked in
 */
[_WRKMN] = LAYOUT(
	KC_TAB, KC_Q, KC_D, KC_R, KC_W, KC_B, KC_J, KC_F, KC_U, KC_P, KC_SCLN, KC_DEL,
	LCTL_T(KC_ESC), KC_A, KC_S, KC_H, KC_T, KC_G, KC_Y, KC_N, KC_E, KC_O, KC_I, KC_BSPC,
	KC_LSFT, KC_Z, KC_X, KC_M, KC_C, KC_V, KC_K, KC_L, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
	TO(_QWERTY), TT(_NUMBERS), KC_LGUI, KC_LALT, LT(_LOWER,KC_ENT), LT(_RAISE,KC_SPC), TT(_MOVE), KC_RALT, TG(_STENO), KC_RCTL
),

/* Movement layer
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │ Caps │      │      │PrtSc │ScrLk │Break │ Mute │ Home │ PgDn │ PgUp │ End  │ Del  │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Esc  │ GUI  │ Ctrl │ Shft │ Alt  │   G  │VolUp │  <─  │  Dn  │  Up  │ ─>   │ Bksp │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │      │      │      │      │      │ Calc │VolDn │  \   │ Back │ Fwd  │ Tab  │RShft │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │      │      │      │ Alt  │    Enter    │    Space    │[held]│      │ Ins  │RCtrl │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 *
 * ─ Ctrl acts as Esc when tapped.
 * ─ Tapping raise or lower produces space.
 */
[_MOVE] = LAYOUT(
	KC_CAPS, KC_NO, KC_NO, KC_PSCR, KC_SCRL, KC_PAUS, KC_MUTE, KC_HOME, KC_PGDN, KC_PGUP, KC_END, KC_TRNS,
	KC_ESC, KC_LGUI, KC_LCTL, KC_LSFT, KC_LALT, KC_NO, KC_VOLU, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_TRNS,
	KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_CALC, KC_VOLD, KC_BSLS, KC_WBAK, KC_WFWD, KC_TAB, KC_TRNS,
	KC_NO, KC_NO, KC_NO, KC_LALT, KC_ENT, KC_SPC, KC_TRNS, KC_TRNS, KC_INS, KC_TRNS
),

/* Raise
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │  1   │  2   │  3   │  4   │  5   │  6   │  7   │  8   │  9   │  0   │  -   │  =   │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │  `   │ GUI  │ Ctrl │ Shft │ Alt  │  (   │  )   │ Alt  │ Shft │ Ctrl │ GUI  │ Bksp │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Shft │  '   │ClsTab│PrvTab│NxtTab│  [   │  ]   │PrvTab│NxtTab│ClsTab|  ú*  │RShft │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │  \   │      │ GUI  │ Alt  │   Adjust    │   [held]    │      │      │  ¨*  │RCtrl │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 *
 * ─ Assuming Czech programmers' layout
 *   ─ ú is RAlt+[
 *   ─ ¨ is RAlt+\
 */
[_RAISE] = LAYOUT(
	KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINS, KC_EQL,
	KC_GRV, KC_LGUI, KC_LCTL, KC_LSFT, KC_LALT, KC_LPRN, KC_RPRN, KC_LALT, KC_RSFT, KC_RCTL, KC_LGUI, KC_TRNS,
	KC_TRNS, KC_QUOTE, RCTL(KC_F4), LCTL(LSFT(KC_TAB)), LCTL(KC_TAB), KC_LBRC, KC_RBRC, RCTL(RSFT(KC_TAB)), RCTL(KC_TAB), RCTL(KC_F4), RALT(KC_LBRC), KC_TRNS,
	KC_BSLS, KC_TRNS, KC_LGUI, KC_LALT, MO(_LOWER), KC_TRNS, KC_NO, KC_TRNS, RALT(KC_BSLS), KC_TRNS
),

/* Lower
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │  +   │  ě   │  š   │  č   │  ř   │  ž   │  ý   │  á   │  í   │  é   │RAlt- │  ´   │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │  `   │ GUI  │ Ctrl │ Shft │ Alt  │  (   │  )   │ Alt  │ Shft │ Ctrl │ GUI  │ Bksp │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │ Shft │  '   │ClsTab│PrvTab│NxtTab│  [   │  ]   │PrvTab│NxtTab│ClsTab|  ú   │RShft │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │  \   │      │ GUI  │ Alt  │   [held]    │   Adjust    │      │      │  ¨   │RCtrl │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 *
 * ─ Assuming Czech programmers' layout
 *   ─ Everything is the same like in Raise layer, but top row is with RAlt modifier
 */
[_LOWER] = LAYOUT(
	RALT(KC_1), RALT(KC_2), RALT(KC_3), RALT(KC_4), RALT(KC_5), RALT(KC_6), RALT(KC_7), RALT(KC_8), RALT(KC_9), RALT(KC_0), RALT(KC_MINS), RALT(KC_EQL),
	KC_GRV, KC_LGUI, KC_LCTL, KC_LSFT, KC_LALT, KC_LPRN, KC_RPRN, KC_LALT, KC_RSFT, KC_RCTL, KC_RGUI, KC_TRNS,
	KC_TRNS, KC_QUOTE, RCTL(KC_F4), LCTL(LSFT(KC_TAB)), LCTL(KC_TAB), KC_LBRC, KC_RBRC, RCTL(RSFT(KC_TAB)), LCTL(LSFT(KC_TAB)), RCTL(KC_F4), RALT(KC_LBRC), KC_TRNS,
	KC_BSLS, KC_TRNS, KC_LGUI, KC_LALT, KC_TRNS, MO(_RAISE), KC_NO, KC_TRNS, RALT(KC_BSLS), KC_TRNS
),

/* Numbers
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │      │      │      │PrvDsk│NxtDsk│ClsWnd│NumLk │ Num7 │ Num8 │ Num9 │ Num- │ Del  │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │      │ GUI  │ Ctrl │ Shft │ Alt  │ Undo │ Num/ │ Num4 │ Num5 │ Num6 │ Num+ │ Bksp │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │      │      │ Cut  │ Copy │Paste │      │ Num* │ Num1 │ Num2 │ Num3 |NumEnt│RShft │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │      │[held]│      │ Tab  │   SelAll    │    Num0     │ Num. │ Calc │NumEnt│RCtrl │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 * 
 * ─ PrvDsk/NxtDsk are for Windows virtual desktop switching
 * ─ Cut/copy/paste do Ctrl+Del/Ctrl+Ins/Shift+Ins so that they're functional in terminals
 */
[_NUMBERS] = LAYOUT(
	KC_NO, KC_NO, KC_NO, LCTL(LGUI(KC_LEFT)), LCTL(LGUI(KC_RGHT)), LALT(KC_F4), KC_NUM, KC_P7, KC_P8, KC_P9, KC_PMNS, KC_DEL,
	KC_NO, KC_LGUI, KC_LCTL, KC_LSFT, KC_LALT, LCTL(KC_Z), KC_PSLS, KC_P4, KC_P5, KC_P6, KC_PPLS, KC_BSPC,
	KC_NO, KC_NO, LSFT(KC_DEL), LCTL(KC_INS), LSFT(KC_INS), KC_NO, KC_PAST, KC_P1, KC_P2, KC_P3, KC_PENT, KC_RSFT,
	KC_NO, KC_TRNS, KC_NO, KC_TAB, LCTL(KC_A), KC_P0, KC_PDOT, KC_CALC, KC_PENT, KC_RCTL
),

/* Adjust
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │  F1  │  F2  │  F3  │  F4  │  F5  │  F6  │  F7  │  F8  │  F9  │  F10 │  F11 │  F12 │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │Qwerty│ GUI  │ Ctrl │ Shft │ Alt  │      │      │ Alt  │ Shft │ Ctrl │ GUI  │Steno │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │Wrkmn │      │      │      │      │      │      │      │      │      │      │      │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │      │      │      │      │   [held]    │   [held]    │      │      │Bootld│ Nkro │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 * 
 * ─ Layer activates when both Raise and Lower is held
 */
[_ADJUST] = LAYOUT(
	KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12,
	TO(_QWERTY), KC_LGUI, KC_LCTL, KC_LSFT, KC_LALT, KC_NO, KC_NO, KC_LALT, KC_RSFT, KC_RCTL, KC_RGUI, TO(_STENO),
	TO(_WRKMN), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
	KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, QK_BOOT, NK_TOGG
),

/* Steno
 * ╭──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────╮
 * │      │  S   │  T   │  P   │  H   │  *   │  *   │  F   │  P   │  L   │  T   │  D   │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │Qwerty│  S   │  K   │  W   │  R   │  *   │  *   │  R   │  B   │  G   │  S   │  Z   │
 * ├──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┼──────┤
 * │      │  #   │  #   │  #   │  A   │  O   │  E   │  U   │  #   │  #   │  #   │      │
 * ├──────┼──────┼──────┼──────┼──────┴──────┼──────┴──────┼──────┼──────┼──────┼──────┤
 * │      │      │      │      │             │             │      │      │Qwerty│      │
 * ╰──────┴──────┴──────┴──────┴─────────────┴─────────────┴──────┴──────┴──────┴──────╯
 * 
 * ─ Keys are steno keycodes
 */
[_STENO] = LAYOUT(
	KC_NO, STN_S1, STN_TL, STN_PL, STN_HL, STN_ST1, STN_ST3, STN_FR, STN_PR, STN_LR, STN_TR, STN_DR,
	TO(_QWERTY), STN_S2, STN_KL, STN_WL, STN_RL, STN_ST2, STN_ST4, STN_RR, STN_BR, STN_GR, STN_SR, STN_ZR,
	KC_NO, STN_N1, STN_N2, STN_N3, STN_A, STN_O, STN_E, STN_U, STN_N4, STN_N5, STN_N6, KC_NO,
	KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
)

};

layer_state_t layer_state_set_user(layer_state_t state) {
	return update_tri_layer_state(state, _RAISE, _LOWER, _ADJUST);
}
