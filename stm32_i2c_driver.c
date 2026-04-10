#include "stm32f1_i2c_driver.h"
#include <stddef.h>
/*************** LOCAL HELPERS *****************/
static void I2C_GenerateStart(I2C_RegDef_t *pI2Cx);
static void I2C_GenerateStop(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_CloseSendReception(I2C_Handle_t *pI2CHandle);
static void I2C_CloseRecvReception(I2C_Handle_t *pI2CHandle);

/*************** CLOCK *****************/


/*************** CLOCK CONTROL *****************/
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1) I2C1_CLK_EN();
		else if(pI2Cx == I2C2) I2C2_CLK_EN();
	}
	else
	{
		if(pI2Cx == I2C1) I2C1_CLK_DI();
		else if(pI2Cx == I2C2) I2C2_CLK_DI();
	}
}

/*************** INIT *****************/
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp = 0;
	uint32_t pclk1 = RCC_GetPCLK1Value();

	I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

	/* Disable I2C */
	pI2CHandle->pI2Cx->I2C_CR1 &= ~(1 << I2C_CR1_PE);

	/* CR2: Peripheral clock frequency */
	temp = pclk1 / 1000000U;
	pI2CHandle->pI2Cx->I2C_CR2 = (temp & 0x3F);

	/* Own address */
	temp = (pI2CHandle->I2C_Config.I2C_DeviceAddress << 1);
	temp |= (1 << 14);
	pI2CHandle->pI2Cx->I2C_OAR1 = temp;

	/* CCR */
	temp = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed == I2C_SPEED_STD)
	{
		temp = pclk1 / (2 * I2C_SPEED_STD);
	}
	else
	{
		temp |= (1 << 15);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_DUTY_DIV2)
			temp |= (pclk1 / (3 * I2C_SPEED_FAST));
		else
		{
			temp |= (1 << 14);
			temp |= (pclk1 / (25 * I2C_SPEED_FAST));
		}
	}
	pI2CHandle->pI2Cx->I2C_CCR = temp;

	/* TRISE */
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed == I2C_SPEED_STD)
		temp = (pclk1 / 1000000U) + 1;
	else
		temp = ((pclk1 * 300) / 1000000000U) + 1;

	pI2CHandle->pI2Cx->I2C_TRISE = temp & 0x3F;

	/* ACK */
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_EN)
		pI2CHandle->pI2Cx->I2C_CR1 |= (1 << I2C_CR1_ACK);

	/* Enable I2C */
	pI2CHandle->pI2Cx->I2C_CR1 |= (1 << I2C_CR1_PE);
}

/*************** FLAG *****************/
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
	if(pI2Cx->I2C_SR1 & FlagName) return FLAG_SET;
	return FLAG_RESET;
}

/*************** MASTER TX *****************/
void I2C_MasterSendData(I2C_RegDef_t *pI2Cx,
                        uint8_t *pTxBuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr)
{



	I2C_GenerateStart(pI2Cx);
	while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_SB));

	I2C_ExecuteAddressPhaseWrite(pI2Cx, SlaveAddr);
	while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_ADDR));

//	I2C_ClearADDRFlag(pI2Cx);

	while(Len > 0)
	{
		while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_TXE));
		pI2Cx->I2C_DR = *pTxBuffer++;
		Len--;
	}

	while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_BTF));
	I2C_GenerateStop(pI2Cx);
}


uint8_t  I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer ;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
      I2C_GenerateStart(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITERREN);


	}

	return busystate;

}

uint8_t  I2C_MasterRecvDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pRxBuffer ;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;
        pI2CHandle->RxSize =  Len;
		//Implement code to Generate START Condition
      I2C_GenerateStart(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITERREN);


	}

	return busystate;

}


void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
  uint32_t temp1, temp2, temp3;

  temp1 = pI2CHandle->pI2Cx->I2C_CR2 & (1<<I2C_CR2_ITEVTEN);
  temp2 = pI2CHandle->pI2Cx->I2C_CR2 & (1<<I2C_CR2_ITBUFEN);

  ////CHECK FOR THE SB INTERRUPT
  temp3 = pI2CHandle->pI2Cx->I2C_SR1 & (1<<I2C_SR1_SB);

  if(temp1 && temp3)
  {
	  ////handle the sb interrupt
	  if(pI2CHandle->TxRxState ==  I2C_BUSY_IN_TX)
	  {
		  I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
	  } else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
	  {
		  I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
	  }
  }

  temp3 = pI2CHandle->pI2Cx->I2C_SR1 & (1<<I2C_SR1_ADDR);

  if (temp1 && temp3)
  {
	  I2C_ClearADDRFlag(pI2CHandle);
  }

  /* 3. Handle BTF interrupt */
  temp3 = pI2CHandle->pI2Cx->I2C_SR1 & (1 << I2C_SR1_BTF);

  if(temp1 && temp3)
  {
      if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
      {
          if(pI2CHandle->TxLen == 0)
          {
              if(pI2CHandle->Sr == I2C_DISABLE_SR)
              {
                  I2C_GenerateStop(pI2CHandle->pI2Cx);
              }

              I2C_CloseSendReception(pI2CHandle);
              I2C_ApplicationEventCallBack(
                  pI2CHandle->pI2Cx,
                  I2C_EV_TX_CMPLT);
          }
      }
  }



  temp3 = pI2CHandle->pI2Cx->I2C_SR1 & (1<<I2C_SR1_TXE);
  if(temp1 && temp2 && temp3)
  {
	  if(pI2CHandle->pI2Cx->I2C_SR2 & (1 << I2C_SR2_MSL))
	  {

	  if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
	  {

	  if(pI2CHandle->TxLen >0)
	  {
	  pI2CHandle->pI2Cx->I2C_DR = *(pI2CHandle->pTxBuffer);
	  (pI2CHandle->pTxBuffer)++;
	  pI2CHandle->TxLen--;
       }
	  }
  }
  }

  temp3 = pI2CHandle->pI2Cx->I2C_SR1 & (1<<I2C_SR1_RXNE);
  if(temp1 && temp2 && temp3)
  {

	  if(pI2CHandle->pI2Cx->I2C_SR2 & (1<<I2C_SR2_MSL))
	  {
		 if(pI2CHandle->RxSize == 1)
		 {
			*(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->I2C_DR;
			pI2CHandle->pRxBuffer++;
			pI2CHandle->RxLen--;


		 }else if (pI2CHandle->RxSize >1)
		 {
			 if(pI2CHandle->RxLen ==2)
			 {
				 pI2CHandle->pI2Cx->I2C_CR1 &= (1 <<  I2C_CR1_ACK);
			 }
				 *(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->I2C_DR;
				 pI2CHandle->RxSize--;
				 pI2CHandle->pRxBuffer++;


		 }
		 if(pI2CHandle->RxLen ==0)
		 {
			// I2C_CloseRecvReception(pI2CHandle);
			 I2C_ApplicationEventCallBack(pI2CHandle->pI2Cx,I2C_EV_TX_CMPLT);
		 }



	  }


  }


}
void I2C_ER_IRQHandling(I2C_Handle_t *pI2Cx);
/*************** MASTER RX *****************/
void I2C_MasterRecvData(I2C_RegDef_t *pI2Cx,
                        uint8_t *pRxBuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr)
{
	I2C_GenerateStart(pI2Cx);
	while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_SB));

	I2C_ExecuteAddressPhaseRead(pI2Cx, SlaveAddr);
	while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_ADDR));

	if(Len == 1)
	{
		pI2Cx->I2C_CR1 &= ~(1 << I2C_CR1_ACK);
		//I2C_ClearADDRFlag(pI2Cx);
		I2C_GenerateStop(pI2Cx);

		while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_RXNE));
		*pRxBuffer = pI2Cx->I2C_DR;
	}
	else
	{
		//I2C_ClearADDRFlag(pI2Cx);

		while(Len > 0)
		{
			while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_RXNE));

			if(Len == 2)
			{
				pI2Cx->I2C_CR1 &= ~(1 << I2C_CR1_ACK);
				I2C_GenerateStop(pI2Cx);
			}

			*pRxBuffer++ = pI2Cx->I2C_DR;
			Len--;
		}
	}

	pI2Cx->I2C_CR1 |= (1 << I2C_CR1_ACK);
}

/*************** LOW LEVEL *****************/
static void I2C_GenerateStart(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->I2C_CR1 |= (1 << I2C_CR1_START);
}

static void I2C_GenerateStop(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->I2C_CR1 |= (1 << I2C_CR1_STOP);
}

static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	pI2Cx->I2C_DR = (SlaveAddr << 1);
}

static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	pI2Cx->I2C_DR = (SlaveAddr << 1) | 1;
}

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHanlde)
{
	uint32_t dummyread;
	if(pI2CHanlde->pI2Cx->I2C_SR2 & (1<<I2C_SR2_MSL))

	{
		if(pI2CHanlde->TxRxState == I2C_BUSY_IN_RX)
		{
			if(pI2CHanlde->RxSize ==1)
			{
				pI2CHanlde->pI2Cx->I2C_CR1 &= ~(1<<I2C_CR1_ACK);
				dummyread = pI2CHanlde->pI2Cx->I2C_SR1;
				dummyread = pI2CHanlde->pI2Cx->I2C_SR2;

			}else
			{
				dummyread = pI2CHanlde->pI2Cx->I2C_SR1;
			    dummyread = pI2CHanlde->pI2Cx->I2C_SR2;

			}

		}
	}else
	{
		dummyread = pI2CHanlde->pI2Cx->I2C_SR1;
	    dummyread = pI2CHanlde->pI2Cx->I2C_SR2;

	}

   (void)dummyread;
}



static void I2C_CloseSendReception(I2C_Handle_t *pI2CHandle)
{
/////close the interrupts

	pI2CHandle->pI2Cx->I2C_CR2   &= ~(1<< I2C_CR2_ITBUFEN);
	pI2CHandle->pI2Cx->I2C_CR2   &= ~(1<< I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->TxLen = 0;


}



 void I2C_CloseRecvReception(I2C_Handle_t *pI2CHandle)
{
    pI2CHandle->pI2Cx->I2C_CR2 &= ~(1 << I2C_CR2_ITBUFEN);
    pI2CHandle->pI2Cx->I2C_CR2 &= ~(1 << I2C_CR2_ITEVTEN);


    pI2CHandle->TxRxState = I2C_READY;
    pI2CHandle->pRxBuffer = NULL;
    pI2CHandle->RxLen = 0;
    pI2CHandle->RxSize = 0;

    /* Restore ACK for next transfer */
    pI2CHandle->pI2Cx->I2C_CR1 |= (1 << I2C_CR1_ACK);
}




