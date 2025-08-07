#define F_CPU 3333333UL
#include <avr/io.h>
#include <util/delay.h>

// 7-segment "8" pattern: all segments on (bits: DP G F E D C B A)
#define SEGMENT_8 0b11111111

// Digit select pins (assuming PB0 = DIGIT1, PB1 = DIGIT2)
#define DIGIT1_bm PIN0_bm
#define DIGIT2_bm PIN1_bm

void display_digit(uint8_t digit_pattern, uint8_t digit_select) {
    PORTA.OUT = digit_pattern;        // Set segment pattern
    PORTB.OUT = digit_select;         // Enable digit
    _delay_ms(5);                     // Short display time
    PORTB.OUT = 0x00;                 // Turn off all digits
}

int main(void) {
    // Configure PORTA (segments) as output
    PORTA.DIR = 0xFF;

    // Configure PORTB (digit control) as output
    PORTB.DIRSET = DIGIT1_bm | DIGIT2_bm;

    while (1) {
        // Blink ON
        for (uint16_t i = 0; i < 200; i++) {
            display_digit(SEGMENT_8, DIGIT1_bm);
            display_digit(SEGMENT_8, DIGIT2_bm);
        }

        // Blink OFF
        for (uint16_t i = 0; i < 200; i++) {
            display_digit(0x00, DIGIT1_bm);
            display_digit(0x00, DIGIT2_bm);
        }
    }
}
