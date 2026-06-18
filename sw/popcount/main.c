#include <stdint.h>

#include "bio.h" // this must always be first

uint32_t popcount(uint32_t x) {
    uint32_t count = 0;
    while (x > 0) {
        if (x & 1) {
            count += 1;
        }
        x >>= 1;
    }
    return count;
}

void main(void) {
    uint32_t output_mask = 0x3f; // enable lowest 6 GPIO pins
    uint32_t input_mask = 0;

    set_gpio_mask(output_mask | input_mask);
    set_output_pins(output_mask);
    set_input_pins(input_mask);

    // set event mask to 0, so that we don't halt when the event register is read.
    // this allows us to poll the event register without blocking on it.
    set_event_mask(0);

    // FIFO1
    uint32_t fifo0_slot0_mask = FIFO_EVENT_MASK(0, 0);

    while (1) {
        while ((event_status() & fifo0_slot0_mask) != 0) {
            uint32_t incoming = pop_fifo0();

            // Write the count to all output pins at once.
            uint32_t count = popcount(incoming);
            set_gpio_pins(count & output_mask);

            // After a short wait, clear everything
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            clear_gpio_pins_n(!output_mask);

            // Pause for a bit before doing anything else to let the monitors
            // do their work.
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
            wait_quantum();
        }
    }
}
