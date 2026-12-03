#include <avr/io.h>
#include <avr/interrupt.h>

uint8_t value = 0;

ISR(INT1_vect) {
    if (value < 255) {
        value++;
        PORTC = value;
    }
}

ISR(INT0_vect) {
    if (value > 0) {
        value--;
        PORTC = value;
    }
}

int main(void){
    DDRC = 0xFF;
    PORTC = value;
    DDRD &= ~(_BV(PD2) | _BV(PD3));
    PORTD |= _BV(PD2) | _BV(PD3);

    EICRA = _BV(ISC11) | _BV(ISC01);
    EIFR = _BV(INTF1) | _BV(INTF0);
    EIMSK = _BV(INT1) | _BV(INT0);
    sei();

    while(1) { }
}
