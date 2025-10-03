#include <stdint.h>
#include "mpfs_hal/mss_hal.h"
#include "drivers/mss/mss_gpio/mss_gpio.h"
#include "inc/utils.h"

void u54_1(void){
    (void)mss_config_clk_rst(MSS_PERIPH_GPIO2, (uint8_t) MPFS_HAL_FIRST_HART, PERIPHERAL_ON);

    MSS_GPIO_init(GPIO2_LO);
    MSS_GPIO_config(GPIO2_LO, MSS_GPIO_17, MSS_GPIO_OUTPUT_MODE);

    while(1U){
        MSS_GPIO_set_output(GPIO2_LO, MSS_GPIO_17, 1u);
        delay(1);
        MSS_GPIO_set_output(GPIO2_LO, MSS_GPIO_17, 0u);
        delay(1);
    }
}
