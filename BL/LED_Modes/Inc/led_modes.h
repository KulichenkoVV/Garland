/**
 * @file    led_modes.h
 * @brief   LED modes and effects control
 */

#ifndef __LED_MODES_H
#define __LED_MODES_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "stm32f4xx_hal.h"

/* LED Modes */
typedef enum {
    LED_MODE_CIRCULAR = 0,  /* Circular blinking mode */
    LED_MODE_PAIRS,         /* Pairs blinking mode */
    LED_MODE_OFF,
    LED_MODE_MAX
} LED_Mode_t;

/**
 * @brief  Initialize LED modes subsystem
 * @retval None
 */
void LED_Modes_Init(void);

/**
 * @brief  Set LED mode
 * @param  mode: LED mode (LED_MODE_CIRCULAR, LED_MODE_OFF, etc.)
 * @retval None
 */
void LED_Modes_Set(LED_Mode_t mode);

/**
 * @brief  Update LED modes (call periodically from main loop)
 * @retval None
 */
void LED_Modes_Update(void);

#ifdef __cplusplus
}
#endif

#endif /* __LED_MODES_H */
