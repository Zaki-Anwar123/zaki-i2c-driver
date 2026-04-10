/*
 * stm32f1xx.h
 * Author: zakia
 */

#ifndef INC_STM32F1XX_H_
#define INC_STM32F1XX_H_

#include <stdint.h>
#include <stddef.h>
#include "stm32f1xx_rcc_driver.h"

/* microprocessor specific files  */
//interrupt set enable registers

#define      __weak  __attribute__((weak))

#define   ISER0        (uint32_t*)0xE000E100
#define   ISER1        (uint32_t*)0xE000E104
#define   ISER2        (uint32_t*)0xE000E108
#define   ISER3        (uint32_t*)0xE000E10C

//interrupt set disable registers

#define   ICER0        (uint32_t*)0XE000E180
#define   ICER1        (uint32_t*)0xE000E184
#define   ICER2        (uint32_t*)0xE000E188
#define   ICER3        (uint32_t*)0xE000E18C


////priority base address
#define  IPR0            (uint32_t*)0xE000E400
#define  IPR1            (uint32_t*)0xE000E404
#define  IPR2            (uint32_t*)0xE000E408
#define  IPR3            (uint32_t*)0xE000E40C


#define NO_PR_BITS_IMPLEMENTED  4
/* Base addresses */
#define FLASH_MEM       0x08000000U
#define SRAM            0x20000000U
#define ROM             0x1FFFF000U

#define APB1_BASEADDR   0x40000000U
#define APB2_BASEADDR   0x40010000U
#define AHB_BASEADDR    0x40018000U
#define AFIO_BASEADDR   0x40010000U

#define EXTI_BASEADDR   0x40010400
#define RCC_BASE        0x40021000U
#define ENABLE         1
#define DISABLE        0
#define FLAG_RESET     0
#define FLAG_SET       1


//////IRQ NUMBER FOR THE EXTI

#define   EXTI0_IRQn      6
#define   EXTI1_IRQn      7
#define   EXTI2_IRQn      8
#define   EXTI3_IRQn      9
#define   EXTI4_IRQn      10
#define   EXTI9_5_IRQn    23
#define   EXTI15_10_IRQn  40

/////IRQ NUMBER FOR SPI PERIPHERALS

#define  SPI1_IRQn        35
#define  SPI2_IRQn        36
#define  SPI3_IRQn        53

/////IRQ NUMBER FOR I2C PERIPHERALS

#define  I2C1_EV          31
#define  I2C1_ER          32
#define  I2C2_EV          33
#define  I2C2_ER          34

#define I2C_READY         0
#define I2C_BUSY_IN_RX    1
#define I2C_BUSY_IN_TX    2


#define SPI_READY         0
#define SPI_BUSY_IN_RX    1
#define SPI_BUSY_IN_TX    2

///POSSIBLE SPI POSSIBLE EVENTS

#define SPI_EVENT_TX_CMPLT   1
#define SPI_EVENT_RX_CMPLT   2
#define SPI_EVENT_OVR_ERR    3
#define SPI_EVENT_CRC_ERR    4


/* GPIO base addresses */
#define GPIOA_BASEADDR  0x40010800U
#define GPIOB_BASEADDR  0x40010C00U
#define GPIOC_BASEADDR  0x40011000U
#define GPIOD_BASEADDR  0x40011400U
#define GPIOE_BASEADDR  0x40011800U
#define GPIOF_BASEADDR  0x40011C00U
#define GPIOG_BASEADDR  0x40012000U

/* USART BASE ADDRESS */

#define USART1_BASEADDR  0x40013800U
#define USART2_BASEADDR  0x40004400U
#define USART3_BASEADDR  0x40004000U
#define UART4_BASEADDR   0x40004C00U
#define UART5_BASEADDR   0x40005000U
/* SPI BASE ADDRESS */
#define SPI1_BASEADDR  0x40013000U
#define SPI2_BASEADDR  0x40003800U
#define SPI3_BASEADDR  0x40003C00U

/* AFIO REGISTER STRUCTURE */
typedef struct {
	uint32_t   EVCR;
	uint32_t   MAPR;
	uint32_t   EXTICR[4];

}AFIO_Config_t;

/* EXTI register structure */
typedef struct {
    uint32_t IMR;
    uint32_t EMR;
    uint32_t RTSR;
    uint32_t FTSR;
    uint32_t SWIER;
    uint32_t PR;
} EXTI_RegDef_t;



/* GPIO register structure */
typedef struct {
    uint32_t CRL;
    uint32_t CRH;
    uint32_t IDR;
    uint32_t ODR;
    uint32_t BSRR;
    uint32_t BRR;
    uint32_t LCKR;     // FIXED name
} GPIO_RegDef_t;

/* SPI REG DEFINITION MACROS */
typedef struct
{

	uint32_t SPI_CR1;
	uint32_t SPI_CR2;
	uint32_t SPI_SR;
	uint32_t SPI_DR;
	uint32_t SPI_CRCPR;
	uint32_t SPI_RXCRCR;
	uint32_t SPI_TXCRCR;
	uint32_t SPI_I2SCFGR;
	uint32_t I2SPR;



}SPI_RegDef_t;

/* USART REG DEFINITION MACROS */
typedef struct
{

	uint32_t USART_SR;
	uint32_t USART_DR;
	uint32_t USART_BRR;
	uint32_t USART_CR1;
	uint32_t USART_CR2;
	uint32_t USART_CR3;
	uint32_t USART_GTPR;

}USART_RegDef_t;


/* USART POINTER MACROS */

#define USART1   ((USART_RegDef_t*) USART1_BASEADDR)
#define USART2   ((USART_RegDef_t*) USART2_BASEADDR)
#define USART3   ((USART_RegDef_t*) USART3_BASEADDR)
#define UART4    ((USART_RegDef_t*) UART4_BASEADDR)
#define UART5    ((USART_RegDef_t*) UART5_BASEADDR)



typedef struct
{

	uint32_t I2C_CR1;
	uint32_t I2C_CR2;
	uint32_t I2C_OAR1;
	uint32_t I2C_OAR2;
	uint32_t I2C_DR;
	uint32_t I2C_SR1;
	uint32_t I2C_SR2;
	uint32_t I2C_CCR;
	uint32_t I2C_TRISE;

}I2C_RegDef_t;

///I2C POINTER MACROS

#define I2C1          ((I2C_RegDef_t*)0x40005400)
#define I2C2          ((I2C_RegDef_t*)0x40005800)

////I2C REGISTERS MODES



#define  SPI_CR1_CPHA         0
#define  SPI_CR1_CPOL         1
#define  SPI_CR1_MSTR         2
#define  SPI_CR1_BR           3
#define  SPI_CR1_SPE          6
#define  SPI_CR1_LSB_FIRST    7
#define  SPI_CR1_SSI          8
#define  SPI_CR1_SSM          9
#define  SPI_CR1_RX_ONLY      10
#define  SPI_CR1_DFF          11
#define  SPI_CR1_CRC_NXT      12
#define  SPI_CR1_CRC_EN       13
#define  SPI_CR1_BIDI_OE      14
#define  SPI_CR1_BIDI_MODE    15


/* GPIO pointer macros */
#define GPIOA  ((GPIO_RegDef_t*) GPIOA_BASEADDR)
#define GPIOB  ((GPIO_RegDef_t*) GPIOB_BASEADDR)
#define GPIOC  ((GPIO_RegDef_t*) GPIOC_BASEADDR)
#define GPIOD  ((GPIO_RegDef_t*) GPIOD_BASEADDR)
#define GPIOE  ((GPIO_RegDef_t*) GPIOE_BASEADDR)
#define GPIOF  ((GPIO_RegDef_t*) GPIOF_BASEADDR)
#define GPIOG  ((GPIO_RegDef_t*) GPIOG_BASEADDR)

/*SPI POINTER MACROS  */

#define SPI1    ((SPI_RegDef_t*) SPI1_BASEADDR)
#define SPI2    ((SPI_RegDef_t*) SPI2_BASEADDR)
#define SPI3    ((SPI_RegDef_t*) SPI3_BASEADDR)

/* RCC base */
#define RCC_BASE   0x40021000U

typedef struct {
    uint32_t RCC_CR;
    uint32_t RCC_CFGR;
    uint32_t RCC_CIR;
    uint32_t RCC_APB2RSTR;
    uint32_t RCC_APB1RSTR;
    uint32_t RCC_AHBENR;
    uint32_t RCC_APB2ENR;
    uint32_t RCC_APB1ENR;
    uint32_t RCC_BDCR;
    uint32_t RCC_CSR;
} RCC_RegDef_t;

#define RCC                  ((RCC_RegDef_t*) RCC_BASE)
#define AFIO                 ((AFIO_Config_t*)AFIO_BASEADDR)
#define EXTI_REG             ((EXTI_RegDef_t*)EXTI_BASEADDR)

#define AFIO_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 0))
#define AFIO_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 0))
/* Clock enable macros */
#define GPIOA_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 2))
#define GPIOB_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 3))
#define GPIOC_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 4))
#define GPIOD_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 5))
#define GPIOE_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 6))
#define GPIOF_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 7))
#define GPIOG_CLK_EN()   (RCC->RCC_APB2ENR |= (1 << 8))


#define SPI1_CLK_EN()     (RCC->RCC_APB2ENR |= (1 << 12))
#define SPI2_CLK_EN()     (RCC->RCC_APB1ENR |= (1 << 14))
#define SPI3_CLK_EN()     (RCC->RCC_APB2ENR |= (1 << 15))

#define I2C1_CLK_EN()     (RCC->RCC_APB1ENR |= (1 << 21))
#define I2C2_CLK_EN()     (RCC->RCC_APB1ENR |= (1 << 22))

#define USART1_CLK_EN()    RCC->RCC_APB2ENR |= (1<<14)
#define USART2_CLK_EN()    RCC->RCC_APB1ENR |= (1<<17)
#define USART3_CLK_EN()    RCC->RCC_APB1ENR |= (1<<18)
#define UART4_CLK_EN()     RCC->RCC_APB1ENR |= (1<<19)
#define UART5_CLK_EN()     RCC->RCC_APB1ENR |= (1<<20)


/* Clock disable macros  */

#define GPIOA_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 2))
#define GPIOB_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 3))
#define GPIOC_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 4))
#define GPIOD_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 5))
#define GPIOE_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 6))
#define GPIOF_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 7))
#define GPIOG_CLK_DI()   (RCC->RCC_APB2ENR &= ~(1 << 8))

#define SPI1_CLK_DI()     (RCC->RCC_APB2ENR &= ~(1 << 12))
#define SPI2_CLK_DI()     (RCC->RCC_APB1ENR &= ~(1 << 14))
#define SPI3_CLK_DI()     (RCC->RCC_APB2ENR &= ~(1 << 15))

#define I2C1_CLK_DI()     (RCC->RCC_APB1ENR &= ~(1 << 21))
#define I2C2_CLK_DI()     (RCC->RCC_APB1ENR &= ~(1 << 22))
#define I2C2_CLK_DI()     (RCC->RCC_APB1ENR &= ~(1 << 22))


#define USART1_CLK_DI()    RCC->RCC_APB2ENR |= (1<<14)
#define USART2_CLK_DI()    RCC->RCC_APB1ENR |= (1<<17)
#define USART3_CLK_DI()    RCC->RCC_APB1ENR |= (1<<18)
#define UART4_CLK_DI()     RCC->RCC_APB1ENR |= (1<<19)
#define UART5_CLK_DI()     RCC->RCC_APB1ENR |= (1<<20)
/* GPIO PORT DEINITIALIZE */

#define GPIOA_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 2));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 2));  } while(0)

#define GPIOB_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 3));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 3));  } while(0)

#define GPIOC_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 4));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 4));  } while(0)

#define GPIOD_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 5));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 5));  } while(0)

#define GPIOE_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 6));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 6));  } while(0)

#define GPIOF_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 7));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 7));  } while(0)

#define GPIOG_DeInt()    do{(RCC->RCC_APB2RSTR |= (1 << 8));  \
		                 (RCC->RCC_APB2RSTR &= ~(1 << 8));  } while(0)



#endif /* INC_STM32F1XX_H_ */
