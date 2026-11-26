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
	const double Vp = n;
	const double Va = n;

	init_debug_uart0();
	init_adc();
	channel_adc(1);
	DDRB |= _BV(PB7);
	PORTB &= ~_BV(PB7);

	for (;;)
	{
		result = read_adc();
		voltage = result * 3.3 / 1024.0;
		if (voltage < 1.0)
			PORTB |= _BV(PB7);
		else if (voltage > 2.0)
			PORTB &= ~_BV(PB7);
		_delay_ms(200);
	}
}
