#include "delay.h"

void delay_ms(int ms)
{
    while(ms--)
    {
        delay_cycles(80000);
    }
}

void delay_us(int us)
{
    while(us--)
    {
        delay_cycles(80);
    }
}