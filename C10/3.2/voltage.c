/*  Author: Steve Gunn
 * Licence: This work is licensed under the Creative Commons Attribution License.
 *           View this license at http://creativecommons.org/about/licenses/
 *   Notes: F_CPU must be defined to match the clock frequency
 */
#include <avr/io.h>
#include <avr/interrupt.h>

void init_adc(void)
{
    ADMUX = 0x00;
    ADCSRB = 0x00;
    ADCSRA = _BV(ADEN) | _BV(ADATE) | _BV(ADIE) | _BV(ADPS2) | _BV(ADPS1);
}

void channel_adc(uint8_t n)
{
    ADMUX = (ADMUX & 0xE0) | (n & 0x07);
}

ISR(ADC_vect)
{
    PINB = _BV(PB7);
    uint16_t result = ADC;

    if (result <= 310) // which is the 1V we used before
        PORTB |= _BV(PB6);
    else if (result >= 621) // which is the 2B we used before
        PORTB &= ~_BV(PB6);
}

int main(void)
{
    init_adc();
    channel_adc(1);
    DDRB |= _BV(PB7) | _BV(PB6);
    PORTB &= ~(_BV(PB7) | _BV(PB6));
    sei();
    ADCSRA |= _BV(ADSC);

    while(1) { }
}
