#include "test_handle.h"

void test_handle(void)
{
    static test_function_e last_test_function = 10;

    if (last_test_function != sdi02.test_function)
    {
        switch (sdi02.test_function)
        {

        case TEST_DIODE:
            gpio_bits_set(GPIOA, GPIO_PINS_3);
            break;

        case TEST_VOLTAGE:
            gpio_bits_reset(GPIOA, GPIO_PINS_3);
            break;

        default:

            break;
        }

        last_test_function = sdi02.test_function;
    }
}