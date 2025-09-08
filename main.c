/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abergman <abergman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:05:08 by abergman          #+#    #+#             */
/*   Updated: 2025/09/08 12:06:28 by abergman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <avr/io.h>
#include <util/delay.h>
#include "uart.c"

int main(void)
{

    uart_init();           // Инициализируем UART
    stdout = &uart_output; // Перенаправляем printf в UART

    DDRB |= (1 << PORTB0) | (1 << PB1) | (1 << PB2); // PB0 (D8) как выход для светодиода
    DDRD &= ~(1 << PD2);                             // PD2 (D2) как вход для кнопки
    PORTD |= (1 << PD2);                             // Включаем подтягивающий резистор на PD2

    while (1)
    {
        print_binary("PINB", PINB);
        print_binary("PINC", PINC);
        // print_binary("PIND", PIND);
        
        uint8_t pin_value = (PIND >> PD2) & 1;
        printf("PD2 status: %d\n", pin_value);
        if (!((PIND >> PD2) & 1)) // Проверяем, нажата ли кнопка (PD2 = 0)
        {
            // PORTB &= ~(1 << PB0); // Выключаем светодиод
            PORTB ^= (1 << PB0); // Инверсия бита
            _delay_ms(500);      // Задержка для подавления дребезга
        }
        else
        {
            PORTB ^= (1 << PB2); // Включаем светодиод
            _delay_ms(1000);
        }
        PORTB |= (1 << PB1); // Включаем светодиод
    }
    return 0;
}
