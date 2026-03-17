/**
 * @file    led.c
 * @brief   LED Control Module
 */

#include "led.h"

/**
 * @brief Toggle LED
 * @param pin: LED pin (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void LED_Toggle(uint16_t pin)
{
    HAL_GPIO_TogglePin(LED_PORT, pin);
}

/**
 * @brief Turn on LED
 * @param pin: LED pin (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void LED_On(uint16_t pin)
{
    HAL_GPIO_WritePin(LED_PORT, pin, GPIO_PIN_SET);
}

/**
 * @brief Turn off LED
 * @param pin: LED pin (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void LED_Off(uint16_t pin)
{
    HAL_GPIO_WritePin(LED_PORT, pin, GPIO_PIN_RESET);
}
