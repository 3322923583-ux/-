// #include <stdio.h>
// #include "ti_msp_dl_config.h"


// int fputc(int ch, FILE *f)
// {
//     DL_UART_Main_transmitDataBlocking(UART_DEBUG_INST, (uint8_t)ch);
//     return ch;
// }

// int fputs(const char *_ptr, FILE *_fp)
// {
//     int i = 0;
//     while (_ptr[i] != '\0') {
//         fputc(_ptr[i], _fp);
//         i++;
//     }
//     return i;
// }