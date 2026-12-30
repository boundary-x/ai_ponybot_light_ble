#include "pxt.h"

/**
 * NeoPixel (WS2812B) driver for micro:bit V2 that keeps interrupts on.
 *
 * MakeCode's built-in driver makes the signal with the CPU and turns every interrupt off while it
 * does so. Bluetooth needs its interrupts served on time, so the two cannot run together (error 070).
 *
 * Here the PWM3 peripheral makes the signal. It reads the pulse widths from memory by itself (DMA),
 * so a Bluetooth interrupt in the middle of a frame cannot change the colors, and Bluetooth never waits.
 * CODAL uses PWM0 for pins and servos, PWM1 for the speaker and PWM2 for its own NeoPixel driver.
 * PWM3 is free, so motors, servos and sound are not touched.
 */
namespace ponylight {

#if MICROBIT_CODAL

// The PWM clock runs at 16 MHz, so 20 ticks make one 1.25 us bit.
// Bit 15 makes each period start high and go low after the given number of ticks.
static const uint16_t PULSE_PERIOD = 20;
static const uint16_t PULSE_ZERO = 0x8000 | 5;  // high for 0.31 us
static const uint16_t PULSE_ONE = 0x8000 | 12;  // high for 0.75 us
static const uint16_t PULSE_LOW = 0x8000;       // stays low

static const int LOW_PULSES = 4;     // low periods after the last bit
static const int MAX_BYTES = 4095;   // the peripheral reads up to 32767 pulses at once
static const int RESET_US = 300;     // the LEDs need the line to stay low between two frames

static uint16_t *pulses = NULL;
static int pulseCapacity = 0;

static bool reservePulses(int count) {
    if (count <= pulseCapacity)
        return true;
    if (pulses)
        free(pulses);
    pulseCapacity = 0;
    pulses = (uint16_t *)malloc(count * sizeof(uint16_t));
    if (!pulses)
        return false;
    pulseCapacity = count;
    return true;
}

static int encodePulses(const uint8_t *data, int numBytes, uint16_t *out) {
    int n = 0;
    for (int i = 0; i < numBytes; ++i)
        for (int mask = 0x80; mask; mask >>= 1)
            out[n++] = (data[i] & mask) ? PULSE_ONE : PULSE_ZERO;
    for (int i = 0; i < LOW_PULSES; ++i)
        out[n++] = PULSE_LOW;
    return n;
}

static void playPulses(int pinName, const uint16_t *data, int count) {
    NRF_PWM_Type *pwm = NRF_PWM3;

    pwm->ENABLE = 0;
    pwm->INTENCLR = 0xFFFFFFFF;
    pwm->PSEL.OUT[0] = pinName; // the port is part of the number: P0 is 0-31, P1 is 32-47
    pwm->PSEL.OUT[1] = 0xFFFFFFFF;
    pwm->PSEL.OUT[2] = 0xFFFFFFFF;
    pwm->PSEL.OUT[3] = 0xFFFFFFFF;
    pwm->MODE = PWM_MODE_UPDOWN_Up;
    pwm->PRESCALER = PWM_PRESCALER_PRESCALER_DIV_1;
    pwm->COUNTERTOP = PULSE_PERIOD;
    pwm->LOOP = 0;
    pwm->DECODER = (PWM_DECODER_LOAD_Common << PWM_DECODER_LOAD_Pos) |
                   (PWM_DECODER_MODE_RefreshCount << PWM_DECODER_MODE_Pos);
    pwm->SEQ[0].PTR = (uint32_t)data;
    pwm->SEQ[0].CNT = count;
    pwm->SEQ[0].REFRESH = 0;
    pwm->SEQ[0].ENDDELAY = 0;
    pwm->SHORTS = PWM_SHORTS_SEQEND0_STOP_Msk;
    pwm->EVENTS_SEQEND[0] = 0;
    pwm->EVENTS_STOPPED = 0;
    pwm->ENABLE = 1;
    __DSB(); // the pulses must be in memory before the peripheral reads them
    pwm->TASKS_SEQSTART[0] = 1;

    // Interrupts stay on while we wait. A frame for 4 LEDs takes about 0.12 ms.
    CODAL_TIMESTAMP limit = system_timer_current_time_us() + count * 5 / 4 + 1000;
    while (!pwm->EVENTS_STOPPED && system_timer_current_time_us() < limit)
        ;

    pwm->TASKS_STOP = 1;
    pwm->SHORTS = 0;
    pwm->ENABLE = 0;
    pwm->PSEL.OUT[0] = 0xFFFFFFFF; // the pin goes back to its normal output, which is low
}

#endif

/**
 * Sends the colors to the LEDs. The bytes go out in the order they are stored.
 */
//%
void sendBuffer(Buffer buf, int pin) {
#if MICROBIT_CODAL
    if (!buf || buf->length <= 0)
        return;

    MicroBitPin *p = getPin(pin);
    if (!p)
        return;

    int numBytes = min_(buf->length, MAX_BYTES);
    if (!reservePulses(numBytes * 8 + LOW_PULSES))
        return;

    p->setDigitalValue(0);
    target_wait_us(RESET_US);
    playPulses(p->name, pulses, encodePulses(buf->data, numBytes, pulses));
#else
    target_panic(PANIC_VARIANT_NOT_SUPPORTED);
#endif
}

} // namespace ponylight
