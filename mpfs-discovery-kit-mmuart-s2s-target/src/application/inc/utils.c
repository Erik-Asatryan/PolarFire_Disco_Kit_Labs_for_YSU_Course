#include <stdint.h>
#include "utils.h"

void delay_ms(uint64_t ms){
    for (uint64_t i = 0; i < (ms * DELAY_COUNTER_1MS); ++i) {
        __asm__("sll x0, x0, x0");
    }
}

void delay(uint8_t seconds){
    delay_ms(seconds * 1000);
}

