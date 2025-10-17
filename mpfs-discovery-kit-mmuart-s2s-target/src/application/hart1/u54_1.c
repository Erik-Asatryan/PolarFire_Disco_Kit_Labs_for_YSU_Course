#include <stdint.h>
#include <stdio.h>
#include "mpfs_hal/mss_hal.h"
#include "drivers/mss/mss_mmuart/mss_uart.h"
#include "drivers/mss/mss_gpio/mss_gpio.h"
#include "inc/utils.h"

uint8_t rx_buffer[1] = {0};

void u54_1(void){
    (void)mss_config_clk_rst(MSS_PERIPH_MMUART0, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);
    (void)mss_config_clk_rst(MSS_PERIPH_GPIO2 , (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);

    MSS_GPIO_init(GPIO2_LO);
    MSS_GPIO_config(GPIO2_LO, MSS_GPIO_17, MSS_GPIO_OUTPUT_MODE);

    MSS_UART_init(&g_mss_uart0_lo,
        MSS_UART_115200_BAUD,
        (MSS_UART_DATA_8_BITS | MSS_UART_NO_PARITY | MSS_UART_ONE_STOP_BIT));

    while(1u){
         (uint8_t)MSS_UART_get_rx(&g_mss_uart0_lo,
                 (uint8_t*)rx_buffer,
                 (uint32_t)sizeof(rx_buffer));

         if(rx_buffer[0] == '1'){
             MSS_GPIO_set_output(GPIO2_LO, MSS_GPIO_17, 1u);
         } else if(rx_buffer[0] == '0'){
             MSS_GPIO_set_output(GPIO2_LO, MSS_GPIO_17, 0u);
         }
         rx_buffer[0] = 0;
    }
}
