/*  Author: Steve Gunn
 * Licence: This work is licensed under the Creative Commons Attribution License.
 *           View this license at http://creativecommons.org/about/licenses/
 *   Notes: F_CPU must be defined to match the clock frequency
 */
#include <avr/io.h>
#include <avr/interrupt.h>

uint8_t value = 0;

void init_adc(void)
{
    ADMUX = 0x00;
    ADCSRB = _BV(ADTS1) | _BV(ADTS0);
    ADCSRA = _BV(ADEN) | _BV(ADATE) | _BV(ADIE)
           | _BV(ADPS2) | _BV(ADPS1);
}

void channel_adc(uint8_t n)
{
    ADMUX = (ADMUX & 0xE0) | (n & 0x07);
}

ISR(ADC_vect)
{
    TIFR0 = _BV(OCF0A);
    PINB = _BV(PB7);
    uint16_t result = ADC;
    if (result <= 310)
        PORTB |= _BV(PB6);
    else if (result >= 621)
        PORTB &= ~_BV(PB6);
}

ISR(INT1_vect) {
    if (value < 255) {
        value++;
        PORTC = value;
        OCR0A = value;
        TCNT0 = 0;
    }
}

ISR(INT0_vect) {
    if (value > 0) {
        value--;
        PORTC = value;
        OCR0A = value;
        TCNT0 = 0;
    }
}

int main(void){
    init_adc();
    channel_adc(1);
    DDRB |= _BV(PB7) | _BV(PB6);
    PORTB &= ~(_BV(PB7) | _BV(PB6));
    DDRC = 0xFF;
    PORTC = value;
    DDRD &= ~(_BV(PD2) | _BV(PD3));
    PORTD |= _BV(PD2) | _BV(PD3);
    EICRA = _BV(ISC11) | _BV(ISC01);
    EIFR = _BV(INTF1) | _BV(INTF0);
    EIMSK = _BV(INT1) | _BV(INT0);

    // Timer0 compare match triggers the ADC
    TCCR0A = _BV(WGM01);
    OCR0A = value;
    TIFR0 = _BV(OCF0A);
    sei();
    TCCR0B = _BV(CS02) | _BV(CS00);

    while(1) { }
}
