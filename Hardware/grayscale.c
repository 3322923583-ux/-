#include "grayscale.h"

void Grayscale_Init(void)
{
    DL_GPIO_clearPins(GPIO_GRAYSCALE_PORT, GPIO_GRAYSCALE_CLK_PIN);
}

uint8_t Grayscale_Read(void)
{
    uint8_t sensor_data=0;

    delay_cycles(120000);

    for(int i=0;i<8;i++)
    {
        DL_GPIO_clearPins(GPIO_GRAYSCALE_PORT, GPIO_GRAYSCALE_CLK_PIN);

        delay_cycles(10);

        if(DL_GPIO_readPins(GPIO_GRAYSCALE_PORT,GPIO_GRAYSCALE_DAT_PIN))
        {
            sensor_data |=(1<<i);
        }

        DL_GPIO_setPins(GPIO_GRAYSCALE_PORT, GPIO_GRAYSCALE_CLK_PIN);

        delay_us(5);
    }
    return sensor_data;
}
