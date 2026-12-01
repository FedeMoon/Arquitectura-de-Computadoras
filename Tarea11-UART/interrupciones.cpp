#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

void UART_init()
{
    uint16_t ubrr = 103;

    UCSR0A = 0;
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    DDRB |= (1 << PB0);
    PORTB &= ~(1 << PB0);

    sei();
}

void UART_transmit(uint8_t data)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }

    UDR0 = data;
}

ISR(USART_RX_vect)
{
    uint8_t dato = UDR0;

    UART_transmit(dato);

    PORTB ^= (1 << PB0);
}

int main()
{
    UART_init();

    while (1)
    {
    }
}
