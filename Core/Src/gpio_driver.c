#include "gpio_driver.h"
#include "stm32f0xx.h"

#define LED_PIN     5U
#define BUTTON_PIN  13U

void led_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;            //  ceasul portului A
    GPIOA->MODER &= ~(3U << (LED_PIN * 2U));      // sterg  pinul 5
    GPIOA->MODER |=  (1U << (LED_PIN * 2U));      //pun 01, adica iesire
}

void led_set(bool on)
{
    if (on) {
        GPIOA->BSRR = (1U << LED_PIN);            //jumatatea de jos: pinul pe 1
    } else {
        GPIOA->BSRR = (1U << (LED_PIN + 16U));    // jumatatea de sus: pinul pe 0
    }
}

void led_toggle(void)
{
    GPIOA->ODR ^= (1U << LED_PIN);
}

void button_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;            // ceasul portului C
    GPIOC->MODER &= ~(3U << (BUTTON_PIN * 2U));   // 00, adica intrare
}

bool button_is_pressed(void)
{

    return (GPIOC->IDR & (1U << BUTTON_PIN)) == 0U;
    // IDR starea pinilor, 1 daca e in tensiune
    //pastreaza astfel bitul 13 din masca si ii pune pe ceilalti pe 0.
    //verifica daca ce a ramas e 0 -- daca bitul 13 e pus pe 0 (adica apasat, pull up)
}
