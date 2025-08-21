/*stm32 include*/
#include "stm32f446xx.h"
#include "stm32f4xx_hal.h"
#include "cmsis_os.h"
// #include "motor_ctrl.hpp"
#include "timers.h"
#include "uros_init.h"


uint16_t CNT = 0;

TimerHandle_t xTimer;
void motorTimerCallback(TimerHandle_t xTimer);

void StartDefaultTask(void *argument)
{
    uros_init();
    
    for(;;)
    {
        uros_agent_status_check();
        osDelay(1000/FREQUENCY);
    }
}