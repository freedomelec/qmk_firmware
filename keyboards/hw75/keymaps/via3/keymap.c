#include QMK_KEYBOARD_H

// 定义自定义键码
enum custom_keycodes {
    MY_MACRO = SAFE_RANGE,   // 自定义宏键
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = 
{
    [0] = LAYOUT_11x8(
// 第0行 (14个键)
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,   KC_F11, KC_F12, KC_INS,
        // 第6行 (6个键 - 旋钮编码器区)
        KC_TILDE,   KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_DEL,
        // 第1行 (15个键)
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_PGUP,
        // 第2行 (15个键)
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_ENT, KC_HOME,
        // 第3行 (14个键)
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,   KC_END,
        // 第4行 (14个键)
        KC_LCTL, KC_LGUI, KC_LALT, KC_SPC,  KC_RALT, MO(1),  KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT,
        // 第5行 (10个键 - 底部功能区)
        
        KC_VOLD, KC_VOLU, KC_MUTE, KC_MPRV, KC_MNXT, KC_MPLY
    ),
    [1] = LAYOUT_11x8(
// 第0行 (14个键)
        KC_1,  KC_2,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,   MY_MACRO, KC_F12, RM_NEXT,
        // 第6行 (6个键 - 旋钮编码器区)
        KC_TILDE,   KC_NO,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, UG_TOGG,
        // 第1行 (15个键)
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_PGUP,
        // 第2行 (15个键)
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_ENT, KC_HOME,
        // 第3行 (14个键)
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,   KC_END,
        // 第4行 (14个键)
        KC_LCTL, KC_LGUI, KC_LALT, KC_SPC,  KC_RALT, KC_TRNS,  UG_TOGG, KC_LEFT, KC_DOWN, KC_RGHT,
        // 第5行 (10个键 - 底部功能区)
        
        KC_VOLD, KC_VOLU, KC_MUTE, KC_MPRV, KC_MNXT, KC_MPLY
    )
};

// led_config_t g_led_config = { {
//     // 第 0 行: 16 列
//     {7, 1, 2, 3, 4, 5, 6, 0},
//     {13, 9, 10, 11, 12, 8, 0, 15 },
//     // 第 1 行: 16 列
//     {16, 17, 18, 19, 20, 21, 22, 23},
//     {24, 25, 26, 27, 28, 29, 30, 31 },
//     // 第 2 行: 16 列
//     {32, 33, 34, 35, 36, 37, 38, 39}, 
//     {40, 41, 42, 43, 44, 45, 46, 47 },
//     // 第 3 行: 16 列
//     {48, 49, 50, 51, 52, 53, 54, 55}, 
//     {56, 57, 58, 59, 60, 61, 62, 63 },
//     // 第 4 行: 16 列
//     {64, 65, 66, 67, 68, 69, 70, 71}, 
//     {72, 73, 74, 75, 76, 77, 78, 79 }
// }, {
//     // 第二部分：物理坐标（按 LED 索引 0-87 的顺序）
//     // 使用公式 x = 15 × col, y = 6.4 × row
//     // Row 0 (y=0)
//     { 0, 0 }, { 15, 0 }, { 30, 0 }, { 45, 0 }, { 60, 0 }, { 75, 0 }, { 90, 0 }, { 105, 0 }, { 120, 0 }, { 135, 0 }, { 150, 0 }, { 165, 0 }, { 180, 0 }, { 195, 0 }, 
//     // Row 1 (y=6)
//     { 0, 6 }, { 15, 6 }, { 30, 6 }, { 45, 6 }, { 60, 6 }, { 75, 6 }, { 90, 6 }, { 105, 6 }, { 120, 6 }, { 135, 6 }, { 150, 6 }, { 165, 6 }, { 180, 6 }, { 195, 6 }, { 210, 6 }, 
//     // Row 2 (y=13)
//     { 0, 13 }, { 15, 13 }, { 30, 13 }, { 45, 13 }, { 60, 13 }, { 75, 13 }, { 90, 13 }, { 105, 13 }, { 120, 13 }, { 135, 13 }, { 150, 13 }, { 165, 13 }, { 180, 13 }, { 195, 13 }, { 210, 13 }, 
//     // Row 3 (y=19)
//     { 0, 19 }, { 15, 19 }, { 30, 19 }, { 45, 19 }, { 60, 19 }, { 75, 19 }, { 90, 19 }, { 105, 19 }, { 120, 19 }, { 135, 19 }, { 150, 19 }, { 165, 19 }, { 180, 19 }, { 195, 19 }, 
//     // Row 4 (y=26)
//     { 0, 26 }, { 15, 26 }, { 30, 26 }, { 45, 26 }, { 60, 26 }, { 75, 26 }, { 90, 26 }, { 105, 26 }, { 120, 26 }, { 135, 26 }, { 150, 26 }, { 165, 26 }, { 180, 26 }, { 195, 26 },
//     // Row 6 (y=38) - 只有前 8 列有 LED
//     { 0, 38 }, { 15, 38 }, { 30, 38 }, { 45, 38 }, { 60, 38 }, { 75, 38 }, { 90, 38 }, { 105, 38 }, { 120, 38 }, { 135, 38 }, { 150, 38 }, { 165, 38 }, { 180, 38 }, { 195, 38 }
//     // 注意：索引 96-103 对应前 8 列，坐标需要对应到实际按键位置
// }, {
//     // 第三部分：LED 标志位（88 个 1）
//     4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
//     4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
//     4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
//     4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
//     4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
// } };

void keyboard_post_init_user(void) {
    // 强制将 RGB 矩阵设置为开启状态
    // rgb_matrix_enable_noeeprom();
    rgb_matrix_disable_noeeprom();

    rgb_matrix_enable();

    // 如果你有喜欢的默认模式，也可以一并设置
    // rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
}
bool process_record_user(uint16_t keycode, keyrecord_t *record)
{      
    if (record->event.pressed) {
        uprintf("Key pressed: row=%u, col=%u\n", record->event.key.row, record->event.key.col);
    }
    // static uint8_t led_idx = 0;
    // if (record->event.pressed) {
    //     rgb_matrix_set_color(led_idx, 255, 0, 0);
    //     uprintf("index: %d", led_idx);
    //     led_idx = (led_idx + 1) % 88;
    // }
    switch (keycode) 
    {
        case MY_MACRO:
        if (record->event.pressed) 
        {
            // uprintf("Key MACRO\n");
            // 按下时输出 lwf!11111111
            SEND_STRING("lwf!11111111");
            SEND_STRING(SS_TAP(X_ENTER)); 
        }
        break;                                                                                          
    }
    return true;
}

// static uint8_t index = 0;
bool rgb_matrix_indicators_user(void) {
    if (host_keyboard_led_state().caps_lock) {
        rgb_matrix_set_color(CAPSLOCK_INDICATOR_INDEX, RGB_GREEN);
    }
    // rgb_matrix_set_color(index, RGB_RED);
    // index++;

    return true;
}

//make hw75/f103:via3
