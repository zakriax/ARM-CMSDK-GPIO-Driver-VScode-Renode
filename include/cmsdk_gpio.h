#ifndef CMSDK_GPIO_H
#define CMSDK_GPIO_H

#include <stdint.h>
#include <stdbool.h>

/* CMSDK GPIO configuration */
#define CMSDK_GPIO_BASE_ADDR    (0x40010000UL)
#define CMSDK_GPIO_PIN_COUNT    (16U)
#define CMSDK_GPIO_PIN_MASK     (0xFFFFU)

/* GPIO register offsets */
#define CMSDK_GPIO_DATA_OFFSET          (0x000U)
#define CMSDK_GPIO_DATAOUT_OFFSET       (0x004U)
#define CMSDK_GPIO_OUTENABLESET_OFFSET  (0x010U)
#define CMSDK_GPIO_OUTENABLECLR_OFFSET  (0x014U)
#define CMSDK_GPIO_ALTFUNCSET_OFFSET    (0x018U)
#define CMSDK_GPIO_ALTFUNCCLR_OFFSET    (0x01CU)
#define CMSDK_GPIO_INTENSET_OFFSET      (0x020U)
#define CMSDK_GPIO_INTENCLR_OFFSET      (0x024U)
#define CMSDK_GPIO_INTTYPESET_OFFSET    (0x028U)
#define CMSDK_GPIO_INTTYPECLR_OFFSET    (0x02CU)
#define CMSDK_GPIO_INTPOLSET_OFFSET     (0x030U)
#define CMSDK_GPIO_INTPOLCLR_OFFSET     (0x034U)
#define CMSDK_GPIO_INTSTATUS_OFFSET     (0x038U)
#define CMSDK_GPIO_INTCLEAR_OFFSET      (0x038U)

/* CMSDK GPIO register structure */
typedef struct
{
    volatile uint32_t DATA;             /* 0x000 */
    volatile uint32_t DATAOUT;          /* 0x004 */

    uint32_t RESERVED0[2];              /* 0x008 - 0x00C */

    volatile uint32_t OUTENABLESET;     /* 0x010 */
    volatile uint32_t OUTENABLECLR;     /* 0x014 */
    volatile uint32_t ALTFUNCSET;       /* 0x018 */
    volatile uint32_t ALTFUNCCLR;       /* 0x01C */

    volatile uint32_t INTENSET;         /* 0x020 */
    volatile uint32_t INTENCLR;         /* 0x024 */
    volatile uint32_t INTTYPESET;       /* 0x028 */
    volatile uint32_t INTTYPECLR;       /* 0x02C */
    volatile uint32_t INTPOLSET;        /* 0x030 */
    volatile uint32_t INTPOLCLR;        /* 0x034 */

    volatile uint32_t INTSTATUS;        /* 0x038 */
} CMSDK_GPIO_TypeDef;

/* GPIO direction */
typedef enum
{
    CMSDK_GPIO_INPUT = 0,
    CMSDK_GPIO_OUTPUT
} CMSDK_GPIO_Direction;

/* GPIO pin state */
typedef enum
{
    CMSDK_GPIO_LOW = 0,
    CMSDK_GPIO_HIGH
} CMSDK_GPIO_State;

/* GPIO driver API */
void CMSDK_GPIO_Init(CMSDK_GPIO_TypeDef *gpio);

bool CMSDK_GPIO_SetDirection(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin,
    CMSDK_GPIO_Direction direction
);

bool CMSDK_GPIO_SetPin(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin
);

bool CMSDK_GPIO_ClearPin(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin
);

bool CMSDK_GPIO_TogglePin(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin
);

CMSDK_GPIO_State CMSDK_GPIO_ReadPin(
    CMSDK_GPIO_TypeDef *gpio,
    uint8_t pin
);

void CMSDK_GPIO_WritePort(
    CMSDK_GPIO_TypeDef *gpio,
    uint16_t value
);

uint16_t CMSDK_GPIO_ReadPort(
    CMSDK_GPIO_TypeDef *gpio
);

#endif /* CMSDK_GPIO_H */
