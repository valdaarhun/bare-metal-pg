#define F_CPU 16000000U
#define BAUD 9600
#define UBRR_VAL ((F_CPU / 16 / BAUD) - 1) // Tabel 19-1 ATmega328P

#include <avr/sfr_defs.h>
#include <avr/io.h>
#include <util/delay.h>

/* 
 * async USART by default (UMSELn <- 0)
 * Parity bit disabled (UPMn <- 0)
 * 1 stop bit (USBSn <- 0)
 * *-bit character (UCSZ0 <- 3'b011)
 */
static void init_uart() {
    UBRR0L = (unsigned char)UBRR_VAL;
    UBRR0H = (unsigned char)((UBRR_VAL >> 8) & 0xf);
    UCSR0B = _BV(TXEN0) | _BV(RXEN0); // Enable transmitter and receiver
}

int main() {
    char c;// = 'a';

    init_uart();

    while(1) {
        while (!(UCSR0A & _BV(RXC0)));
        c = UDR0;
        if (c != '\n' && c != ' ') c &= ~(1 << 5);

        while (!(UCSR0A & _BV(UDRE0)));
        UDR0 = c;
    }
}
