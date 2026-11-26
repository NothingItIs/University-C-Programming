/*  Author: Steve Gunn
 * Licence: This work is licensed under the Creative Commons Attribution License. 
 *           View this license at http://creativecommons.org/about/licenses/
 *   Notes: F_CPU must be defined to match the clock frequency
 */
#include <avr/io.h>
#include <util/delay.h>
#include "debug.h"

void init_adc(void)
{
    ADMUX = 0x00;
    ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1);
}

uint16_t read_adc(void)
{
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC));
    return ADC;
}

void channel_adc(uint8_t n)
{
    ADMUX = (ADMUX & 0xE0) | (n & 0x07);
}

int main(void)
{
    uint16_t result;
    double voltage;
    const double Vl = n;
    const double Vh = n;

    uint32_t timeInterval = 0;
    uint8_t calcing = 0;
    uint8_t calced = 0;

    init_debug_uart0();
    init_adc();
    channel_adc(2);
    DDRB |= _BV(PB7);
    PORTB &= ~_BV(PB7);

    for (;;)
    {
        result = read_adc();
        voltage = result * 3.3 / 1024.0;

        if (voltage < Vl)
            calcing = 1;

        else if (voltage > Vh && calcing == 1)
        {
            if (calced == 1)
                printf("%.1f BPM\n", 60000.0 / timeInterval);

            timeInterval = 0;
            calced = 1;
            calcing = 0;
            PORTB |= _BV(PB7);
        }

        if (timeInterval >= 100)
            PORTB &= ~_BV(PB7);

        _delay_ms(20);
        timeInterval += 20;
    }
}