///test for the github
#ifndef INC_STM32F1_I2C_DRIVER_H_
#define INC_STM32F1_I2C_DRIVER_H_

#include "stm32f1xx.h"

/*************** I2C CONFIG STRUCT *****************/
typedef struct
{
	uint32_t I2C_SCLSpeed;
	uint8_t  I2C_DeviceAddress;
	uint8_t  I2C_ACKControl;
	uint8_t  I2C_FMDutyCycle;
} I2C_Config_t;

/*************** I2C HANDLE STRUCT *****************/
typedef struct
{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t  I2C_Config;
	uint8_t *pTxBuffer;
	uint8_t *pRxBuffer;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxRxState;
	uint8_t DevAddr;
	uint32_t RxSize;
	uint8_t Sr;
} I2C_Handle_t;

/*************** I2C CR1 BITS *****************/
#define I2C_CR1_PE        0
#define I2C_CR1_START     8
#define I2C_CR1_STOP      9
#define I2C_CR1_ACK       10
#define I2C_CR1_SWRST     15

/*************** I2C CR2 BITS *****************/
#define I2C_CR2_ITERREN    8
#define I2C_CR2_ITEVTEN    9
#define I2C_CR2_ITBUFEN    10
#define I2C_CR2_DMAEN      11
#define I2C_CR2_LAST       12




/*************** I2C SR1 BITS *****************/
#define I2C_SR1_SB        0
#define I2C_SR1_ADDR      1
#define I2C_SR1_BTF       2
#define I2C_SR1_RXNE      6
#define I2C_SR1_TXE       7

/*************** I2C SR2 BITS *****************/
#define I2C_SR2_MSL       0
#define I2C_SR2_BUSY      1
#define I2C_SR2_TRA       2

/*************** I2C SPEED *****************/
#define I2C_SPEED_STD     100000
#define I2C_SPEED_FAST    400000

/*************** ACK CONTROL *****************/
#define I2C_ACK_EN        1
#define I2C_ACK_DI        0

/*************** REPEATED SR CONTROL *****************/
#define I2C_DISABLE_SR        1
#define I2C_ENABLE_SR         0


/*************** FAST MODE DUTY *****************/
#define I2C_DUTY_DIV2     0
#define I2C_DUTY_DIV16_9  1

/*************** FLAG MACROS *****************/
#define I2C_FLAG_SB       (1 << I2C_SR1_SB)
#define I2C_FLAG_ADDR     (1 << I2C_SR1_ADDR)
#define I2C_FLAG_BTF      (1 << I2C_SR1_BTF)
#define I2C_FLAG_TXE      (1 << I2C_SR1_TXE)
#define I2C_FLAG_RXNE     (1 << I2C_SR1_RXNE)

/*************** I2C application event macros *****************/

#define I2C_EV_TX_CMPLT   0
#define I2C_EV_RX_CMPLT   1
#define I2C_EV_STOP       2
/*************** APIs *****************/
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);
void I2C_Init(I2C_Handle_t *pI2CHandle);

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);

void I2C_MasterSendData(I2C_RegDef_t *pI2Cx,
                        uint8_t *pTxBuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr);

void I2C_MasterRecvData(I2C_RegDef_t *pI2Cx,
                        uint8_t *pRxBuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr);

uint8_t  I2C_MasterRecvDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);
uint8_t  I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);
__weak void I2C_ApplicationEventCallBack(I2C_RegDef_t *pI2Cx, uint8_t AppEv)
{
    // User can override this function
}


#endif
