/**
 * @file    led_modes.c
 * @brief   LED Modes and Effects
 */

#include "led_modes.h"
#include "led.h"

/* Private structure for mode state */
typedef struct
{
    LED_Mode_t current_mode;
    uint32_t last_update;
    uint32_t last_mode_switch;  /* Timestamp of last mode switch */
    uint8_t current_led; /* For circular mode, track which LED is on */
} LED_Mode_State_t;

static LED_Mode_State_t mode_state = {
    .current_mode = LED_MODE_CIRCULAR,
    .last_update = 0,
    .last_mode_switch = 0,
    .current_led = 0};

/* LED pins for circular mode */
static uint16_t led_pins[] = {LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE};
#define LED_PINS_COUNT (sizeof(led_pins) / sizeof(led_pins[0]))

/* Mode parameters */
#define LED_CIRCULAR_INTERVAL_MS 500
#define LED_PAIRS_INTERVAL_MS 500
#define LED_MODE_SWITCH_INTERVAL_MS 5000  /* Switch modes every 5 seconds */

/* LED pairs for pairs mode */
typedef struct
{
    uint16_t led1;
    uint16_t led2;
} LED_Pair_t;

static LED_Pair_t led_pairs[] = {
    {LED_GREEN, LED_ORANGE},   /* Pair 0: GREEN + ORANGE */
    {LED_RED, LED_BLUE},        /* Pair 1: RED + BLUE */
    {LED_GREEN, LED_RED},       /* Pair 2: GREEN + RED */
    {LED_ORANGE, LED_BLUE}      /* Pair 3: ORANGE + BLUE */
};
#define LED_PAIRS_COUNT (sizeof(led_pairs) / sizeof(led_pairs[0]))

/**
 * @brief Initialize LED modes
 * @retval None
 */
void LED_Modes_Init(void)
{
    mode_state.current_mode = LED_MODE_CIRCULAR;
    mode_state.last_update = HAL_GetTick();
    mode_state.last_mode_switch = HAL_GetTick();
    mode_state.current_led = 0;
}

/**
 * @brief Set LED mode
 * @param mode: LED mode to set
 * @retval None
 */
void LED_Modes_Set(LED_Mode_t mode)
{
    if (mode >= LED_MODE_MAX)
    {
        return;
    }

    /* Turn off all LEDs when changing mode */
    for (uint8_t i = 0; i < LED_PINS_COUNT; i++)
    {
        LED_Off(led_pins[i]);
    }

    mode_state.current_mode = mode;
    mode_state.last_update = HAL_GetTick();
    mode_state.last_mode_switch = HAL_GetTick();
    mode_state.current_led = 0;
}

/**
 * @brief Circular blinking mode
 * LEDs blink in circular pattern: GREEN -> ORANGE -> RED -> BLUE -> GREEN
 * Each LED is on for 500ms
 * @retval None
 */
static void LED_Mode_Circular(void)
{
    uint32_t current_time = HAL_GetTick();
    uint32_t elapsed = current_time - mode_state.last_update;

    if (elapsed >= LED_CIRCULAR_INTERVAL_MS)
    {
        /* Turn off previous LED */
        LED_Off(led_pins[mode_state.current_led]);

        /* Move to next LED */
        mode_state.current_led = (mode_state.current_led + 1) % LED_PINS_COUNT;

        /* Turn on current LED */
        LED_On(led_pins[mode_state.current_led]);

        mode_state.last_update = current_time;
    }
}

/**
 * @brief Pairs blinking mode
 * LEDs blink in pairs: (GREEN + ORANGE) -> (RED + BLUE) -> (GREEN + RED) -> (ORANGE + BLUE)
 * Each pair is on for 500ms
 * @retval None
 */
static void LED_Mode_Pairs(void)
{
    uint32_t current_time = HAL_GetTick();
    uint32_t elapsed = current_time - mode_state.last_update;

    if (elapsed >= LED_PAIRS_INTERVAL_MS)
    {
        /* Turn off previous pair */
        LED_Off(led_pairs[mode_state.current_led].led1);
        LED_Off(led_pairs[mode_state.current_led].led2);

        /* Move to next pair */
        mode_state.current_led = (mode_state.current_led + 1) % LED_PAIRS_COUNT;

        /* Turn on current pair */
        LED_On(led_pairs[mode_state.current_led].led1);
        LED_On(led_pairs[mode_state.current_led].led2);

        mode_state.last_update = current_time;
    }
}

/**
 * @brief Switch to the next LED mode automatically every 5 seconds
 * @retval None
 */
static void LED_Auto_Mode_Switch(void)
{
    uint32_t current_time = HAL_GetTick();
    uint32_t elapsed = current_time - mode_state.last_mode_switch;

    if (elapsed >= LED_MODE_SWITCH_INTERVAL_MS)
    {
        /* Switch to next mode (skip LED_MODE_OFF, cycle through CIRCULAR and PAIRS) */
        LED_Mode_t next_mode = mode_state.current_mode + 1;
        if (next_mode >= LED_MODE_OFF)
        {
            next_mode = LED_MODE_CIRCULAR;
        }
        
        LED_Modes_Set(next_mode);
    }
}

/**
 * @brief Update LED modes
 * Call this function periodically from main loop
 * @retval None
 */
void LED_Modes_Update(void)
{
    /* Check for automatic mode switching every 5 seconds */
    LED_Auto_Mode_Switch();

    /* Update current mode animation */
    switch (mode_state.current_mode)
    {
    case LED_MODE_CIRCULAR:
        LED_Mode_Circular();
        break;

    case LED_MODE_PAIRS:
        LED_Mode_Pairs();
        break;

    case LED_MODE_OFF:
        /* All LEDs are already off, do nothing */
        break;

    default:
        break;
    }
}
