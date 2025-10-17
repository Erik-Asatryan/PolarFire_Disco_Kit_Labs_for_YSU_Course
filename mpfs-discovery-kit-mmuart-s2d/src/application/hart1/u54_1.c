#include <stdint.h>
#include "mpfs_hal/mss_hal.h"
#include "drivers/mss/mss_mmuart/mss_uart.h"
#include "drivers/mss/mss_gpio/mss_gpio.h"

uint8_t rx_buffer[1] = {0};

uint8_t g_welcome_message[] =
        " \r\n\r\n **** Welcome to PF SoC Discovery Kit Lab !! ****\r\n";

uint8_t g_menu_text[] = ""
        "\r\nMenu:"
        "\r\n 1) Turn Led on"
        "\r\n 2) Turn Led off"
        "\r\nChoose option: ";

void u54_1(void){
    (void)mss_config_clk_rst(MSS_PERIPH_MMUART4, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);
    (void)mss_config_clk_rst(MSS_PERIPH_GPIO2       , (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);

    MSS_GPIO_init(GPIO2_LO);
    MSS_GPIO_config(GPIO2_LO, MSS_GPIO_17, MSS_GPIO_OUTPUT_MODE);

    MSS_UART_init(&g_mss_uart4_lo,
                MSS_UART_115200_BAUD,
                (MSS_UART_DATA_8_BITS | MSS_UART_NO_PARITY | MSS_UART_ONE_STOP_BIT));


    MSS_UART_polled_tx_string(&g_mss_uart4_lo, g_welcome_message);

    while(1u){
         (void)MSS_UART_get_rx(&g_mss_uart4_lo,
                 (uint8_t*)rx_buffer,
                 (uint32_t)sizeof(rx_buffer));

         if(rx_buffer[0] == 3U){continue;}

         if(rx_buffer[0] == '1'){
             MSS_GPIO_set_output(GPIO2_LO, MSS_GPIO_17, 1u);
             MSS_UART_polled_tx_string(&g_mss_uart4_lo, "1\r\nLed is on\r\n");
         } else if(rx_buffer[0] == '2'){
             MSS_GPIO_set_output(GPIO2_LO, MSS_GPIO_17, 0u);
             MSS_UART_polled_tx_string(&g_mss_uart4_lo, "2\r\nLed is off\r\n");
         }
         MSS_UART_polled_tx_string(&g_mss_uart4_lo, g_menu_text);

         rx_buffer[0] = 3U;
    }
}
