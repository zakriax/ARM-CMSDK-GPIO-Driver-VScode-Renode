/* ============================================================================
 * CMSDK GPIO Driver Test Suite
 * ARM Cortex-M4F | ARM GCC | Renode
 *
 * Author: Syed Zakria Ibrahim
 * ============================================================================
 */

#include <stddef.h>
#include "cmsdk_gpio.h"

#define CMSDK_GPIO0 ((CMSDK_GPIO_TypeDef *)CMSDK_GPIO_BASE_ADDR)
#define GPIO_TEST_PIN_COUNT 16U
#define GPIO_TEST_PIN_MASK 0xFFFFU

#define TEST_STATUS_RUNNING 0U
#define TEST_STATUS_FAILED 1U
#define TEST_STATUS_PASSED 2U

/* Debugger-visible test results. */
volatile uint32_t gpio_test_result = 0U;
volatile uint32_t gpio_test_status = TEST_STATUS_RUNNING;

volatile uint32_t gpio_tests_total = 0U;
volatile uint32_t gpio_tests_passed = 0U;
volatile uint32_t gpio_tests_failed = 0U;

volatile uint32_t gpio_last_expected = 0U;
volatile uint32_t gpio_last_actual = 0U;
volatile uint32_t gpio_failure_code = 0U;

/* ============================================================================
 * Test helper functions
 * ============================================================================
 */

static void GPIO_TestRecord(uint32_t passed, uint32_t failure_code)
{
    gpio_tests_total++;

    if (passed != 0U)
    {
        gpio_tests_passed++;
    }
    else
    {
        gpio_tests_failed++;

        if (gpio_failure_code == 0U)
        {
            gpio_failure_code = failure_code;
        }
    }
}

static void GPIO_TestValue(uint32_t actual, uint32_t expected, uint32_t failure_code)
{
    gpio_last_actual = actual;
    gpio_last_expected = expected;
    GPIO_TestRecord(actual == expected, failure_code);
}

static void GPIO_TestBoolean(uint32_t condition, uint32_t failure_code)
{
    gpio_last_actual = (condition != 0U) ? 1U : 0U;
    gpio_last_expected = 1U;
    GPIO_TestRecord(condition != 0U, failure_code);
}

/* ============================================================================
 * Test 1: GPIO initialization
 * ============================================================================
 */

static void GPIO_TestInitialization(void)
{
    /* Prepare non-zero peripheral configuration. */
    CMSDK_GPIO_WritePort(CMSDK_GPIO0, GPIO_TEST_PIN_MASK);
    CMSDK_GPIO0->ALTFUNCSET = GPIO_TEST_PIN_MASK;

    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        (void)CMSDK_GPIO_SetDirection(CMSDK_GPIO0, pin, CMSDK_GPIO_OUTPUT);
    }

    /* Verify the peripheral is configured before initialization. */
    GPIO_TestValue(CMSDK_GPIO0->DATAOUT, GPIO_TEST_PIN_MASK, 101U);
    GPIO_TestValue(CMSDK_GPIO0->OUTENABLESET, GPIO_TEST_PIN_MASK, 102U);
    GPIO_TestValue(CMSDK_GPIO0->ALTFUNCSET, GPIO_TEST_PIN_MASK, 103U);

    /* Initialize the peripheral. */
    CMSDK_GPIO_Init(CMSDK_GPIO0);

    /* Verify the initialization state. */
    GPIO_TestValue(CMSDK_GPIO0->DATAOUT, 0U, 104U);
    GPIO_TestValue(CMSDK_GPIO0->OUTENABLESET, 0U, 105U);
    GPIO_TestValue(CMSDK_GPIO0->ALTFUNCSET, 0U, 106U);
}

/* ============================================================================
 * Test 2: GPIO output direction
 * ============================================================================
 */

static void GPIO_TestOutputDirection(void)
{
    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        uint32_t pin_mask = (1UL << pin);
        uint32_t result = CMSDK_GPIO_SetDirection(CMSDK_GPIO0, pin, CMSDK_GPIO_OUTPUT);

        GPIO_TestBoolean(result, 200U + pin);

        uint32_t actual = CMSDK_GPIO0->OUTENABLESET & pin_mask;
        GPIO_TestValue(actual, pin_mask, 220U + pin);
    }
}

/* ============================================================================
 * Test 3: Individual pin HIGH operation
 * ============================================================================
 */

static void GPIO_TestSetPin(void)
{
    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        uint32_t pin_mask = (1UL << pin);

        CMSDK_GPIO_WritePort(CMSDK_GPIO0, 0U);

        uint32_t result = CMSDK_GPIO_SetPin(CMSDK_GPIO0, pin);
        GPIO_TestBoolean(result, 300U + pin);

        uint32_t actual = CMSDK_GPIO_ReadPort(CMSDK_GPIO0);
        GPIO_TestValue(actual, pin_mask, 320U + pin);
    }
}

/* ============================================================================
 * Test 4: Individual pin LOW operation
 * ============================================================================
 */

static void GPIO_TestClearPin(void)
{
    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        uint32_t pin_mask = (1UL << pin);

        CMSDK_GPIO_WritePort(CMSDK_GPIO0, GPIO_TEST_PIN_MASK);

        uint32_t result = CMSDK_GPIO_ClearPin(CMSDK_GPIO0, pin);
        GPIO_TestBoolean(result, 400U + pin);

        uint32_t actual = CMSDK_GPIO_ReadPort(CMSDK_GPIO0);
        uint32_t expected = GPIO_TEST_PIN_MASK & ~pin_mask;

        GPIO_TestValue(actual, expected, 420U + pin);
    }
}

/* ============================================================================
 * Test 5: Individual pin toggle operation
 * ============================================================================
 */

static void GPIO_TestTogglePin(void)
{
    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        uint32_t pin_mask = (1UL << pin);

        CMSDK_GPIO_WritePort(CMSDK_GPIO0, 0U);

        uint32_t result = CMSDK_GPIO_TogglePin(CMSDK_GPIO0, pin);
        GPIO_TestBoolean(result, 500U + pin);

        uint32_t actual = CMSDK_GPIO_ReadPort(CMSDK_GPIO0);
        GPIO_TestValue(actual, pin_mask, 520U + pin);

        result = CMSDK_GPIO_TogglePin(CMSDK_GPIO0, pin);
        GPIO_TestBoolean(result, 540U + pin);

        actual = CMSDK_GPIO_ReadPort(CMSDK_GPIO0);
        GPIO_TestValue(actual, 0U, 560U + pin);
    }
}

/* ============================================================================
 * Test 6: GPIO port write/read operations
 * ============================================================================
 */

static void GPIO_TestPortOperations(void)
{
    static const uint32_t test_patterns[] = {
        0x0000U, 0xFFFFU, 0xAAAAU, 0x5555U, 0x0005U,
        0x8001U, 0x0F0FU, 0xF0F0U, 0x3333U, 0xCCCCU};

    const uint32_t pattern_count = sizeof(test_patterns) / sizeof(test_patterns[0]);

    for (uint32_t i = 0U; i < pattern_count; i++)
    {
        CMSDK_GPIO_WritePort(CMSDK_GPIO0, (uint16_t)test_patterns[i]);

        uint32_t actual = CMSDK_GPIO_ReadPort(CMSDK_GPIO0);
        GPIO_TestValue(actual, test_patterns[i], 600U + i);
    }
}

/* ============================================================================
 * Test 7: GPIO input direction
 * ============================================================================
 */

static void GPIO_TestInputDirection(void)
{
    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        uint32_t pin_mask = (1UL << pin);
        uint32_t result = CMSDK_GPIO_SetDirection(CMSDK_GPIO0, pin, CMSDK_GPIO_INPUT);

        GPIO_TestBoolean(result, 700U + pin);

        uint32_t actual = CMSDK_GPIO0->OUTENABLESET & pin_mask;
        GPIO_TestValue(actual, 0U, 720U + pin);
    }
}

/* ============================================================================
 * Test 8: GPIO input read operations
 * ============================================================================
 */

static void GPIO_TestInputRead(void)
{
    for (uint8_t pin = 0U; pin < GPIO_TEST_PIN_COUNT; pin++)
    {
        CMSDK_GPIO_State state = CMSDK_GPIO_ReadPin(CMSDK_GPIO0, pin);
        GPIO_TestValue((uint32_t)state, CMSDK_GPIO_LOW, 740U + pin);
    }

    uint32_t actual = CMSDK_GPIO_ReadPort(CMSDK_GPIO0);
    GPIO_TestValue(actual, 0U, 780U);
}

/* ============================================================================
 * Test 9: Invalid pin and direction handling
 * ============================================================================
 */

static void GPIO_TestInvalidPins(void)
{
    uint32_t result;
    CMSDK_GPIO_State state;

    result = CMSDK_GPIO_SetDirection(CMSDK_GPIO0, 16U, CMSDK_GPIO_OUTPUT);
    GPIO_TestBoolean(!result, 801U);

    result = CMSDK_GPIO_SetDirection(CMSDK_GPIO0, 255U, CMSDK_GPIO_OUTPUT);
    GPIO_TestBoolean(!result, 802U);

    result = CMSDK_GPIO_SetPin(CMSDK_GPIO0, 16U);
    GPIO_TestBoolean(!result, 803U);

    result = CMSDK_GPIO_ClearPin(CMSDK_GPIO0, 16U);
    GPIO_TestBoolean(!result, 804U);

    result = CMSDK_GPIO_TogglePin(CMSDK_GPIO0, 16U);
    GPIO_TestBoolean(!result, 805U);

    state = CMSDK_GPIO_ReadPin(CMSDK_GPIO0, 16U);
    GPIO_TestValue((uint32_t)state, CMSDK_GPIO_LOW, 806U);

    result = CMSDK_GPIO_SetDirection(CMSDK_GPIO0, 0U, (CMSDK_GPIO_Direction)2);
    GPIO_TestBoolean(!result, 807U);
}

/* ============================================================================
 * Test 10: Null pointer handling
 * ============================================================================
 */

static void GPIO_TestNullPointers(void)
{
    uint32_t result;
    CMSDK_GPIO_State state;

    result = CMSDK_GPIO_SetDirection(NULL, 0U, CMSDK_GPIO_OUTPUT);
    GPIO_TestBoolean(!result, 901U);

    result = CMSDK_GPIO_SetPin(NULL, 0U);
    GPIO_TestBoolean(!result, 902U);

    result = CMSDK_GPIO_ClearPin(NULL, 0U);
    GPIO_TestBoolean(!result, 903U);

    result = CMSDK_GPIO_TogglePin(NULL, 0U);
    GPIO_TestBoolean(!result, 904U);

    uint32_t actual = CMSDK_GPIO_ReadPort(NULL);
    GPIO_TestValue(actual, 0U, 905U);

    state = CMSDK_GPIO_ReadPin(NULL, 0U);
    GPIO_TestValue((uint32_t)state, CMSDK_GPIO_LOW, 906U);
}

/* ============================================================================
 * Main application
 * ============================================================================
 */

int main(void)
{
    gpio_test_status = TEST_STATUS_RUNNING;

    gpio_test_result = 0U;
    gpio_tests_total = 0U;
    gpio_tests_passed = 0U;
    gpio_tests_failed = 0U;

    gpio_failure_code = 0U;
    gpio_last_expected = 0U;
    gpio_last_actual = 0U;

    GPIO_TestInitialization();
    GPIO_TestOutputDirection();
    GPIO_TestSetPin();
    GPIO_TestClearPin();
    GPIO_TestTogglePin();
    GPIO_TestPortOperations();
    GPIO_TestInputDirection();
    GPIO_TestInputRead();
    GPIO_TestInvalidPins();
    GPIO_TestNullPointers();

    gpio_test_result = gpio_tests_passed;

    gpio_test_status = (gpio_tests_failed == 0U) ? TEST_STATUS_PASSED : TEST_STATUS_FAILED;

    /* Remain here for debugger inspection. */
    while (1)
    {
    };
}
