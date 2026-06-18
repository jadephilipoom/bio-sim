#include <stdint.h>

#include "bio.h" // this must always be first

#define MAX_CORES 4
#define LOCK_EVENT_BIT 5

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

void lock(void) {
    // We are not allowed to set the "waiting" flag if a *lower-priority*
    // (higher id) core is waiting. This prevents a race condition where a
    // higher-priority core adds itself to the waiting list just as a
    // lower-priority core, thinking it is the highest-priority waiter, takes
    // the lock.
    uint32_t wait_flag = 1 << core_id();
    uint32_t higher_wait_mask = wait_flag - 1;
    uint32_t lower_wait_mask = ((1 << MAX_CORES) - 1) - higher_wait_mask;
    while (!(event_status() & wait_flag)) {
        while (event_status() & lower_wait_mask) {
            // wait
        }
        // Attempt to set this core's "waiting" flag. The write might get
        // dropped if another core tries in the same cycle, so we need the
        // outer loop condition to keep trying until the wait flag is set.
        set_event_bits(wait_flag);
    }

    // Wait until there are no *higher-priority* (lower id) cores waiting and
    // the locked bit is false. 
    uint32_t lock_flag = 1 << LOCK_EVENT_BIT; 
    while (event_status() & (lock_flag | higher_wait_mask)) {
        // wait
    }
    set_event_bits(lock_flag);
    clear_event_bits(wait_flag);
}

void unlock(void) {
    clear_event_bits(1 << LOCK_EVENT_BIT);
}

void main(void) {
    // No input pins, 6 output pins at byte offsets so the hex is readable 
    uint32_t output_mask = 0x3f3f3f3f;
    uint32_t input_mask = 0;

    set_gpio_mask(output_mask | input_mask);
    set_output_pins(output_mask);
    set_input_pins(input_mask);

    // This core's GPIO offset is set by its id.
    uint32_t gpio_mask = 0x3f;
    uint32_t gpio_offset = 8 * core_id();

    // set event mask to 0, so that we don't halt when the event register is read.
    // this allows us to poll the event register without blocking on it.
    set_event_mask(0);

    // FIFO0
    uint32_t fifo0_slot0_mask = FIFO_EVENT_MASK(0, 0);

    while (1) {
        while ((event_status() & fifo0_slot0_mask) != 0) {
            // Lock and then read from FIFO.
            lock();
            uint32_t incoming = pop_fifo0();
            unlock();

            // Write the count to all output pins at once.
            uint32_t count = popcount(incoming);
            set_gpio_pins((count & gpio_mask) << gpio_offset);

            // After a short wait, clear all this core's gpio pins.
            wait_quantum();
            clear_gpio_pins_n(!(gpio_mask << gpio_offset));
        }
    }
}
