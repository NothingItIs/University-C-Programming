#include <avr/io.h>
#include <avr/interrupt.h>

const uint8_t segments[10] = {
    0xFC,
    0x60,
    0xDA,
    0xF2,
    0x66,
    0xB6,
    0xBE,
    0xE0,
    0xFE,
    0xF6
};

int i = 0;

ISR(TIMER1_COMPA_vect) {
    i++;
    if (i > 9) {
        i = 0;
    }
    PORTA = segments[i];
}

int main(void){
    DDRA = 0xFE;
    PORTA = segments[i];


    TCCR1A = 0;
    OCR1A = F_CPU / 256UL - 1;
    TCCR1B = _BV(WGM12) | _BV(CS12);
    TIMSK1 = _BV(OCIE1A);
    sei();

    while(1) { }
}
