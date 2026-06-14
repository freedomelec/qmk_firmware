#include "matrix.h"
#include "wait.h"
#include "gpio.h"
#include "print.h"             // 添加打印头文件
#include "quantum.h"
#include "rgb_matrix.h"  

// 引脚定义
#define SR_DATA_PIN   A6
#define SR_CLOCK_PIN  A5
#define SR_LATCH_PIN  B4
#define HC165_CE_PIN  B3

// 矩阵大小（请根据你的 config.h 实际定义修改）
#ifndef MATRIX_ROWS
#define MATRIX_ROWS 11
#endif
#ifndef MATRIX_COLS
#define MATRIX_COLS 8
#endif

// 去抖延迟（毫秒）
#define DEBOUNCE_MS 5

// 用于去抖的矩阵副本
static matrix_row_t debounce_matrix[MATRIX_ROWS];

void test_pin_config(void) {
    // 测试可能的 PL 引脚（B4, B5, A4, A3 等）
    const pin_t possible_pl_pins[] = {B4, B5, A4, A3, B3, B6, A7};
    // 测试可能的 CE 引脚（B5, A4, B3 等）
    const pin_t possible_ce_pins[] = {B5, A4, B3, A3, B6};
    
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 5; j++) {
            // 临时配置
            gpio_set_pin_output(possible_pl_pins[i]);
            gpio_set_pin_output(possible_ce_pins[j]);
            gpio_write_pin_low(possible_ce_pins[j]);
            
            // 产生一个锁存脉冲
            gpio_write_pin_low(possible_pl_pins[i]);
            wait_us(5);
            gpio_write_pin_high(possible_pl_pins[i]);
            
            // 读取数据
            gpio_set_pin_input(SR_DATA_PIN); // 假设 DATA 是 A6
            int data = gpio_read_pin(SR_DATA_PIN);
            
            uprintf("PL=%ld, CE=%ld, DATA=%d\n", possible_pl_pins[i], possible_ce_pins[j], data);
        }
    }
}

void matrix_init_custom(void) {
    gpio_set_pin_input(SR_DATA_PIN);
    gpio_set_pin_output(SR_CLOCK_PIN);
    gpio_set_pin_output(SR_LATCH_PIN);
    gpio_set_pin_output(HC165_CE_PIN);  
    
    gpio_write_pin_high(SR_CLOCK_PIN);
    gpio_write_pin_high(SR_LATCH_PIN);
    gpio_write_pin_low(HC165_CE_PIN); 
    // test_pin_config();
    
    // 初始化去抖矩阵
    for (uint8_t i = 0; i < MATRIX_ROWS; i++) {
        debounce_matrix[i] = 0;
    }
    uprintf("Keyboard initialized!\n");
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    static bool runFlag = false;
    if(!runFlag)
    {
        // test_pin_config();
        rgb_matrix_disable_noeeprom();  // 立即强制关闭 RGB 矩阵
            // 2. 然后，强行把所有 LED 设置为黑色（亮度0）
    // for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    //     rgb_matrix_set_color(i, 0, 0, 0);
    // }

//             for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
//     rgb_matrix_set_color(i, 255, 0, 0);  // 亮红色
//     // wait_ms(100);                        // 等100毫秒
//     // rgb_matrix_set_color(i, 0, 0, 0);    // 熄灭
// }
        runFlag = true;
    }
    bool matrix_has_changed = false;
    matrix_row_t raw_matrix[MATRIX_ROWS] = {0};


    
    // 1. 锁存按键状态
    gpio_write_pin_low(SR_LATCH_PIN);
    wait_us(20);  // 延长等待时间，确保稳定
    gpio_write_pin_high(SR_LATCH_PIN);
    wait_us(5);
    
    // 2. 读取所有列的数据
    // 注意：这里假设级联芯片依次输出数据
    // 第一片74HC165输出第0-7列，第二片输出第8-15列，以此类推
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_row_t row_data = 0;
        
        for (uint8_t col = 0; col < 8; col++) {
            gpio_write_pin_high(SR_CLOCK_PIN);
            wait_us(10);
            
            // 74HC165: 按下=0，松开=1
            if (!gpio_read_pin(SR_DATA_PIN)) {
                row_data |= ((matrix_row_t)1 << col);
                // uprintf("buton state: %d (should be 0)\n", col);
                //uprintf("chip[%d] %d push\n", row, col);
            }
            
            gpio_write_pin_low(SR_CLOCK_PIN);
            wait_us(10);
        }
        if (row == 10)
        {
            row_data &= 0x03;
        }
        
        raw_matrix[row] = row_data;
        // uprintf("chip[%d] %d push\n", row, col);
        // uprintf("Row %d: 0x%04X\n", row, raw_matrix[row]);
            
    // 读取并打印 CE 引脚状态
    // int ce_state = gpio_read_pin(HC165_CE_PIN);
    // uprintf("CE Pin state: %d (should be 0)\n", ce_state);
    }
    
    // 3. 简单的去抖处理
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_row_t changed = debounce_matrix[row] ^ raw_matrix[row];
        if (changed) {
            wait_ms(DEBOUNCE_MS);
            // 再次读取确认
            matrix_row_t new_raw = raw_matrix[row];
            if ((debounce_matrix[row] ^ new_raw) == changed) {
                if (current_matrix[row] != new_raw) {
                    current_matrix[row] = new_raw;
                    matrix_has_changed = true;
                }
                debounce_matrix[row] = new_raw;
                // uprintf("chip[%d] %d (should be 0)\n", row, new_raw);
            }
        }
    }
    
    
    return matrix_has_changed;
}

