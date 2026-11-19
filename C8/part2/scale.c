/*  Author: Klaus-Peter Zauner
 * Licence: This work is licensed under the Creative Commons Attribution License.
 *          View this license at http://creativecommons.org/about/licenses/
 *   Notes: F_CPU must be defined to match the clock frequency
 */
#include <avr/io.h>
#include <util/delay.h>
#include "et_scale.h"

/* Output is at PD5 */

// #define FREQ 4000

#define FREQ 262



unsigned long toneClock;   /* set at timer initialisation and used
                              to calculate TOP when setting frequency */ 

void init_tone(void);
void tone(uint16_t frequency);

int main(void) {

    init_tone();
    int16_t i;
    for (;;) {
        /* Low to high*/
        for (i = 0; i <= ET_SCALE_TOP; i++) {
            tone(et_scale[i]);
            _delay_ms(450);
        }
        /* High to low*/
        for (i = ET_SCALE_TOP; i >= 0; i--) {
            tone(et_scale[i]);
            _delay_ms(450);
        }
    }

}



/* init_tone ---
   Setup timer as a tone frequency oscillator.
*/
void init_tone(void)
{

    DDRD |= _BV(PD5);
    toneClock = F_CPU / (4UL * 8UL);
    TCCR1A = _BV(COM1A0) | _BV(WGM10);
    TCCR1B = _BV(WGM13) | _BV(CS11);

}

/* tone ---
   Set oscillator output to desired frequency
*/
void tone(uint16_t frequency)
{

    OCR1A = toneClock / frequency;

}


