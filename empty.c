/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ti_msp_dl_config.h"
#include <stdio.h>
#include "jy61p.h"
#include "delay.h"
#include "grayscale.h"

/* ========== 重定向 printf 到 UART_DEBUG ========== */
int fputc(int ch, FILE *f)
{
    DL_UART_Main_transmitDataBlocking(UART_DEBUG_INST, (uint8_t)ch);
    return ch;
}

int fputs(const char *_ptr, FILE *_fp)
{
    int i = 0;
    while (_ptr[i] != '\0') {
        fputc(_ptr[i], _fp);
        i++;
    }
    return i;
}


/* ========== 全局变量 ========== */
uint8_t Gray_data;




/* ========== 主函数 ========== */
int main(void)
{

    SYSCFG_DL_init();
    JY61P_Init();
    Serial_JY61P_Zero_Yaw();
    Grayscale_Init();
    /* 关闭 printf 缓冲，数据立即发送 */
    setvbuf(stdout, NULL, _IONBF, 0);

    /*
     * VOFA+ 配置说明：
     *   协议：JustPrint
     *   波特率：115200（与 UART_DEBUG 一致）
     *   分隔符：逗号 ,
     *   通道数：3
     *   通道名：Roll, Pitch, Yaw
     */

    while (1) {

        /*
         * 格式: Roll,Pitch,Yaw
         * 例如: 45.23,-12.56,178.90
         * VOFA+ 会按逗号分隔，对应到 3 个通道
         */
        printf("%.2f,%.2f,%.2f\r\n", Roll, Pitch, Yaw);
        Gray_data=Grayscale_Read();
        printf("%d\r\n",Gray_data);

        for(int i = 0; i < 8; i++) {
            if(Gray_data & (1 << i)) {
                printf("%d\r\n",1); // 白
            } else {
                printf("%d\r\n",0); // 黑
            }
        }


        delay_ms(10);
    }
}
