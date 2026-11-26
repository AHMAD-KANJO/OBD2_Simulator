/** @addtogroup CMSIS_Device
  * @{
  */

/** @addtogroup stm32f427xx
  * @{
  */

  /*********************************************************************************
    Library: HW Defs
    Family:  STM32F4xx
  *********************************************************************************/
#ifndef WIN_MCU_H
#define WIN_MCU_H

#include <stdint.h>
#include "AType.h"
#include "utils/logger.h"
#include "lib/tstring.h"

#include "protocol/frame.h"

#include "stm32f427xx.h"

//#include "MicroC.h"

struct TReg4 {
    int B0 : 1;
};

#define sbit int
#define at 
// GPIO REG

#if 0 //def _GPIO_PINMASK_0
static const uint16_t

_GPIO_PINMASK_0 = 0x0001l,
 _GPIO_PINMASK_1 = 0x0002l,
_GPIO_PINMASK_2 = 0x0004l,
_GPIO_PINMASK_3 = 0x0008l,
_GPIO_PINMASK_4 = 0x0010l,
_GPIO_PINMASK_5 = 0x0020l,
_GPIO_PINMASK_6 = 0x0040,
_GPIO_PINMASK_7 = 0x0080,
_GPIO_PINMASK_8 = 0x0100,
_GPIO_PINMASK_9 = 0x0200,
_GPIO_PINMASK_10 = 0x0400,
_GPIO_PINMASK_11 = 0x0800,
_GPIO_PINMASK_12 = 0x1000,
_GPIO_PINMASK_13 = 0x2000,
_GPIO_PINMASK_14 = 0x4000,
_GPIO_PINMASK_15 = 0x8000,
_GPIO_PINMASK_LOW = 0x00FF,
_GPIO_PINMASK_HIGH = 0xFF00,
_GPIO_PINMASK_ALL = 0xFFFF;

#endif

static const unsigned long

_GPIO_CFG_MODE_ANALOG = 0x1,
_GPIO_CFG_MODE_INPUT = 0x2,
_GPIO_CFG_MODE_OUTPUT = 0x4,
_GPIO_CFG_MODE_ALT_FUNCTION = 0x8,


_GPIO_CFG_OTYPE_PP = 0x10,
_GPIO_CFG_OTYPE_OD = 0x20,

_GPIO_CFG_SPEED_100MHz = 100,
_GPIO_CFG_AF_USART1 = 1,
_GPIO_CFG_AF_USART2 = 2,

_GPIO_CFG_PULL_NO = 0x40,
_GPIO_CFG_PULL_UP = 0x80,
_GPIO_CFG_PULL_DOWN = 0x100,


_GPIO_CFG_SPEED_2MHZ = 0x200,
_GPIO_CFG_SPEED_LOW = 0x200,
_GPIO_CFG_SPEED_10MHZ = 0x400,
_GPIO_CFG_SPEED_MEDIUM = 0x400,
_GPIO_CFG_SPEED_50MHZ = 0x800,
_GPIO_CFG_SPEED_HIGH = 0x800,
_GPIO_CFG_SPEED_MAX = 0x80000l;

static unsigned long const _GPIO_CFG_AF2_TIM1 = (2ul << (20)),
_GPIO_CFG_AF1_TIM3 = (1ul << (20));

#ifndef GPIOA_BASE
#define GPIOA_BASE (*(char*) 0x4000000)
#define GPIOB_BASE (*(char*) 0x4000100)
#define GPIOC_BASE (*(char*) 0x4000200)
#define GPIOD_BASE (*(char*) 0x4000300)
#define GPIOE_BASE (*(char*) 0x4000400)
#define GPIOF_BASE (*(char*) 0x4000500)
#define GPIOG_BASE (*(char*) 0x4000600)

#endif



extern uint32_t UID_Base[3];
#undef UID_BASE
#define UID_BASE UID_Base

extern  TReg16 GPIOA_PUPDR, GPIOB_PUPDR, GPIOC_PUPDR, GPIOD_PUPDR, GPIOE_PUPDR, GPIOF_PUPDR, GPIOG_PUPDR, GPIOH_PUPDR, GPIOI_PUPDR;
extern TReg16 GPIOA_ODR, GPIOB_ODR, GPIOC_ODR, GPIOD_ODR, GPIOE_ODR, GPIOF_ODR, GPIOG_ODR, GPIOH_ODR, GPIOI_ODR;
extern TReg16 GPIOA_IDR, GPIOB_IDR, GPIOC_IDR, GPIOD_IDR, GPIOE_IDR, GPIOF_IDR, GPIOG_IDR, GPIOH_IDR, GPIOI_IDR;
extern TReg16 GPIOA_BSRR, GPIOB_BSRR, GPIOC_BSRR, GPIOD_BSRR, GPIOE_BSRR, GPIOF_BSRR, GPIOG_BSRR, GPIOH_BSRR, GPIOI_BSRR, GPIOJ_BSRR;
extern TReg16 GPIOA_MODER, GPIOB_MODER, GPIOC_MODER, GPIOD_MODER, GPIOE_MODER, GPIOF_MODER, GPIOG_MODER, GPIOH_MODER, GPIOI_MODER, GPIOJ_MODER;
extern TReg16 SYSCFG_VREFBUF_CFGR1;

//DMA registers

extern struct TDMAREG {
    int EN;
    int MINC;
    int MIRC;
    int PL0;                                                                         //Priority level high
    int PL1;                                                                         //Priority level high
    int PINC;                                                                         //Priority level high
    int CIRC;                                                                         //Priority level high
    int PSIZE0;                                                                         //Priority level high
    int PSIZE1;                                                                         //Priority level high
    int MSIZE0;                                                                         //Priority level high
    int MSIZE1;                                                                         //Priority level high
    int B4;                                                                         //Priority level high
    int TCIE;                                                                         //Priority level high
    int HTIE;
    int TEIE;

}X; // DMA2_S2CR, DMA1_S5CR, DMA1_S1CR, DMA1_S2CR, DMA2_S7CR, DMA1_S3CR;

//extern int DMA2_S2NDTR, DMA1_S5NDTR, DMA1_S1NDTR, DMA1_S2NDTR,DMA2_Stream7->NDTR, DMA1_Stream3->NDTR;
#define DMA1_S5NDTR DMA1_Stream5->NDTR 
#define DMA2_S2NDTR DMA2_Stream2->NDTR 
#define DMA2_S7NDTR DMA2_Stream7->NDTR 
#define DMA1_S1NDTR DMA1_Stream1->NDTR 
#define DMA1_S2NDTR DMA1_Stream2->NDTR 

//#define DMA2_S2M0AR DMA2->HIFCR 



#define DMA2_S2CR ((TDMA_SxCR*)&DMA2_Stream2->CR)[0] 
#define DMA2_S7CR ((TDMA_SxCR*)&DMA2_Stream7->CR)[0]  
#define DMA1_S5CR ((TDMA_SxCR*)&DMA1_Stream5->CR)[0]  
#define DMA1_S1CR ((TDMA_SxCR*)&DMA1_Stream1->CR)[0]  
#define DMA1_S2CR ((TDMA_SxCR*)&DMA1_Stream2->CR)[0]  
#define DMA1_S3CR ((TDMA_SxCR*)&DMA1_Stream3->CR)[0]  

#define DMA2_S2M0AR DMA1_Stream2->M0AR 
#define DMA2_S2PAR DMA1_Stream2->PAR 




//extern int DMAMUX_C0CR, DMAMUX_C1CR, DMAMUX_C2CR, DMAMUX_C3CR, DMAMUX_C4CR, DMAMUX_C5CR;

//extern unsigned long DMA2_Stream2->PAR, DMA1_Stream5->PAR , DMA1_Stream1->PAR, DMA1_Stream2->PAR, DMA2_Stream7->PAR, DMA1_Stream3->PAR;
//extern unsigned long DMA_CMAR1, DMA_CMAR2, DMA_CMAR3, DMA_CMAR4, DMA_CMAR5, DMA_CMAR6;

//ADC
#define _ADC_CHANNEL_0 0
#define _ADC_CHANNEL_1 1
#define _ADC_CHANNEL_2 2
#define _ADC_CHANNEL_3 3
#define _ADC_CHANNEL_4 4
#define _ADC_CHANNEL_5 5
#define _ADC_CHANNEL_6 6
#define _ADC_CHANNEL_7 7
#define _ADC_CHANNEL_8 8
#define _ADC_CHANNEL_9 9
#define _ADC_CHANNEL_14 14
#define _ADC_CHANNEL_15 15

//int ADC_CCR;
//extern struct TADC_CR {
//    int ADVREGEN;
//} ADC_CR;
//
//extern struct TADC_CRR {
//    int TSEN;
//}ADC_CCR;
//
//extern struct TADC_CFGR2 {
//    char ovsr0 : 1;
//    char ovsr1 : 1;
//    char ovsr2 : 1; //using hardware over sampler
//    int ovse : 1;
//}ADC_CFGR2;

extern struct TADC1_CR2 {
    char ADON : 1;
}ADC1_CR2bits;


// UART
//#define _UART_8_BIT_DATA 0
//#define _UART_NOPARITY 1
//#define _UART_ONE_STOPBIT 2
//#define _UART_EVENPARITY 3
//#define _UART_ODDPARITY 4

extern struct TUSART_CR1 {
    int CEN : 1;
    int TE : 1;
    int UE : 1;
    int RE : 1;
    int RXNEIE : 1;
} USART1_CR1, USART2_CR1, USART3_CR1, UART4_CR1;

extern struct TUSART_CR2 {
    int RTOEN : 1;

} USART1_CR2, USART2_CR2, USART3_CR2, UART4_CR2;

extern struct TUSART_CR3 {
    int DMAR;
    int DMAT;
} USART1_CR3, USART2_CR3, USART3_CR3, UART4_CR3;

extern int  _GPIO_MODULE_USART1_PC4_5, _GPIO_MODULE_USART2_PA23, _GPIO_MODULE_USART3_PB10_11, _GPIO_MODULE_USART4_PC10_11;

//TIMER

extern struct TTIM_SMCR {
    int ETP;
    int ECE;
    int CEN;
} TIM4_SMCR, TIM3_SMCR, TIM6_SMCR;

extern struct TTIM_CR1 {
    int CEN;
} TIM4_CR1, TIM3_CR1, TIM6_CR1;

extern struct TUSART1_SR {
    int RXNE;
} USART1_SR;

extern struct TRCC_APBENR {
    int ADC1EN;
    int ECE;
    int UART4EN;
    int TIM3EN;
    int TIM4EN;
    int TIM6EN;

}RCC_APB1ENR, RCC_APB2ENR;

extern struct TRCC_AHBENR {
    int B0;
    int GPIOCEN;
    int DMA2EN;
    int DMA1EN;
} RCC_AHB1ENR;

//typedef struct TGPIO {
//    struct {
//        uint32_t Func;
//        uint32_t Mask;
//    };
//    uint32_t In;
//    uint32_t Out;
//}TGPIO;


typedef struct TUartConfig {
    int bps; int BIT_DATA; int PARITY; int STOPBIT; void* pMODULE;    //used for testing only
}TUartConfig;

//typedef struct tagSCB_CPUIDBITS {
//    union {
//        struct {
//            unsigned Revision : 4;
//            unsigned PartNo : 12;
//            unsigned CONSTANT : 4;
//            unsigned Variant : 4;
//            unsigned Implementer : 8;
//        };
//    };
//} typeSCB_CPUIDBITS;

typedef struct tagLPUART_CR1BITS {
    union {
        struct {
            unsigned UE : 1;
            unsigned UESM : 1;
            unsigned RE : 1;
            unsigned TE : 1;
            unsigned IDLEIE : 1;
            unsigned RXNEIE : 1;
            unsigned TCIE : 1;
            unsigned TXEIE : 1;
            unsigned PEIE : 1;
            unsigned PS : 1;
            unsigned PCE : 1;
            unsigned WAKE : 1;
            unsigned M0 : 1;
            unsigned MME : 1;
            unsigned CMIE : 1;
            unsigned : 1;
            unsigned DEDT0 : 5;
            unsigned DEAT : 5;
            unsigned : 2;
            unsigned M1 : 1;
            unsigned FIFOEN : 1;
            unsigned TXFEIE : 1;
            unsigned RXFFIE : 1;
        };
    };
} typeLPUART_CR1BITS;
//sfr volatile typeLPUART_CR1BITS LPUART_CR1bits absolute 0x40008000;

typedef struct tagLPUART_CR2BITS {
    union {
        struct {
            unsigned : 4;
            unsigned ADDM7 : 1;
            unsigned : 7;
            unsigned STOP : 2;
            unsigned : 1;
            unsigned SWAP : 1;
            unsigned RXINV : 1;
            unsigned TXINV : 1;
            unsigned TAINV : 1;
            unsigned MSBFIRST : 1;
            unsigned : 4;
            unsigned ADD0_3 : 4;
            unsigned ADD4_7 : 4;
        };
    };
} typeLPUART_CR2BITS;
//sfr volatile typeLPUART_CR2BITS LPUART_CR2bits absolute 0x40008004;

typedef struct tagLPUART_CR3BITS {
    union {
        struct {
            unsigned EIE : 1;
            unsigned : 2;
            unsigned HDSEL : 1;
            unsigned : 2;
            unsigned DMAR : 1;
            unsigned DMAT : 1;
            unsigned RTSE : 1;
            unsigned CTSE : 1;
            unsigned CTSIE : 1;
            unsigned : 1;
            unsigned OVRDIS : 1;
            unsigned DDRE : 1;
            unsigned DEM : 1;
            unsigned DEP : 1;
            unsigned : 4;
            unsigned WUS : 2;
            unsigned WUFIE : 1;
            unsigned TXFTIE : 1;
            unsigned : 1;
            unsigned RXFTCFG : 3;
            unsigned RXFTIE : 1;
            unsigned TXFTCFG : 3;
        };
    };
} typeLPUART_CR3BITS;

//typedef struct
//{
//
//    uint32_t CR1;         /*!< USART Control register 1,                 Address offset: 0x00  */
//    uint32_t CR2;         /*!< USART Control register 2,                 Address offset: 0x04  */
//    uint32_t CR3;         /*!< USART Control register 3,                 Address offset: 0x08  */
//    uint32_t DR;
//    uint32_t BRR;         /*!< USART Baud rate register,                 Address offset: 0x0C  */
//    uint32_t GTPR;        /*!< USART Guard time and prescaler register,  Address offset: 0x10  */
//    uint32_t RTOR;        /*!< USART Receiver Time Out register,         Address offset: 0x14  */
//    uint32_t RQR;         /*!< USART Request register,                   Address offset: 0x18  */
//    uint32_t ISR;         /*!< USART Interrupt and status register,      Address offset: 0x1C  */
//    uint32_t ICR;         /*!< USART Interrupt flag Clear register,      Address offset: 0x20  */
//    uint32_t RDR;         /*!< USART Receive Data register,              Address offset: 0x24  */
//    uint32_t TDR;         /*!< USART Transmit Data register,             Address offset: 0x28  */
//    uint32_t PRESC;       /*!< USART Prescaler register,                 Address offset: 0x2C  */
//} USART_TypeDef1;

typedef struct tagDMA2_S0CRBITS {
    union {
        struct {
            unsigned EN : 1;
            unsigned DMEIE : 1;
            unsigned TEIE : 1;
            unsigned HTIE : 1;
            unsigned TCIE : 1;
            unsigned PFCTRL : 1;
            unsigned DIR0 : 1;
            unsigned DIR1 : 1;
            unsigned CIRC : 1;
            unsigned PINC : 1;
            unsigned MINC : 1;
            unsigned PSIZE0 : 1;
            unsigned PSIZE1 : 1;
            unsigned MSIZE0 : 1;
            unsigned MSIZE1 : 1;
            unsigned PINCOS : 1;
            unsigned PL0 : 1;
            unsigned PL1 : 1;
            unsigned DBM : 1;
            unsigned CT : 1;
            unsigned : 1;
            unsigned PBURST : 2;
            unsigned MBURST : 2;
            unsigned CHSEL0 : 1;
            unsigned CHSEL1 : 1;
            unsigned CHSEL2 : 1;
            unsigned : 4;
        };
    };
} TDMA_SxCR;

extern TUartConfig Uart1Config, Uart2Config, Uart3Config, Uart4Config;    //used for testing only

//extern unsigned int GPIOA_IDR, GPIOB_IDR, GPIOC_IDR, GPIOD_IDR, GPIOE_IDR, GPIOF_IDR, GPIOG_IDR, GPIOH_IDR, GPIOI_IDR, GPIOJ_IDR;


extern int TIM4_ARR, TIM3_ARR, TIM6_ARR;
extern int TIM4_PSC, TIM3_PSC, TIM6_PSC;
extern int TIM4_ARR, TIM3_ARR, TIM6_ARR;
extern int TIM4_CNT, TIM1_CNT, TIM6_CNT;
//extern int DMA_IFCR, DMA_ISR;
extern int USART1_RTOR, USART2_RTOR, USART2_ICR, USART1_DR;
extern int SCB_AIRCR;
extern int IWDG_KR, IWDG_PR, IWDG_RLR;
extern int DMA2_HIFCR;
//extern typeSCB_CPUIDBITS SCB_CPUIDbits;

//extern unsigned char cnv_txt[512];     //buffer used to convert from bin to hex

//for I2C
extern TString I2C_Str;

//for UARTs
extern TString Uart1_Str, Uart3_Str, Uart4_Str;
#define UART2_MYIR_STRING
#ifdef UART2_MYIR_STRING
extern TString Uart2_Str;
#endif

//for AVL4
//extern unsigned char RS232buf[2048];
//extern unsigned char RS232B_Buf[2048];
//extern unsigned char Myirbuf[2048];
//extern unsigned char OBD2buf[2048];   //Data Came from OBD2 through UART4
extern TFrame Frame;	//Generate request
extern int dmalop1, dmalop2, dmalop3, dmalop4;  //counter inside DMA Rx
extern int dmacnt1, dmacnt2, dmacnt3, dmacnt4;  //dma Rx counter history

extern unsigned short led1c, led2c, led3c;   //LEDs cases
//extern int ld1, ld2, ld3, ld4, ld5;  //LEDs hardware pins
extern unsigned int accx, accy, accz, gyrx, gyry, gyrz, temp;
extern int t1b0, t1b1, t1b2, t1fc, t2b0, t2b1, t2b2, t2fc;  //Timer Divider Pins

extern int IsMaintenance;                     //Maintenance mode
extern int LastEchoTime;                          //last known echo message came from MPU

// Digital I/O
extern TReg16 dinputs, doutput;

//extern unsigned char IsBreakLoop;    //0: init only, 1: run loop for 1 time, 
//extern unsigned char IsStop_LEDs;   //1: Stop LEDs control

#undef GPIOA
#undef GPIOB
#undef GPIOC
#undef GPIOD

extern GPIO_TypeDef GPIOx[10];
#define GPIOA  (GPIOx+0)
#define GPIOB  (GPIOx+1)
#define GPIOC  (GPIOx+2)
#define GPIOD  (GPIOx+3)
#define GPIOE  (GPIOx+4)
#define GPIOF  (GPIOx+5)
#define GPIOG  (GPIOx+6)
#define GPIOH  (GPIOx+7)
#define GPIOI  (GPIOx+8)

GPIO_TypeDef* GPIO_Get_TypeDef(char GPIOx_BASE);

//#define GPI_Get_Base(Base) (Base == &GPIOA_BASE) ? GPIOA : (Base == &GPIOB_BASE) ? GPIOB : (Base == &GPIOC_BASE) ? GPIOC : (Base == &GPIOD_BASE) ? GPIOD : (Base == &GPIOG_BASE) ? GPIOG : NULL;

extern USART_TypeDef USARTx[8];

#undef USART1
#undef USART2
#undef USART3
#undef USART4

#define USART1              (USARTx+0)
#define USART2              (USARTx+1)
#define USART3              (USARTx+2)
#define UART4              (USARTx+3)
#define UART5              (USARTx+4)
#define USART6              (USARTx+5)
#define UART7              (USARTx+6)
#define UART8              (USARTx+7)


extern DMA_Stream_TypeDef DMA1_Sx[8];
extern DMA_Stream_TypeDef DMA2_Sx[8];
#undef DMA1_Stream1

#define DMA1_Stream0        ( DMA1_Sx +0 )
#define DMA1_Stream1        ( DMA1_Sx +1 )
#define DMA1_Stream2        ( DMA1_Sx +2 )
#define DMA1_Stream3        ( DMA1_Sx +3 )
#define DMA1_Stream5        ( DMA1_Sx +5 )
#define DMA1_Stream6        ( DMA1_Sx +6 )
#define DMA1_Stream7        ( DMA1_Sx +7 )

#define DMA2_Stream0        ( DMA2_Sx +0 )
#define DMA2_Stream1        ( DMA2_Sx +1 )
#define DMA2_Stream2        ( DMA2_Sx +2 )
#define DMA2_Stream5        ( DMA2_Sx +5 )
#define DMA2_Stream6        ( DMA2_Sx +6 )
#define DMA2_Stream7        ( DMA2_Sx +7 )

extern TIM_TypeDef TIM1[1], TIM4[1], TIM6[1], TIM14[1];


extern CAN_TypeDef CANx[2];
#define CAN1 (CANx + 0)      //it will enable CANBus unit
#define CAN2 (CANx + 1)

extern IWDG_TypeDef IWDG[1];

extern RCC_TypeDef RCC[1];

extern PWR_TypeDef PWR[1];

extern I2C_TypeDef I2C1[1];

extern ADC_TypeDef ADC1[1];

extern  FLASH_TypeDef FLASH[1];

extern ADC_Common_TypeDef ADC123_COMMON[1];

#define iv 
#define ics 
#define IVT_INT_DMA_Channel4_5_6_7_DMAMUX
#define IVT_INT_NMI

#define IVT_INT_MEMMANAGE 
#define IVT_INT_BUSFAULT 
#define IVT_INT_USAGEFAULT
#define IVT_INT_USART1

#define END_MODE_STOP 0         //for MPU6050 I2C
#define END_MODE_RESTART 1

#define IVT_INT_HardFault
#define ICS_AUTO
#define NVIC_IntEnable(...)
#define EnableInterrupts(...)
#define DisableInterrupts(...)

// UART
#define  _UART_9_BIT_DATA 9
#define _UART_8_BIT_DATA 8
#define _UART_7_BIT_DATA 7
#define _UART_NOPARITY 0
#define _UART_EVENPARITY 222
#define _UART_ODDPARITY 111
#define _UART_ONE_STOPBIT 1
#define _UART_TWO_STOPBITS 2

#define _GPIO_CFG_AF_TIM3 3
#define _GPIO_CFG_AF_TIM4 4
#define _GPIO_CFG_AF_UART4 14
#define _GPIO_CFG_SPEED_50MHz 50

#define GPIO_AF10_OTG_FS        ((uint8_t)0x0A)  /* OTG_FS Alternate Function mapping */
#define FLASH_LATENCY_0                FLASH_ACR_LATENCY_0WS   /*!< FLASH Zero Latency cycle      */

extern int _GPIO_MODULE_UART4_PC10_11;
extern int _GPIO_MODULE_USART1_PA9_10;
extern int _GPIO_MODULE_UART5_PC12_PD2;
extern int _GPIO_MODULE_USART6_PC67;
extern int _GPIO_MODULE_UART7_PE78;
extern int _GPIO_MODULE_UART8_PE01;
extern int _GPIO_MODULE_I2C1_PB89;

extern uint32_t SystemCoreClock;          /*!< System Clock Frequency (Core Clock) */

#define SYSRESETREQ 2

# define HTONS(A) ((((uint16_t)(A) & 0xff00) >> 8) | \
                  (((uint16_t)(A) & 0x00ff) << 8))
# define HTONL(A) ((((uint32_t)(A) & 0xff000000) >> 24) | \
                  (((uint32_t)(A) & 0x00ff0000) >> 8) | \
                  (((uint32_t)(A) & 0x0000ff00) << 8) | \
                  (((uint32_t)(A) & 0x000000ff) << 24))

//======================================== FUNCTIONS ===========================================

//void System_Init(void);
//void ADXL345_cfg();
//void OBD2_cfg();
//void Read_Gsensor();

void bytetohex(unsigned char Byte, char* Hex);
void WordToHex(uint16_t Short, char* pHex);

//============================================

//============================================
void Soft_I2C_Init();
void Soft_I2C_Start();
void Soft_I2C_Stop();
int Soft_I2C_Write(uint8_t Byte);

char Soft_I2C_Read(int More);

unsigned I2C1_Write(unsigned char slave_address, unsigned char* buf, unsigned long count, unsigned long END_mode);
void I2C1_Init_Advanced(unsigned long I2C_ClockSpeed, void* module);
void I2C1_Read(char slave_address, char* ptrdata, unsigned long count, unsigned long END_mode);
#define I2C1_SetTimeoutCallback(...)  //May we define later

//void read_all() {}
//void send_all() {}
//void led_ind() {}
void delay_ms(int ms);
void delay_us(int us);
void vdelay_ms(int vms);

void GPIO_Config(void* Base, uint32_t Mask, uint32_t Func);
void GPIO_Digital_input(void* Base, uint32_t Mask);
void GPIO_Digital_output(void* Base, uint32_t Mask);

void ADC_Set_Input_Channel(int Chan);
void ADC1_Init();
uint32_t ADC1_Get_Sample(uint32_t INP);

//int Ow_Reset(void* Base, uint8_t pin);
//void Ow_Write(void* Base, uint8_t pin, uint8_t data);
//char Ow_Read(void* Base, uint8_t pin);

void UART1_Init();
void UART1_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE);
void UART2_Init();
void UART2_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE);

void UART3_Init();
void UART3_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE);
void UART4_Init();
void UART4_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE);

//================================================================

void uart1_write_text(char* pStr);
void uart1_write(unsigned char X);
//===============================================================================================


#ifdef UART2_MYIR_STRING
void uart2_write(char X);
//=================================================
void uart2_write_text(char* pStr);
//=================================================
#endif

//void uart2_write_short(int Short)
//{
//    char cnv_txt[5] = { 0 };
//    bytetohex(((char*)&Short)[1], cnv_txt);
//    bytetohex(((char*)&Short)[0], cnv_txt + 2);
//    uart2_write_text(cnv_txt);
//}
void uart3_write(unsigned char X);


//================================================================
void uart4_write_text(char* pStr);
//=================================================================================
void uart4_write(unsigned char X);
//================================================================

void uart5_write(unsigned char X);
void uart6_write(unsigned char X);
void uart7_write(unsigned char X);
void uart8_write(unsigned char X);

// Function to convert a single hex character to its integer value
int hexCharToInt(char ch);

// Function to convert two hex characters into a byte
int hextobyte(char* Hex);

//=========================================================
void bytetohex(unsigned char Byte, char* Hex);
//==========================================================
int str_cut_left(char* Str, int CharNum);


//========================================================
void System_Init(void);
//========================================================
void _Win_Loop_Test();

#define Win_Loop_Test() _Win_Loop_Test(); if(Config.IsBreakLoop) break

//void Read_StaticPtr(unsigned char Uart_Buf_Num, char* Buf, int Size);
//void WriteTo_StaticPtr(unsigned char Uart_Buf_Num, char* Buf, int Size);


//extern int AVL4_main();
extern void System_Init(void);


//========================================================

#endif
