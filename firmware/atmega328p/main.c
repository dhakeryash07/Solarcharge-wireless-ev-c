/*
 * SolarCharge ATmega328P embedded-C reference firmware.
 * Build with avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL.
 * ADC0=solar divider, ADC1=battery divider, ADC2=receiver rectifier sense.
 * PD2=vehicle detect, PD3=emergency stop (active low), PB0=coil-driver enable.
 * LCD is a 16x2 HD44780 in 4-bit mode: RS=PC3, E=PC4, D4..D7=PD4..PD7.
 * The coil-driver output is a low-voltage logic interlock only.
 */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define SOLAR_MIN 12.0f
#define BATTERY_MIN 10.8f
#define BATTERY_MAX 14.4f
#define RECEIVER_MIN 3.0f
#define RECEIVER_MAX 24.0f
#define SOLAR_DIVIDER_RATIO 5.0f
#define BATTERY_DIVIDER_RATIO 5.0f
#define RECEIVER_DIVIDER_RATIO 5.0f
#define ADC_REFERENCE_V 5.0f

static uint16_t adc_read(uint8_t channel)
{
    ADMUX = (uint8_t)((1U << REFS0) | (channel & 0x0FU));
    ADCSRA |= (1U << ADSC);
    while ((ADCSRA & (1U << ADSC)) != 0U) { }
    return ADC;
}

static float read_voltage(uint8_t channel, float divider_ratio)
{
    const uint16_t raw = adc_read(channel);
    return ((float)raw * ADC_REFERENCE_V / 1023.0f) * divider_ratio;
}

static void lcd_nibble(uint8_t nibble, bool data)
{
    PORTD = (uint8_t)((PORTD & 0x0FU) | ((nibble & 0x0FU) << 4));
    if (data) PORTC |= (1U << PC3); else PORTC &= (uint8_t)~(1U << PC3);
    PORTC |= (1U << PC4); _delay_us(1);
    PORTC &= (uint8_t)~(1U << PC4); _delay_us(50);
}

static void lcd_send(uint8_t value, bool data)
{
    lcd_nibble((uint8_t)(value >> 4), data);
    lcd_nibble((uint8_t)(value & 0x0FU), data);
}

static void lcd_command(uint8_t command) { lcd_send(command, false); }
static void lcd_data(uint8_t value) { lcd_send(value, true); }

static void lcd_init(void)
{
    DDRC |= (1U << PC3) | (1U << PC4);
    DDRD |= 0xF0U;
    _delay_ms(40);
    lcd_nibble(0x03U, false); _delay_ms(5);
    lcd_nibble(0x03U, false); _delay_us(150);
    lcd_nibble(0x03U, false); lcd_nibble(0x02U, false);
    lcd_command(0x28U); lcd_command(0x0CU); lcd_command(0x06U);
    lcd_command(0x01U); _delay_ms(2);
}

static void lcd_text(const char *text)
{
    while (*text != '\0') lcd_data((uint8_t)*text++);
}

int main(void)
{
    char line[17];
    float solar, battery, receiver;
    bool vehicle, emergency, safe;
    DDRB |= (1U << PB0);
    DDRD &= (uint8_t)~((1U << PD2) | (1U << PD3));
    PORTD |= (1U << PD2) | (1U << PD3);
    ADCSRA = (uint8_t)((1U << ADEN) | (1U << ADPS2) | (1U << ADPS1) | (1U << ADPS0));
    PORTB &= (uint8_t)~(1U << PB0);
    lcd_init();

    for (;;) {
        solar = read_voltage(0U, SOLAR_DIVIDER_RATIO);
        battery = read_voltage(1U, BATTERY_DIVIDER_RATIO);
        receiver = read_voltage(2U, RECEIVER_DIVIDER_RATIO);
        vehicle = (PIND & (1U << PD2)) == 0U;
        emergency = (PIND & (1U << PD3)) == 0U;
        safe = !emergency && solar >= SOLAR_MIN &&
               battery >= BATTERY_MIN && battery <= BATTERY_MAX &&
               receiver >= RECEIVER_MIN && receiver <= RECEIVER_MAX && vehicle;
        if (safe) PORTB |= (1U << PB0);
        else PORTB &= (uint8_t)~(1U << PB0);

        lcd_command(0x80U);
        (void)snprintf(line, sizeof(line), "S:%4.1f B:%4.1f", (double)solar, (double)battery);
        lcd_text(line);
        lcd_command(0xC0U);
        if (emergency) lcd_text("EMERGENCY STOP  ");
        else if (battery > BATTERY_MAX) lcd_text("BATTERY OV VOLT ");
        else if (solar < SOLAR_MIN) lcd_text("LOW SOLAR INPUT ");
        else if (!vehicle) lcd_text("WAITING VEHICLE ");
        else if (receiver < RECEIVER_MIN) lcd_text("NO COUPLING     ");
        else if (safe) lcd_text("CHARGING ENABLED");
        else lcd_text("CHECK SYSTEM    ");
        _delay_ms(500);
    }
}
