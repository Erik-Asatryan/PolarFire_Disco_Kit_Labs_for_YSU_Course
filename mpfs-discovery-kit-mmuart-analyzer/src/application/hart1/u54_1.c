#include <stdint.h>
#include <stdio.h>
#include "mpfs_hal/mss_hal.h"
#include "drivers/mss/mss_mmuart/mss_uart.h"
#include "inc/utils.h"

void u54_1(void){
    char message[40] = {0};
    uint32_t count = 0;

    (void)mss_config_clk_rst(MSS_PERIPH_MMUART0, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);

    MSS_UART_init(&g_mss_uart0_lo,
                MSS_UART_9600_BAUD,
                (MSS_UART_DATA_8_BITS | MSS_UART_NO_PARITY | MSS_UART_ONE_STOP_BIT));

    while(1U){
        count++;
        sprintf(message, "Counter: 0x%X \r\n", count);
        MSS_UART_polled_tx_string(&g_mss_uart0_lo, message);
        delay(1);
    }
}
