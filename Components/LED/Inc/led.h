/**
 * @file    led.h
 * @brief   LED control module
 */

#ifndef __LED_H
#define __LED_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "stm32f4xx_hal.h"

/* LED Definitions */
#define LED_PORT            GPIOD
#define LED_GREEN           GPIO_PIN_12
#define LED_ORANGE          GPIO_PIN_13
#define LED_RED             GPIO_PIN_14
#define LED_BLUE            GPIO_PIN_15

/**
 * @brief  Toggle LED with specified pin
 * @param  pin: LED pin (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void LED_Toggle(uint16_t pin);

/**
 * @brief  Turn on LED with specified pin
 * @param  pin: LED pin (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void LED_On(uint16_t pin);

/**
 * @brief  Turn off LED with specified pin
 * @param  pin: LED pin (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void LED_Off(uint16_t pin);

#ifdef __cplusplus
}
#endif

#endif /* __LED_H */
