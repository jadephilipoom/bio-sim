#include <stdint.h>

#include "bio.h" // this must always be first

#define GPIO_OUT 0

void main(void) {
    uint32_t output_mask = 1 << GPIO_OUT;
    uint32_t input_mask = 0;

    set_gpio_mask(output_mask | input_mask);
    set_output_pins(output_mask);
    set_input_pins(input_mask);

    // set event mask to 0, so that we don't halt when the event register is read.
    // this allows us to poll the event register without blocking on it.
    set_event_mask(0);

    // FIFO1
    uint32_t fifo1_slot0_mask = FIFO_EVENT_MASK(1, 0);

    while (1) {
        while ((event_status() & fifo1_slot0_mask) != 0) {
            uint32_t incoming = pop_fifo1();
            uint32_t lsb = incoming & 1;
            if (lsb) {
                set_gpio_pins(output_mask);
            } else {
                clear_gpio_pins_n(!output_mask);
            }
            // Pause for a bit before doing anything else.
            wait_quantum();
        }
    }
}
