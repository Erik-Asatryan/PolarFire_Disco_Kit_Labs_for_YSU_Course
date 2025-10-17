#ifndef UTILS_H_
#define UTILS_H_

#define DELAY_COUNTER_1S    129700000U
#define DELAY_COUNTER_1MS   (DELAY_COUNTER_1S / 1000U)


void delay_ms(uint64_t ms);
void delay(uint8_t seconds);

#endif /* UTILS_H_ */
