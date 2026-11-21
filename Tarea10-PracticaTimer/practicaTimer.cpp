#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
volatile uint16_t contador_ms = 0;
volatile uint16_t velocidad_ms = 500;
ISR(TIMER1_COMPA_vect)
{
    contador_ms++;
    if (contador_ms >= velocidad_ms)
    {
        PORTB ^= (1 << PB5);
        contador_ms = 0;
    }
}
int main(void)
{
    DDRB |= (1 << DDB5);
    DDRD &= ~((1 << DDD2) | (1 << DDD3));
    PORTD |= (1 << PD2) | (1 << PD3);
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    OCR1A = 249;
    TCCR1B |= (1 << WGM12);
    TCCR1B |= (1 << CS11) | (1 << CS10);
    TIMSK1 |= (1 << OCIE1A);
    sei();
    uint8_t estado_dip;
    while (1)
    {
        estado_dip = PIND & ((1 << PD2) | (1 << PD3));
        if (estado_dip == ((1 << PD2) | (1 << PD3)))
        {
            velocidad_ms = 1000;
        }
        else if (estado_dip == (1 << PD3))
        {
            velocidad_ms = 500;
        }
        else
        {
            velocidad_ms = 150;
        }
    }
}
