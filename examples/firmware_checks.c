// Portable examples of firmware decisions. Run with a C11 host compiler.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// STM32 TIM2 in upcounting mode. Inputs are timer clock Hz, PSC and ARR.
static uint32_t update_hz(uint32_t hz, uint16_t psc, uint32_t arr) {
    return (uint32_t)(hz / (((uint64_t)psc + 1) * ((uint64_t)arr + 1)));
}

struct Filter { int stable, candidate; unsigned count; };

// Pass validated level categories. A negative input breaks the streak.
static bool level_changed(struct Filter *f, int sample) {
    if (sample < 0 || sample == f->stable) {
        f->count = 0;
        return false;
    }
    if (sample != f->candidate) {
        f->candidate = sample;
        f->count = 0;
    }
    if (++f->count < 3) return false;
    f->stable = sample;
    f->count = 0;
    return true;
}

struct Scan { bool seen; uint32_t last_ms; };

// One record per enrolled ID. Assume elapsed time below one counter wrap.
static bool accept(struct Scan *id, uint32_t now) {
    if (id->seen && (uint32_t)(now - id->last_ms) < 30000u) return false;
    id->seen = true;
    id->last_ms = now;
    return true;
}

int main(void) {
    assert(update_hz(16000000, 15, 999) == 1000);
    assert(update_hz(100000000, 99, 999) == 1000);
    struct Filter f = {0};
    int samples[] = {1,1,-1,1,0,1,1,2,2,2,2};
    for (unsigned i = 0; i < sizeof samples / sizeof *samples; ++i)
        assert(level_changed(&f, samples[i]) == (i == 9));
    struct Scan a = {0}, b = {0};
    assert(accept(&a, UINT32_MAX - 999));
    assert(accept(&b, 0));
    assert(!accept(&a, 28999));
    assert(accept(&a, 29000));
    puts("PASS: TIM2 rate, level filter, scan cooldown");
}
