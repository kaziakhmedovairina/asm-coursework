#include <stdio.h>

static int value;

static void broken(void)
{
    value = 1;

    /* Ошибка: память указана как входная, хотя ассемблер её изменяет. */
    __asm__ volatile("movl $42, %0" : : "m"(value));
}

static void fixed(void)
{
    value = 1;

    /* Исправление: память объявлена выходным операндом. */
    __asm__ volatile("movl $42, %0" : "=m"(value));
}

int main(void)
{
    broken();
    printf("Broken: value = %d\n", value);

    fixed();
    printf("Fixed:  value = %d\n", value);

    return 0;
}
