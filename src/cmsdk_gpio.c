#include "cmsdk_gpio.h"

/*
 * Initialize CMSDK GPIO peripheral.
 * All pins are configured as GPIO inputs.
 */
void CMSDK_GPIO_Init(CMSDK_GPIO_TypeDef *gpio)
{
    if (gpio == 0)
    {
        return;
    }

    /* Disable output drivers on all GPIO pins. */
    gpio->OUTENABLECLR = CMSDK_GPIO_PIN_MASK;

    /* Disable alternate functions. */
    gpio->ALTFUNCCLR = CMSDK_GPIO_PIN_MASK;

    /* Clear output data. */
    gpio->DATAOUT = 0U;
}

/*
 * Configure GPIO pin direction.
 */
bool CMSDK_GPIO_SetDirection(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin,
    CMSDK_GPIO_Direction direction)
{
    if ((gpio == 0) || (pin >= CMSDK_GPIO_PIN_COUNT))
    {
        return false;
    }

    uint32_t mask = (1UL << pin);

    if (direction == CMSDK_GPIO_OUTPUT)
    {
        gpio->OUTENABLESET = mask;
    }
    else if (direction == CMSDK_GPIO_INPUT)
    {
        gpio->OUTENABLECLR = mask;
    }
    else
    {
        return false;
    }

    return true;
}

/*
 * Set GPIO pin HIGH.
 */
bool CMSDK_GPIO_SetPin(CMSDK_GPIO_TypeDef *gpio, uint8_t pin)
{
    if ((gpio == 0) || (pin >= CMSDK_GPIO_PIN_COUNT))
    {
        return false;
    }

    gpio->DATAOUT |= (1UL << pin);

    return true;
}

/*
 * Set GPIO pin LOW.
 */
bool CMSDK_GPIO_ClearPin(CMSDK_GPIO_TypeDef *gpio, uint8_t pin)
{
    if ((gpio == 0) || (pin >= CMSDK_GPIO_PIN_COUNT))
    {
        return false;
    }

    gpio->DATAOUT &= ~(1UL << pin);

    return true;
}

/*
 * Toggle GPIO pin state.
 */
bool CMSDK_GPIO_TogglePin(CMSDK_GPIO_TypeDef *gpio, uint8_t pin)
{
    if ((gpio == 0) || (pin >= CMSDK_GPIO_PIN_COUNT))
    {
        return false;
    }

    gpio->DATAOUT ^= (1UL << pin);

    return true;
}

/*
 * Read GPIO pin state.
 */
CMSDK_GPIO_State CMSDK_GPIO_ReadPin(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin)
{
    if ((gpio == 0) || (pin >= CMSDK_GPIO_PIN_COUNT))
    {
        return CMSDK_GPIO_LOW;
    }

    return ((gpio->DATA & (1UL << pin)) != 0U)
        ? CMSDK_GPIO_HIGH
        : CMSDK_GPIO_LOW;
}

/*
 * Write complete GPIO output port.
 */
void CMSDK_GPIO_WritePort(
    CMSDK_GPIO_TypeDef *gpio,
    uint16_t value)
{
    if (gpio == 0)
    {
        return;
    }

    gpio->DATAOUT = ((uint32_t)value & CMSDK_GPIO_PIN_MASK);
}

/*
 * Read complete GPIO input port.
 */
uint16_t CMSDK_GPIO_ReadPort(CMSDK_GPIO_TypeDef *gpio)
{
    if (gpio == 0)
    {
        return 0U;
    }

    return (uint16_t)(gpio->DATA & CMSDK_GPIO_PIN_MASK);
}
