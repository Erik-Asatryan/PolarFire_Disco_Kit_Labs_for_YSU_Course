#include <stdint.h>
#include "mpfs_hal/mss_hal.h"
#include "drivers/mss/mss_mmuart/mss_uart.h"
#include "inc/utils.h"


void u54_1(void){
    (void)mss_config_clk_rst(MSS_PERIPH_MMUART4, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);

    MSS_UART_init(&g_mss_uart4_lo,
                MSS_UART_115200_BAUD,
                (MSS_UART_DATA_8_BITS | MSS_UART_NO_PARITY | MSS_UART_ONE_STOP_BIT));

    while(1u){
        MSS_UART_polled_tx_string(&g_mss_uart4_lo, "Hello !\r\n");
        delay(5);
    }
}
