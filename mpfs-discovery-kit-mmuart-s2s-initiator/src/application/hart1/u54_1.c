#include <stdint.h>
#include "mpfs_hal/mss_hal.h"
#include "drivers/mss/mss_gpio/mss_gpio.h"
#include "drivers/mss/mss_mmuart/mss_uart.h"
#include "inc/utils.h"

void u54_1(void){
    (void)mss_config_clk_rst(MSS_PERIPH_MMUART0, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);
    (void)mss_config_clk_rst(MSS_PERIPH_GPIO2, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);

    MSS_GPIO_init(GPIO2_LO);
    MSS_GPIO_config(GPIO2_LO, MSS_GPIO_25, MSS_GPIO_INPUT_MODE);

    MSS_UART_init(&g_mss_uart0_lo,
           MSS_UART_115200_BAUD,
           (MSS_UART_DATA_8_BITS | MSS_UART_NO_PARITY | MSS_UART_ONE_STOP_BIT));

    MSS_UART_polled_tx_string(&g_mss_uart0_lo, "0");
    while(1U){
        if((MSS_GPIO_get_inputs(GPIO2_LO) & (1 << 25))){
            MSS_UART_polled_tx_string(&g_mss_uart0_lo, "1");
        } else {
            MSS_UART_polled_tx_string(&g_mss_uart0_lo, "0");
        }
        delay(1);
    }
}
