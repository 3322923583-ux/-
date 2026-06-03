#include "jy61p.h"

/* 接收变量 */
uint8_t RollL, RollH, PitchL, PitchH, YawL, YawH, VL, VH, SUM;
float Pitch, Roll, Yaw;

/* 串口接收状态标识 */
#define WAIT_HEADER1 0
#define WAIT_HEADER2 1
#define RECEIVE_DATA 2

uint8_t RxState = WAIT_HEADER1;
uint8_t receivedData[9];
uint8_t dataIndex = 0;


/**
 * @brief       发送置偏航角置零命令
 * @param       无
 * @retval      无
 */
void Serial_JY61P_Zero_Yaw(void)
{
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xFF);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xAA);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x69);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x88);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xB5);
    delay_ms(100);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xFF);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xAA);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x01);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x04);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x00);
    delay_ms(100);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xFF);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0xAA);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x00);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x00);
    DL_UART_Main_transmitDataBlocking(UART_JY61P_INST, 0x00);
}


/**
 * @brief       JY61P 初始化
 * @param       无
 * @retval      无
 */
void JY61P_Init(void)
{
	DL_UART_Main_clearInterruptStatus(UART_JY61P_INST, 
        DL_UART_MAIN_INTERRUPT_OVERRUN_ERROR | 
        DL_UART_MAIN_INTERRUPT_FRAMING_ERROR | 
        DL_UART_MAIN_INTERRUPT_RX);


    NVIC_ClearPendingIRQ(UART_JY61P_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_JY61P_INST_INT_IRQN);
	DL_UART_Main_enableInterrupt(UART_JY61P_INST, DL_UART_MAIN_INTERRUPT_RX);
}


/**
 * @brief       UART3 中断处理函数（JY61P 数据接收与解析）
 * @param       无
 * @retval      无
 *
 * 协议格式: 0x55 + 0x53 + 8字节数据 + 1字节校验和 = 11字节
 * 校验和 = (0x55 + 0x53 + 8字节数据) 的低8位
 */
void UART3_IRQHandler(void)
{
    /* 1. 先获取中断源 ID（千万不要在这里先读 receiveData！） */
    switch (DL_UART_Main_getPendingInterrupt(UART_JY61P_INST)) 
    {
        case DL_UART_MAIN_IIDX_RX:  // 如果是正常的接收中断
            {
                /* 2. 确认是接收中断后，再读取数据 */
                uint8_t uartdata = DL_UART_Main_receiveData(UART_JY61P_INST);

                /* 3. 跑你的状态机 */
                switch (RxState) {
                case WAIT_HEADER1:
                    if (uartdata == 0x55) {
                        RxState = WAIT_HEADER2;
                    }
                    break;

                case WAIT_HEADER2:
                    if (uartdata == 0x53) {
                        RxState = RECEIVE_DATA;
                        dataIndex = 0;
                    } else {
                        RxState = WAIT_HEADER1;
                    }
                    break;

                case RECEIVE_DATA:
                    receivedData[dataIndex++] = uartdata;
                    if (dataIndex == 9) {
                        RollL  = receivedData[0];
                        RollH  = receivedData[1];
                        PitchL = receivedData[2];
                        PitchH = receivedData[3];
                        YawL   = receivedData[4];
                        YawH   = receivedData[5];
                        VL     = receivedData[6];
                        VH     = receivedData[7];
                        SUM    = receivedData[8];

                        uint8_t calculatedSum = 0x55 + 0x53
                                            + RollH + RollL
                                            + PitchH + PitchL
                                            + YawH + YawL
                                            + VH + VL;
                        if (calculatedSum == SUM) {
                            if ((float)(((uint16_t)RollH << 8) | RollL) / 32768 * 180 > 180) {
                                Roll = (float)(((uint16_t)RollH << 8) | RollL) / 32768 * 180 - 360;
                            } else {
                                Roll = (float)(((uint16_t)RollH << 8) | RollL) / 32768 * 180;
                            }

                            if ((float)(((uint16_t)PitchH << 8) | PitchL) / 32768 * 180 > 180) {
                                Pitch = (float)(((uint16_t)PitchH << 8) | PitchL) / 32768 * 180 - 360;
                            } else {
                                Pitch = (float)(((uint16_t)PitchH << 8) | PitchL) / 32768 * 180;
                            }

                            if ((float)(((uint16_t)YawH << 8) | YawL) / 32768 * 180 > 180) {
                                Yaw = (float)(((uint16_t)YawH << 8) | YawL) / 32768 * 180 - 360;
                            } else {
                                Yaw = (float)(((uint16_t)YawH << 8) | YawL) / 32768 * 180;
                            }
                        }
                        RxState = WAIT_HEADER1;
                    }
                    break;
                }
            }
            break; // 结束 RX 处理

        default: 
            /* 4. 如果发生了溢出错误 (Overrun)、帧错误等任何异常情况，全部走这里清空 */
            DL_UART_Main_clearInterruptStatus(UART_JY61P_INST, 0xFFFFFFFF);
            RxState = WAIT_HEADER1;
            break;
    }
}