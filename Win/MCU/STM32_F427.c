/*********************************************************************************
  Library: HW Defs
  Family:  STM32F427
*********************************************************************************/

#if 0

//#include <windows.h>   //for Sleep
#include <stdint.h>
#include <string.h>

#include "STM32_F427.h"
//#include "utils/logger.h"
//#include "lib/tstring.h"
//
//#include "main.h"
//
//#include "avl4.h"
//#include "lib/uart.h"
//#include "cli/cli.h"

//#include "..\Win\MCU\stm32f427xx.h"
#include "stm32f427xx.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"

//#include "Win_MCU.h"
//#include "AType.h"
//#include "lib\t8mem.h"
//#include "dev\flashman.h"


 TReg16 GPIOA_PUPDR,  GPIOB_PUPDR,  GPIOC_PUPDR,  GPIOD_PUPDR,  GPIOE_PUPDR,  GPIOF_PUPDR,  GPIOG_PUPDR,  GPIOH_PUPDR,  GPIOI_PUPDR;
 TReg16 GPIOA_ODR, GPIOB_ODR, GPIOC_ODR, GPIOD_ODR, GPIOE_ODR, GPIOF_ODR, GPIOG_ODR, GPIOH_ODR, GPIOI_ODR;
 TReg16 GPIOA_IDR, GPIOB_IDR, GPIOC_IDR, GPIOD_IDR, GPIOE_IDR, GPIOF_IDR, GPIOG_IDR, GPIOH_IDR, GPIOI_IDR;
 TReg16 GPIOA_BSRR, GPIOB_BSRR, GPIOC_BSRR, GPIOD_BSRR, GPIOE_BSRR, GPIOF_BSRR, GPIOG_BSRR, GPIOH_BSRR, GPIOI_BSRR, GPIOJ_BSRR;
 TReg16 GPIOA_MODER, GPIOB_MODER, GPIOC_MODER, GPIOD_MODER, GPIOE_MODER, GPIOF_MODER, GPIOG_MODER, GPIOH_MODER, GPIOI_MODER, GPIOJ_MODER;

TReg16 SYSCFG_VREFBUF_CFGR1;
//DMA registers

//struct TDMAREG DMA2_S2CR, DMA1_S5CR, DMA1_S1CR, DMA1_S2CR, DMA2_S7CR, DMA1_S3CR;

//int DMA2_S2NDTR, DMA1_S5NDTR, DMA1_S1NDTR, DMA1_S2NDTR,DMA2_Stream7->NDTR, DMA1_Stream3->NDTR;
//int DMAMUX_C0CR, DMAMUX_C1CR, DMAMUX_C2CR, DMAMUX_C3CR, DMAMUX_C4CR, DMAMUX_C5CR;

//unsigned long DMA2_Stream2->PAR, DMA1_Stream5->PAR , DMA1_Stream1->PAR, DMA1_Stream2->PAR, DMA2_Stream7->PAR, DMA1_Stream3->PAR;
//unsigned long DMA_CMAR1, DMA_CMAR2, DMA_CMAR3, DMA_CMAR4, DMA_CMAR5, DMA_CMAR6;

//TGPIO GPIOA = { 0 }; // (*(char*)0x4000000)
//TGPIO GPIOB = { 0 }; //  (*(char*) 0x4000100)
//TGPIO GPIOC = { 0 }; //  (*(char*) 0x4000200)
//TGPIO GPIOD = { 0 }; //  (*(char*) 0x4000300)

GPIO_TypeDef GPIOx[10];

TIM_TypeDef TIM1[1], TIM4[1], TIM6[1], TIM14[1];

CAN_TypeDef CANx[2];

USART_TypeDef USARTx[8] = { 0 };

DMA_Stream_TypeDef DMA1_Sx[8], DMA2_Sx[8];

IWDG_TypeDef IWDG[1];

uint32_t SCB_CPUIDx[1];

RCC_TypeDef RCC[1];

PWR_TypeDef PWR[1];

I2C_TypeDef I2C1[1];

ADC_TypeDef ADC1[1];

ADC_Common_TypeDef ADC123_COMMON[1];      

// TGPIO GPI_Get_Base(Base)
// 
//int ADC_CCR;
//struct TADC_CR   ADC_CR;

//struct TADC_CRR  ADC_CCR;

//struct TADC_CFGR2  ADC_CFGR2;

struct TADC1_CR2 ADC1_CR2bits;

//typeSCB_CPUIDBITS SCB_CPUIDbits;


struct TUSART_CR1   USART1_CR1, USART2_CR1, USART3_CR1, UART4_CR1;
struct TUSART_CR2   USART1_CR2, USART2_CR2, USART3_CR2, UART4_CR2;

struct TUSART_CR3   USART1_CR3, USART2_CR3, USART3_CR3, UART4_CR3;

int _GPIO_MODULE_USART1_PC4_5, _GPIO_MODULE_USART2_PA23, _GPIO_MODULE_USART3_PB10_11, _GPIO_MODULE_USART4_PC10_11;

//TIMER

struct TTIM_SMCR   TIM4_SMCR, TIM3_SMCR, TIM6_SMCR;

struct TTIM_CR1   TIM4_CR1, TIM3_CR1, TIM6_CR1;
struct TUSART1_SR USART1_SR;
struct TRCC_APBENR  RCC_APB1ENR, RCC_APB2ENR; 

struct TRCC_AHBENR  RCC_AHB1ENR;

int TIM4_ARR,  TIM3_ARR, TIM6_ARR;
int TIM4_PSC,  TIM3_PSC, TIM6_PSC;
int TIM4_ARR, TIM3_ARR, TIM6_ARR;
int TIM4_CNT, TIM1_CNT, TIM6_CNT;
int DMA_IFCR, DMA_ISR, DMA2_HIFCR;
int USART1_RTOR, USART2_RTOR, USART2_ICR, USART1_DR;
int SCB_AIRCR;
int IWDG_KR, IWDG_PR, IWDG_RLR;

uint32_t UID_Base[3] = { 3801199,1464553476,540031028 };

//Modules defined as int for compatibility
 int _GPIO_MODULE_UART4_PC10_11;
 int _GPIO_MODULE_USART1_PA9_10;
 int _GPIO_MODULE_UART5_PC12_PD2;
 int _GPIO_MODULE_USART6_PC67;
 int _GPIO_MODULE_UART7_PE78;
 int _GPIO_MODULE_UART8_PE01;
 int _GPIO_MODULE_I2C1_PB89;

 uint32_t SystemCoreClock;          /*!< System Clock Frequency (Core Clock) */

//======================================== FUNCTIONS ===========================================

//void ADXL345_cfg();
void OBD2_cfg();
//void Read_Gsensor();
//void Read_owdt();
void bytetohex(unsigned char Byte, char* Hex);

//============================================
//void Soft_I2C_Init() {
//    TString_Init(&I2C_Str, I2C_B, sizeof(I2C_B), 0);
//    TString_Clear(&I2C_Str);
//    I2C_IsStarted = 0;
//    PRINT_FUNC();
//}
//void Soft_I2C_Start() {
//    PRINT_FUNC();
//    if (!I2C_Str.Str)
//    {
//        PRINT_FAIL("I2C Not Init");
//        return;
//    }
//    //TString_Clear(&I2C_Str);
//    I2C_IsStarted = 1;
//    TString_Print(&I2C_Str, "ST ");
//}
//void Soft_I2C_Stop() {
//    PRINT_FUNC();
//    I2C_IsStarted = 0;  //Stop writing
//    if (I2C_Str.Len > I2C_Str.Size / 2)
//    {
//        TString_Clear(&I2C_Str);               //enough to empty the buffer
//        return;
//    }
//    TString_Print(&I2C_Str, "SP-");
//}
//int Soft_I2C_Write(uint8_t Byte) {
//    if (!I2C_IsStarted)
//    {
//        PRINT_FAIL("I2C Port Not started");
//        return 1;
//    }
//    PRINT_FUNCT("0x%02X", Byte);
//    TString_Print(&I2C_Str,"%02X ", Byte);
//    return 0;
//}
//
//int Read_I2C_N = 0;
//char Soft_I2C_Read(int More) {
//    PRINT_FUNCT("%d", More);
//    int N = ++Read_I2C_N;
//    if (More == 0)
//    {
//        Read_I2C_N = 0;
//        TString_Print(&I2C_Str, "R%03d ", N);
//    }
//    return N;
//}
//===============================================================================================================================
unsigned I2C1_Write(unsigned char slave_address, unsigned char* buf, unsigned long count, unsigned long END_mode)
{
    return 0;
}
void I2C1_Init_Advanced(unsigned long I2C_ClockSpeed, void* module)
{

}
void I2C1_Read(char slave_address, char* ptrdata, unsigned long count, unsigned long END_mode)
{

}

//void read_all() {}
//void send_all() {}
//void led_ind() {}

GPIO_TypeDef* GPIO_Get_TypeDef(char GPIOx_BASE)
{
    int Ind = (GPIOx_BASE >> 8) & 0x7;
    return &GPIOx[Ind];
}



#define Sleep(ms)
void delay_ms(int ms) {
    PRINT_FUNCT("%d", ms);
    Sleep(ms/10);
}
void delay_us(int us) { /*Sleep(us/100);*/ }
void vdelay_ms(int vms) { PRINT_FUNCT("%d", vms);  Sleep(vms/10); }

void GPIO_Config(void* Base, uint32_t Mask, uint32_t Func) {
    PRINT_FUNCT("%x,%x,%x", Base,  Mask,  Func);
    //GPIO_TypeDef* pIO = GPIO_Get_TypeDef(Base);
    //pIO-> = Mask;
    //pIO->Func = Func;
}
void GPIO_Digital_input(void* Base, uint32_t Mask) {
    PRINT_FUNCT("%x,%x", Base, Mask);
    //TGPIO* pIO = GPIO_Get_Dev(Base);
    //pIO->IN |= Mask;
}
void GPIO_Digital_output(void* Base, uint32_t Mask ) {
    PRINT_FUNCT("%x,%x", Base, Mask);
    //TGPIO* pIO = GPIO_Get_Dev(Base);
    //pIO->OUT |= Mask;
}


//uint32_t ADC1_Get_Sample(uint32_t Channel) 
//{ 
//    PRINT_FUNCT("%d", Channel); 
//    return Channel <<4; 
//}

//char Ow_Cn = 0;
//int Ow_Reset(void* Base, uint8_t pin) { Ow_Cn = 0; PRINT_FUNCT("%x,%x", Base, pin); return 0; }
//void Ow_Write(void* Base, uint8_t pin, uint8_t data) { PRINT_FUNCT("%x,%x,%x", Base, pin, data); }

//char Ow_Read(void* Base, uint8_t pin) { PRINT_FUNCT("%x,%x", Base, pin); return ++Ow_Cn; }

TUartConfig Uart1Config, Uart2Config, Uart3Config, Uart4Config, Uart5Config, Uart6Config, Uart7Config, Uart8Config;    //used for testing only
void UART_Init_Advanced(TUartConfig* pUC, int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE)
{
    pUC->BIT_DATA = BIT_DATA; pUC->bps = bps; pUC->PARITY = PARITY; pUC->STOPBIT = STOPBIT; pUC->pMODULE = pMODULE;
}

void UART1_Init() { PRINT_FUNC(); }
void UART1_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE) 
{
    UART_Init_Advanced(&Uart1Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps,  BIT_DATA,  PARITY,  STOPBIT);
}
void UART2_Init() { PRINT_FUNC(); }
void UART2_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE)
{
    UART_Init_Advanced(&Uart2Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}

void UART3_Init() { PRINT_FUNC(); }
void UART3_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE) 
{
    UART_Init_Advanced(&Uart3Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}
void UART4_Init() { PRINT_FUNC(); }
void UART4_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE) 
{
    UART_Init_Advanced(&Uart4Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}

void UART5_Init() { PRINT_FUNC(); }
void UART5_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE)
{
    UART_Init_Advanced(&Uart5Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}
void UART6_Init() { PRINT_FUNC(); }
void UART6_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE)
{
    UART_Init_Advanced(&Uart6Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}
void UART7_Init() { PRINT_FUNC(); }
void UART7_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE)
{
    UART_Init_Advanced(&Uart7Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}
void UART8_Init() { PRINT_FUNC(); }
void UART8_Init_Advanced(int bps, int BIT_DATA, int PARITY, int STOPBIT, void* pMODULE)
{
    UART_Init_Advanced(&Uart8Config, bps, BIT_DATA, PARITY, STOPBIT, pMODULE);
    PRINT_FUNCT("%d Hz,%d Bits, %d, %d sbit", bps, BIT_DATA, PARITY, STOPBIT);
}
//================================================================
char uart1_Buffer[255]; 
TString Uart1_Str = { uart1_Buffer , sizeof(uart1_Buffer), 0 };
void uart1_write(unsigned char X)
{
    TString_AddChar(&Uart1_Str, X);
}
void uart1_write_text(char* pStr) 
{
    PRINT_STRING("UART1", pStr, (int) strlen(pStr));
    if (!pStr)
        TString_Clear(&Uart1_Str);
    else
        TString_AddString(&Uart1_Str, pStr);

}
//===============================================================================================
#ifdef UART2_MYIR_STRING
char uart2_Buffer_[255];
TString Uart2_Str = { uart2_Buffer_ , sizeof(uart2_Buffer_), 0 };
void uart2_write(char X)
{
    //PRINT_FUNCT("0x%x = %c", X, X);
    
    //if (strlen(uart2_Buffer) == 254)
    //    return;
    //strncat(uart2_Buffer, &X, 1);
    TString_AddChar(&Uart2_Str, X);
}
//=================================================
void uart2_write_text(char* pStr) 
{
    PRINT_STRING("UART2", pStr, (int) strlen(pStr));
    if (!pStr)
        TString_Clear(&Uart2_Str);
    else
        TString_AddString(&Uart2_Str, pStr);
}

#endif
//===============================================================================================

char uart3_Buffer_[255];
TString Uart3_Str = { uart3_Buffer_ , sizeof(uart3_Buffer_), 0 };
void uart3_write(unsigned char X)
{
    TString_AddChar(&Uart3_Str, X);
}
//=================================================
void uart3_write_text(char* pStr)
{
    PRINT_STRING("UART3", pStr, (int) strlen(pStr));
    if (!pStr)
        TString_Clear(&Uart3_Str);
    else
        TString_AddString(&Uart3_Str, pStr);
}
//=================================================
//void uart2_write_short(int Short)
//{
//    char cnv_txt[5] = { 0 };
//    bytetohex(((char*)&Short)[1], cnv_txt);
//    bytetohex(((char*)&Short)[0], cnv_txt + 2);
//    uart2_write_text(cnv_txt);
//}

//================================================================
char uart4_Buffer_[512];
TString Uart4_Str = { uart4_Buffer_ , sizeof(uart4_Buffer_), 0 };
void uart4_write_text(char* pStr) 
{
    int Len = (int) strlen(pStr);
    PRINT_STRING("UART4", pStr, Len);
    if (!pStr || (Uart4_Str.Len+Len+1 > Uart4_Str.Size))
        TString_Clear(&Uart4_Str);
    else
        TString_AddString(&Uart4_Str, pStr);
}
//=================================================================================
void uart4_write(unsigned char X)
{
    PRINT_FUNCT("0x%x = %c", X, X);

    TString_AddChar(&Uart4_Str, X);
}
//================================================================
void uart5_write(unsigned char X) {}
void uart6_write(unsigned char X) {}
void uart7_write(unsigned char X) {}
void uart8_write(unsigned char X) {}

void uart5_write_text(char* pStr) {}
void uart6_write_text(char* pStr) {}
void uart7_write_text(char* pStr) {}
void uart8_write_text(char* pStr) {}
//================================================================
//unsigned int UART1_Read() {}
//unsigned int UART1_Data_Ready();
//--------------------------------------

// Function to convert a single hex character to its integer value
//int hexCharToInt(char ch) {
//    if (ch >= '0' && ch <= '9') {
//        return ch - '0';  // Convert '0' - '9' to 0 - 9
//    }
//    else if (ch >= 'A' && ch <= 'F') {
//        return ch - 'A' + 10;  // Convert 'A' - 'F' to 10 - 15
//    }
//    else if (ch >= 'a' && ch <= 'f') {
//        return ch - 'a' + 10;  // Convert 'a' - 'f' to 10 - 15
//    }
//    else {
//        return -1;  // Invalid character
//    }
//}
//
//// Function to convert two hex characters into a byte
//int hextobyte(char* Hex) {
//    if (!Hex) {
//        return -1;  // Invalid input format
//    }
//
//    int high = hexCharToInt(Hex[0]);
//    int low = hexCharToInt(Hex[1]);
//
//    if (high == -1 || low == -1) {
//        return -1;  // Invalid hex character
//    }
//
//    return (high << 4) | low;  // Combine the two nibbles to form a byte
//}

//=========================================================
//void bytetohex(unsigned char Byte, char* Hex) 
//{
//    const char HEX[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };
//  //
//    Hex[1] = HEX[(Byte & 0xF)];
//    Hex[0] = HEX[((Byte>>4) & 0xF)];
//    Hex[2] = 0;
// 
//}
////=========================================================
//void WordToHex(uint16_t Short, char* pHex)
//{
//    bytetohex(((unsigned char*)&Short)[1], pHex);
//    bytetohex(((unsigned char*)&Short)[0], pHex + 2);
//}
//==========================================================
int str_cut_left(char* Str, int CharNum) 
{
    int len = (int) strlen(Str);

    // If CharNum is greater than or equal to the string length, clear the string
    if (CharNum >= len) {
        Str[0] = '\0';  // Make the string empty
        return 0;
    }

    // Shift the string to the left by CharNum characters
    // Add the null-terminator to the end of the modified string
    for (int i = 0; i <= len - CharNum; i++) {
        Str[i] = Str[i + CharNum];
    }

    // Return the new length of the string
    return len - CharNum;
}


//========================================================
//char TxBuf[1000];  TFifo TxFifo;
//char RxBuf[1000];  TFifo RxFifo;

void System_Init(void)
{
    PRINT_FUNC();

    if (Config.IsBreakLoop && PLog.Enabled)   //If this recalled for testing
    {
        PRINT_TRACE("IsBreakLoop is ON!.");
        return;
    }



    HAL_Init();

    GShutDown = 1;  //No Graceful shutdown

    //Mock MPU I2C Data
    HAL_I2C_Mock_Data(NULL, 0);   //Set default I2C MPU6050 data

    //In windows we need to run this once, In order to solve the problem of flash data segment,
    Win_PtrToAdr32(FLASH_USER_DATA_ADDR);  

    //TFifo_Init(&TxFifo, TxBuf, 1000);
    //TFifo_Init(&RxFifo, RxBuf, 1000);
    //TTerm_Init(&Term, &TxFifo, &RxFifo);
    //Term_Init();
    //PRINT_FUNC();
}
//========================================================
void _Win_Loop_Test()
{
    //extern int ixt;
    //PRINT_FUNC();

    TIM6_CNT++;
    //if (TIM6_CNT == 1)
    //    PRINT_TRACE("Event1: %d", TIM6_CNT);

    if (TIM6_CNT == 1001)
        PRINT_TRACE("Event2: %d", TIM6_CNT);

    if ((TIM6_CNT & 0x03FF) == 0)
    {
        //DMA2_S2NDTR = 10;
        //PRINT_TRACE("New Event: 0x%X", TIM6_CNT);
    }

    Sleep(10);

    if (Config.IsBreakLoop)
        {
          //PLog.Screen.Level = LEVEL_TEST;
          PRINT_TRACE("Main Loop Break.");
          //ixt = 1;
	    }
}

void NVIC_SystemReset()
{
    //HW Reset
}

 void __disable_irq(void)
{
   // __ASM volatile ("cpsid i" : : : "memory");
}


 HAL_StatusTypeDef HAL_I2CEx_ConfigAnalogFilter(I2C_HandleTypeDef* hi2c, uint32_t AnalogFilter)
  {
     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }    
 HAL_StatusTypeDef HAL_I2CEx_ConfigDigitalFilter(I2C_HandleTypeDef* hi2c, uint32_t DigitalFilter)
 {
     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }

 //==========================================================================================

 HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef* hdma)
  {
     PRINT_WARN("DMA %d", hdma->Instance - DMA1_Sx);
     return HAL_OK;
 }  

 HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef* hdma)
   {
     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }  
 
 //==========================================================================================



 HAL_StatusTypeDef HAL_UART_Init(UART_HandleTypeDef* huart)
 {
     PRINT_FUNCT("COM%d = %ld", huart->Instance + 1 - USARTx, huart->Init.BaudRate);
     HAL_UART_MspInit(huart);

     huart->gState = HAL_UART_STATE_BUSY;

     /* Disable the peripheral */
     __HAL_UART_DISABLE(huart);

     /* Set the UART Communication parameters */
     //UART_SetConfig(huart);
     /*-------------------------- USART CR2 Configuration -----------------------*/
/* Configure the UART Stop Bits: Set STOP[13:12] bits
   according to huart->Init.StopBits value */
     MODIFY_REG(huart->Instance->CR2, USART_CR2_STOP, huart->Init.StopBits);

     /*-------------------------- USART CR1 Configuration -----------------------*/
     /* Configure the UART Word Length, Parity and mode:
        Set the M bits according to huart->Init.WordLength value
        Set PCE and PS bits according to huart->Init.Parity value
        Set TE and RE bits according to huart->Init.Mode value
        Set OVER8 bit according to huart->Init.OverSampling value */

     uint32_t tmpreg = (uint32_t)huart->Init.WordLength | huart->Init.Parity | huart->Init.Mode | huart->Init.OverSampling;
     MODIFY_REG(huart->Instance->CR1,
         (uint32_t)(USART_CR1_M | USART_CR1_PCE | USART_CR1_PS | USART_CR1_TE | USART_CR1_RE | USART_CR1_OVER8),
         tmpreg);



     /* In asynchronous mode, the following bits must be kept cleared:
        - LINEN and CLKEN bits in the USART_CR2 register,
        - SCEN, HDSEL and IREN  bits in the USART_CR3 register.*/
     CLEAR_BIT(huart->Instance->CR2, (USART_CR2_LINEN | USART_CR2_CLKEN));
     CLEAR_BIT(huart->Instance->CR3, (USART_CR3_SCEN | USART_CR3_HDSEL | USART_CR3_IREN));

     /* Enable the peripheral */
     __HAL_UART_ENABLE(huart);

     /* Initialize the UART state */
     huart->ErrorCode = HAL_UART_ERROR_NONE;
     huart->gState = HAL_UART_STATE_READY;
     huart->RxState = HAL_UART_STATE_READY;
     huart->RxEventType = HAL_UART_RXEVENT_TC;

     return HAL_OK;

 }

 HAL_StatusTypeDef HAL_UART_DeInit(UART_HandleTypeDef* huart)
 {
     huart->gState = HAL_UART_STATE_RESET;
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 }

 HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef* huart, const uint8_t* pData, uint16_t Size, uint32_t Timeout)
 {
     
     if (TERM_UART.huart == huart)
     {
         Screen_WriteFunc(pData, Size);
     }
     else
         PRINT_FUNCT("%d: %.*s", huart->Instance - USART1, Size, pData);

     return HAL_OK;
 }
 //HAL_StatusTypeDef HAL_UART_Receive(UART_HandleTypeDef* huart, uint8_t* pData, uint16_t Size, uint32_t Timeout);
 //HAL_StatusTypeDef HAL_UART_Transmit_IT(UART_HandleTypeDef* huart, const uint8_t* pData, uint16_t Size);
 //HAL_StatusTypeDef HAL_UART_Receive_IT(UART_HandleTypeDef* huart, uint8_t* pData, uint16_t Size);
 HAL_StatusTypeDef HAL_UART_Transmit_DMA(UART_HandleTypeDef* huart, const uint8_t* pData, uint16_t Size)
 {
     //PRINT_WARN("Not Implemented");
     /* Check that a Tx process is not already ongoing */
     if (huart->gState == HAL_UART_STATE_READY)
     {
         if ((pData == NULL) || (Size == 0U))
         {
             return HAL_ERROR;
         }

         huart->pTxBuffPtr = pData;
         huart->TxXferSize = Size;
         huart->TxXferCount = Size;

         huart->ErrorCode = HAL_UART_ERROR_NONE;
     }

     //If used in Terminal -- print to screen
     if (TERM_UART.huart == huart)
     {
         Screen_WriteFunc(pData, Size);
     }

     return HAL_OK;
 }

 HAL_StatusTypeDef HAL_UART_Receive_DMA(UART_HandleTypeDef* huart, uint8_t* pData, uint16_t Size)
 {
     huart->pRxBuffPtr = pData;
     huart->RxXferSize = Size;

     huart->ErrorCode = HAL_UART_ERROR_NONE;
     huart->RxState = HAL_UART_STATE_BUSY_RX;

     huart->hdmarx->Instance->NDTR = Size;

     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }   

 HAL_StatusTypeDef HAL_UART_AbortTransmit(UART_HandleTypeDef* huart)
 {
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 } 

 HAL_StatusTypeDef HAL_UART_DMAStop(UART_HandleTypeDef* huart)
 {
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 } 

 HAL_StatusTypeDef HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef* huart, uint8_t* pData, uint16_t Size)
 {
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 } 

 HAL_StatusTypeDef HAL_UART_AbortReceive(UART_HandleTypeDef* huart)
 {
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 }

 //void HAL_Delay(uint32_t Delay) {}

 //uint32_t HAL_GetTick(void) { static long Tick = 0;  /*PRINT_WARN("Not Implemented");*/  return Tick++; }

 TCAN_RxData Can1RxData = { 0 };
 TCAN_RxData Can2RxData = { 0 };
 TCAN_Data Can1Data = { 0 };
 TCAN_Data Can2Data = { 0 };

 HAL_StatusTypeDef HAL_CAN_Init(CAN_HandleTypeDef* hcan)
 {

     if (hcan->State == HAL_CAN_STATE_RESET)
     {
         /* Init the low level hardware: CLOCK, NVIC */
         HAL_CAN_MspInit(hcan);
     }

     /* Initialize the error code */
     hcan->ErrorCode = HAL_CAN_ERROR_NONE;

     /* Initialize the CAN state */
     hcan->State = HAL_CAN_STATE_READY;

     /* Return function status */
     return HAL_OK;
    
 }

 HAL_StatusTypeDef HAL_CAN_Start(CAN_HandleTypeDef* hcan) {
    
     /*if (hcan->State != HAL_CAN_STATE_READY)
     {
         return HAL_ERROR;
     }*/

     /* Change CAN peripheral state */
     hcan->State = HAL_CAN_STATE_LISTENING;
     return HAL_OK;
 }
 HAL_StatusTypeDef HAL_CAN_Stop(CAN_HandleTypeDef* hcan) {
     
     if (hcan->State != HAL_CAN_STATE_LISTENING)
     {
         /* Update error code */
         hcan->ErrorCode |= HAL_CAN_ERROR_NOT_STARTED;

         return HAL_ERROR;
     }

     /* Exit from sleep mode */
     CLEAR_BIT(hcan->Instance->MCR, CAN_MCR_SLEEP);

     /* Change CAN peripheral state */
     hcan->State = HAL_CAN_STATE_READY;

     /* Return function status */
     return HAL_OK;
 }

 uint32_t HAL_CAN_GetTxMailboxesFreeLevel(const CAN_HandleTypeDef* hcan)
 {
     TCAN_Data* pCanData = (hcan->Instance == CAN1) ? &Can1Data : &Can2Data;  //TODO: We may use hcan->Instance instead
	 return 3 - pCanData->TxMailbox;   //3 mailboxes total
 }

 HAL_StatusTypeDef HAL_CAN_GetRxMessage2(CAN_HandleTypeDef* hcan, uint32_t RxFifo,
     CAN_RxHeaderTypeDef* pHeader, uint8_t aData[]) {

     if(RxFifo != CAN_RX_FIFO0)
		 return HAL_ERROR;    //Only support FIFO0 for now

	 TCAN_RxData* pCanRxData = (hcan->Instance == CAN1) ? &Can1RxData : &Can2RxData;
     if (pCanRxData->Count <= 0)
		 return HAL_ERROR;     //No message in FIFO


	 pCanRxData->Count--;
	 *pHeader = pCanRxData->CanMes[pCanRxData->Count].Header;
	 memcpy(aData, pCanRxData->CanMes[pCanRxData->Count].aData, 8);
	 return HAL_OK;

 }


 /**
  * @brief  Get an CAN frame from the Rx FIFO zone into the message RAM.
  * @param  hcan pointer to an CAN_HandleTypeDef structure that contains
  *         the configuration information for the specified CAN.
  * @param  RxFifo Fifo number of the received message to be read.
  *         This parameter can be a value of @arg CAN_receive_FIFO_number.
  * @param  pHeader pointer to a CAN_RxHeaderTypeDef structure where the header
  *         of the Rx frame will be stored.
  * @param  aData array where the payload of the Rx frame will be stored.
  * @retval HAL status
  */
 HAL_StatusTypeDef HAL_CAN_GetRxMessage(CAN_HandleTypeDef* hcan, uint32_t RxFifo,
     CAN_RxHeaderTypeDef* pHeader, uint8_t aData[])
 {
     HAL_CAN_StateTypeDef state = hcan->State;

     assert_param(IS_CAN_RX_FIFO(RxFifo));

     if ((state == HAL_CAN_STATE_READY) ||
         (state == HAL_CAN_STATE_LISTENING))
     {
         /* Check the Rx FIFO */
         if (RxFifo == CAN_RX_FIFO0) /* Rx element is assigned to Rx FIFO 0 */
         {
             /* Check that the Rx FIFO 0 is not empty */
             if ((hcan->Instance->RF0R & CAN_RF0R_FMP0) == 0U)
             {
                 /* Update error code */
                 hcan->ErrorCode |= HAL_CAN_ERROR_PARAM;

                 return HAL_ERROR;
             }
         }
         else /* Rx element is assigned to Rx FIFO 1 */
         {
             /* Check that the Rx FIFO 1 is not empty */
             if ((hcan->Instance->RF1R & CAN_RF1R_FMP1) == 0U)
             {
                 /* Update error code */
                 hcan->ErrorCode |= HAL_CAN_ERROR_PARAM;

                 return HAL_ERROR;
             }
         }

         /* Get the header */
         pHeader->IDE = CAN_RI0R_IDE & hcan->Instance->sFIFOMailBox[RxFifo].RIR;
         if (pHeader->IDE == CAN_ID_STD)
         {
             pHeader->StdId = (CAN_RI0R_STID & hcan->Instance->sFIFOMailBox[RxFifo].RIR) >> CAN_TI0R_STID_Pos;
         }
         else
         {
             pHeader->ExtId = ((CAN_RI0R_EXID | CAN_RI0R_STID) &
                 hcan->Instance->sFIFOMailBox[RxFifo].RIR) >> CAN_RI0R_EXID_Pos;
         }
         pHeader->RTR = (CAN_RI0R_RTR & hcan->Instance->sFIFOMailBox[RxFifo].RIR);
         if (((CAN_RDT0R_DLC & hcan->Instance->sFIFOMailBox[RxFifo].RDTR) >> CAN_RDT0R_DLC_Pos) >= 8U)
         {
             /* Truncate DLC to 8 if received field is over range */
             pHeader->DLC = 8U;
         }
         else
         {
             pHeader->DLC = (CAN_RDT0R_DLC & hcan->Instance->sFIFOMailBox[RxFifo].RDTR) >> CAN_RDT0R_DLC_Pos;
         }
         pHeader->FilterMatchIndex = (CAN_RDT0R_FMI & hcan->Instance->sFIFOMailBox[RxFifo].RDTR) >> CAN_RDT0R_FMI_Pos;
         pHeader->Timestamp = (CAN_RDT0R_TIME & hcan->Instance->sFIFOMailBox[RxFifo].RDTR) >> CAN_RDT0R_TIME_Pos;

         /* Get the data */
         aData[0] = (uint8_t)((CAN_RDL0R_DATA0 & hcan->Instance->sFIFOMailBox[RxFifo].RDLR) >> CAN_RDL0R_DATA0_Pos);
         aData[1] = (uint8_t)((CAN_RDL0R_DATA1 & hcan->Instance->sFIFOMailBox[RxFifo].RDLR) >> CAN_RDL0R_DATA1_Pos);
         aData[2] = (uint8_t)((CAN_RDL0R_DATA2 & hcan->Instance->sFIFOMailBox[RxFifo].RDLR) >> CAN_RDL0R_DATA2_Pos);
         aData[3] = (uint8_t)((CAN_RDL0R_DATA3 & hcan->Instance->sFIFOMailBox[RxFifo].RDLR) >> CAN_RDL0R_DATA3_Pos);
         aData[4] = (uint8_t)((CAN_RDH0R_DATA4 & hcan->Instance->sFIFOMailBox[RxFifo].RDHR) >> CAN_RDH0R_DATA4_Pos);
         aData[5] = (uint8_t)((CAN_RDH0R_DATA5 & hcan->Instance->sFIFOMailBox[RxFifo].RDHR) >> CAN_RDH0R_DATA5_Pos);
         aData[6] = (uint8_t)((CAN_RDH0R_DATA6 & hcan->Instance->sFIFOMailBox[RxFifo].RDHR) >> CAN_RDH0R_DATA6_Pos);
         aData[7] = (uint8_t)((CAN_RDH0R_DATA7 & hcan->Instance->sFIFOMailBox[RxFifo].RDHR) >> CAN_RDH0R_DATA7_Pos);

         /* Release the FIFO */
         if (RxFifo == CAN_RX_FIFO0) /* Rx element is assigned to Rx FIFO 0 */
         {
             /* Release RX FIFO 0 */
             SET_BIT(hcan->Instance->RF0R, CAN_RF0R_RFOM0);
         }
         else /* Rx element is assigned to Rx FIFO 1 */
         {
             /* Release RX FIFO 1 */
             SET_BIT(hcan->Instance->RF1R, CAN_RF1R_RFOM1);
         }

         /* Return function status */
         return HAL_OK;
     }
     else
     {
         /* Update error code */
         hcan->ErrorCode |= HAL_CAN_ERROR_NOT_INITIALIZED;

         return HAL_ERROR;
     }
 }

 HAL_StatusTypeDef HAL_CAN_DeactivateNotification(CAN_HandleTypeDef* hcan, uint32_t InactiveITs)
 {
     //PRINT_WARN("Not Implemented");
	 return HAL_OK;
 }


 uint32_t HAL_CAN_GetRxFifoFillLevel(const CAN_HandleTypeDef* hcan, uint32_t RxFifo) {
     TCAN_RxData* pCanRxData = (hcan->Instance == CAN1) ? &Can1RxData : &Can2RxData;
     return pCanRxData->Count;
 }

 //void  HAL_GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_Init) {
 //    PRINT_WARN("Not Implemented");
 //    
 //}

 void HAL_GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_Init)
 {
     #define GPIO_NUMBER           16U

     uint32_t position;
     uint32_t ioposition = 0x00U;
     uint32_t iocurrent = 0x00U;
     uint32_t temp = 0x00U;

     /* Check the parameters */
     assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
     assert_param(IS_GPIO_PIN(GPIO_Init->Pin));
     assert_param(IS_GPIO_MODE(GPIO_Init->Mode));

     /* Configure the port pins */
     for (position = 0U; position < GPIO_NUMBER; position++)
     {
         /* Get the IO position */
         ioposition = 0x01U << position;
         /* Get the current IO position */
         iocurrent = (uint32_t)(GPIO_Init->Pin) & ioposition;

         if (iocurrent == ioposition)
         {
             /*--------------------- GPIO Mode Configuration ------------------------*/
             /* In case of Output or Alternate function mode selection */
             if (((GPIO_Init->Mode & GPIO_MODE) == MODE_OUTPUT) || \
                 (GPIO_Init->Mode & GPIO_MODE) == MODE_AF)
             {
                 /* Check the Speed parameter */
                 assert_param(IS_GPIO_SPEED(GPIO_Init->Speed));
                 /* Configure the IO Speed */
                 temp = GPIOx->OSPEEDR;
                 temp &= ~(GPIO_OSPEEDER_OSPEEDR0 << (position * 2U));
                 temp |= (GPIO_Init->Speed << (position * 2U));
                 GPIOx->OSPEEDR = temp;

                 /* Configure the IO Output Type */
                 temp = GPIOx->OTYPER;
                 temp &= ~(GPIO_OTYPER_OT_0 << position);
                 temp |= (((GPIO_Init->Mode & OUTPUT_TYPE) >> OUTPUT_TYPE_Pos) << position);
                 GPIOx->OTYPER = temp;
             }

             if ((GPIO_Init->Mode & GPIO_MODE) != MODE_ANALOG)
             {
                 /* Check the parameters */
                 assert_param(IS_GPIO_PULL(GPIO_Init->Pull));

                 /* Activate the Pull-up or Pull down resistor for the current IO */
                 temp = GPIOx->PUPDR;
                 temp &= ~(GPIO_PUPDR_PUPDR0 << (position * 2U));
                 temp |= ((GPIO_Init->Pull) << (position * 2U));
                 GPIOx->PUPDR = temp;
             }

             /* In case of Alternate function mode selection */
             if ((GPIO_Init->Mode & GPIO_MODE) == MODE_AF)
             {
                 /* Check the Alternate function parameter */
                 assert_param(IS_GPIO_AF(GPIO_Init->Alternate));
                 /* Configure Alternate function mapped with the current IO */
                 temp = GPIOx->AFR[position >> 3U];
                 temp &= ~(0xFU << ((uint32_t)(position & 0x07U) * 4U));
                 temp |= ((uint32_t)(GPIO_Init->Alternate) << (((uint32_t)position & 0x07U) * 4U));
                 GPIOx->AFR[position >> 3U] = temp;
             }

             /* Configure IO Direction mode (Input, Output, Alternate or Analog) */
             temp = GPIOx->MODER;
             temp &= ~(GPIO_MODER_MODER0 << (position * 2U));
             temp |= ((GPIO_Init->Mode & GPIO_MODE) << (position * 2U));
             GPIOx->MODER = temp;

             /*--------------------- EXTI Mode Configuration ------------------------*/
             /* Configure the External Interrupt or event for the current IO */
             //if ((GPIO_Init->Mode & EXTI_MODE) != 0x00U)
             //{
             //    /* Enable SYSCFG Clock */
             //    __HAL_RCC_SYSCFG_CLK_ENABLE();

             //    temp = SYSCFG->EXTICR[position >> 2U];
             //    temp &= ~(0x0FU << (4U * (position & 0x03U)));
             //    temp |= ((uint32_t)(GPIO_GET_INDEX(GPIOx)) << (4U * (position & 0x03U)));
             //    SYSCFG->EXTICR[position >> 2U] = temp;

             //    /* Clear Rising Falling edge configuration */
             //    temp = EXTI->RTSR;
             //    temp &= ~((uint32_t)iocurrent);
             //    if ((GPIO_Init->Mode & TRIGGER_RISING) != 0x00U)
             //    {
             //        temp |= iocurrent;
             //    }
             //    EXTI->RTSR = temp;

             //    temp = EXTI->FTSR;
             //    temp &= ~((uint32_t)iocurrent);
             //    if ((GPIO_Init->Mode & TRIGGER_FALLING) != 0x00U)
             //    {
             //        temp |= iocurrent;
             //    }
             //    EXTI->FTSR = temp;

             //    temp = EXTI->EMR;
             //    temp &= ~((uint32_t)iocurrent);
             //    if ((GPIO_Init->Mode & EXTI_EVT) != 0x00U)
             //    {
             //        temp |= iocurrent;
             //    }
             //    EXTI->EMR = temp;

             //    /* Clear EXTI line configuration */
             //    temp = EXTI->IMR;
             //    temp &= ~((uint32_t)iocurrent);
             //    if ((GPIO_Init->Mode & EXTI_IT) != 0x00U)
             //    {
             //        temp |= iocurrent;
             //    }
             //    EXTI->IMR = temp;
             //}
         }
     }
 }

 GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
 {
     GPIO_PinState bitstatus;

     /* Check the parameters */
     assert_param(IS_GPIO_PIN(GPIO_Pin));

     if ((GPIOx->IDR & GPIO_Pin) != (uint32_t)GPIO_PIN_RESET)
     {
         bitstatus = GPIO_PIN_SET;
     }
     else
     {
         bitstatus = GPIO_PIN_RESET;
     }
     return bitstatus;
 }


 void HAL_GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
 {
     if (PinState != GPIO_PIN_RESET)
     {
         GPIOx->BSRR = GPIO_Pin;
     }
     else
     {
         GPIOx->BSRR = (uint32_t)GPIO_Pin << 16U;
     }
 }
 
 void HAL_GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
 {
     uint32_t odr;

     /* Check the parameters */
     assert_param(IS_GPIO_PIN(GPIO_Pin));

     /* get current Output Data Register value */
     odr = GPIOx->ODR;

     /* Set selected pins that were at low level, and reset ones that were high */
     GPIOx->BSRR = ((odr & GPIO_Pin) << GPIO_NUMBER) | (~odr & GPIO_Pin);
 }
 
 void  HAL_GPIO_DeInit(GPIO_TypeDef* GPIOx, uint32_t GPIO_Pin)
 {
     PRINT_WARN("Not Implemented");
 }


 //======================================================================================
 char I2C_In[32];
 TString I2C_InStr = { I2C_In , 32};
 char I2C_B[500];
 TString I2C_Str = { 0 };
 char I2C_IsStarted = 0;

 HAL_StatusTypeDef HAL_I2C_Init(I2C_HandleTypeDef* hi2c)
{
     TString_Init(&I2C_Str, I2C_B, sizeof(I2C_B), 0);
     TString_Clear(&I2C_Str);
     I2C_IsStarted = 1;
     return HAL_OK;
 }

 HAL_StatusTypeDef HAL_I2C_Mem_Write(I2C_HandleTypeDef* hi2c, uint16_t DevAddress, uint16_t MemAddress, uint16_t MemAddSize, uint8_t* pData, uint16_t Size, uint32_t Timeout)
{
     //PRINT_WARN("Not Implemented");
     if (!I2C_IsStarted)
     {
         PRINT_FAIL("I2C Port Not init");
         return 1;
     }

     PRINT_FUNCT("0x%02X", pData[0]);
     TString_Clear(&I2C_Str);
     TString_Print(&I2C_Str, "W %04X-%04X[%d]: ", DevAddress,  MemAddress,  MemAddSize);
     for (uint16_t i = 0; i < Size; i++)
     {
         TString_Print(&I2C_Str, "%02X ", pData[i]);
     }
     return 0;
 } 

 

 HAL_StatusTypeDef HAL_I2C_Mem_Read(I2C_HandleTypeDef* hi2c, uint16_t DevAddress, uint16_t MemAddress, uint16_t MemAddSize, uint8_t* pData, uint16_t Size, uint32_t Timeout)
{
     //TString_Print(&I2C_Str, "R %04X-%04X[%d]: ", DevAddress, MemAddress, MemAddSize);
     TBuffer Buffer = { 0 };
     TBuffer_ReadInit(&Buffer, I2C_InStr.Str, I2C_InStr.Len);
     int Err = TBuffer_Read(&Buffer, pData, Size);
     int16_t* pW = pData; // = { 0x00, 10,0x00, 20,0x10, 30,0x2F, 0x70,0x00, 40,0x00, 50,0x00, 60 };
     for (size_t i = 0; i < 7; i++)
     {
         //pW[i] = 0;
         pW[i] = HTONS(HTONS(pW[i]) + ((rand() % 40)&0xFF));
     }
     return Err;
 }

 //Ax=1172 Ay=-252 Az=12144 | Gx=-413 Gy=-38 Gz=171 | T=1790
 //Ax = 1264 Ay = -244 Az = 12076 | Gx = -406 Gy = -42 Gz = 192 | T = 1776
 uint16_t MData[] = { HTONS(100) , HTONS(200) , HTONS(3333), HTONS(1790), HTONS(400) , HTONS(500) ,HTONS(600)  };
 uint16_t MOCK_RDATA0[] = { HTONS(1172) , HTONS(-252) , HTONS(12144), HTONS(1790) , HTONS(-413) ,HTONS(-38) ,HTONS(171) };
 uint16_t MOCK_RDATA[] = { HTONS(1264) , HTONS(-244) , HTONS(12076), HTONS(1776) , HTONS(-406) ,HTONS(-42) ,HTONS(192)  };
 void HAL_I2C_Mock_Data(uint8_t* pData, uint16_t Size)
 {
     //uint16_t RData[7]; // = { 0x00, 10,0x00, 20,0x10, 30,0x2F, 0x70,0x00, 40,0x00, 50,0x00, 60 };
     //for (size_t i = 0; i < 7; i++)
     //{
     //    RData[i] = HTONS(HTONS(MData[i]) + (50l - (rand() % 100)));
     //}

     TString_Clear(&I2C_InStr);
     if(pData)
        TString_AddBuf(&I2C_InStr, pData, Size);
     else
        TString_AddBuf(&I2C_InStr, MData, 14);

     //TString_Print(&I2C_Str, "R %04X-%04X[%d]: ", DevAddress, MemAddress, MemAddSize);
     //TBuffer Buffer = { 0 };
     //TBuffer_ReadInit(&Buffer, I2C_InStr.Str, I2C_InStr.Len);
     //int Err = TBuffer_Read(&Buffer, pData, Size);
     //return Err;
 }


 //======================================================================================
 HAL_StatusTypeDef HAL_Init(void)
{
     PRINT_INFO("Initialize HAL");
     HAL_InitTick(1); //Initialize the HAL tick for timing functions
     return HAL_OK;
 }
 //======================================================================================
 HAL_StatusTypeDef HAL_TIM_Base_Init(TIM_HandleTypeDef* htim)
{
     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }

 HAL_StatusTypeDef HAL_TIM_Base_Start(TIM_HandleTypeDef* htim)
{
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 }

 HAL_StatusTypeDef HAL_TIM_Base_Start_IT(TIM_HandleTypeDef* htim)
{
     PRINT_WARN("Not Implemented");
     return HAL_ERROR;
 }

 HAL_StatusTypeDef HAL_TIM_SlaveConfigSynchro(TIM_HandleTypeDef* htim, const TIM_SlaveConfigTypeDef* sSlaveConfig)
{
     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }

HAL_StatusTypeDef HAL_TIMEx_MasterConfigSynchronization(TIM_HandleTypeDef* htim,
    const TIM_MasterConfigTypeDef* sMasterConfig)
{
     PRINT_WARN("Not Implemented");
     return HAL_OK;
 }

//======================================================================================

HAL_StatusTypeDef HAL_RCC_OscConfig(RCC_OscInitTypeDef* RCC_OscInitStruct)
{
    PRINT_WARN("OSC Clock Configure");
    return HAL_OK;
}



uint32_t HAL_RCC_GetPCLK1Freq(void) { return 16000000; }

HAL_StatusTypeDef HAL_RCC_ClockConfig(RCC_ClkInitTypeDef* RCC_ClkInitStruct, uint32_t FLatency)
{
    PRINT_WARN("Configure Clock");
    return HAL_OK;
}
//======================================================================================
void HAL_NVIC_GetPriority(IRQn_Type IRQn, uint32_t PriorityGroup, uint32_t* pPreemptPriority, uint32_t* pSubPriority)
{
    PRINT_WARN("Not Implemented");
}

void HAL_NVIC_SetPriority(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority)
{
    //PRINT_INFO("IRQ %d = %d.%d", IRQn, PreemptPriority, SubPriority);
}

void HAL_NVIC_EnableIRQ(IRQn_Type IRQn)
{
    PRINT_INFO("IRQ: %d", IRQn);
}


void HAL_NVIC_DisableIRQ(IRQn_Type IRQn)
{
    PRINT_WARN("Not Implemented");
}
//======================================================================================
HAL_CAN_StateTypeDef HAL_CAN_GetState(const CAN_HandleTypeDef* hcan) {
     PRINT_WARN("Not Implemented");
     return HAL_CAN_STATE_ERROR;
 }

 uint32_t HAL_CAN_GetError(const CAN_HandleTypeDef* hcan) {
     PRINT_WARN("Not Implemented");
     return HAL_CAN_ERROR_NOT_READY;
 }

 HAL_StatusTypeDef HAL_CAN_DeInit(CAN_HandleTypeDef* hcan) {

     /* Reset the CAN ErrorCode */
     hcan->ErrorCode = HAL_CAN_ERROR_NONE;

     /* Change CAN state */
     hcan->State = HAL_CAN_STATE_RESET;

     /* Return function status */
     return HAL_OK;
 }

 HAL_StatusTypeDef HAL_CAN_ConfigFilter(CAN_HandleTypeDef* hcan, const CAN_FilterTypeDef* sFilterConfig)
 {
     
     //Filter has been set

     /* Return function status */
     return HAL_OK;

 }

 //=============================================


 HAL_StatusTypeDef HAL_CAN_AddTxMessage(CAN_HandleTypeDef* hcan, const CAN_TxHeaderTypeDef* pHeader,
	 const uint8_t aData[], uint32_t* pTxMailbox) {

	 TCAN_Data* CanData = (hcan->Instance == CAN1) ? &Can1Data : (hcan->Instance == CAN2) ? &Can2Data : NULL;
	 if (CanData == NULL)
	 {
		 PRINT_FAIL("Unknown CANBus interface");
		 return HAL_ERROR;
	 }

	 if (CanData->TxMailbox > 2) CanData->TxMailbox = 0;
	 memcpy(CanData->CanMes[CanData->TxMailbox].aData, aData, 8);
	 memcpy(&CanData->CanMes[CanData->TxMailbox].Header, pHeader, sizeof(CAN_TxHeaderTypeDef));
	 *pTxMailbox = CanData->TxMailbox++;
	 return HAL_OK;
 }
 //==========================================================================================
 //Get the last message in Tx mailbox (the one that was just sent)
 struct TCAN_Mes* HAL_CAN_GetLastTxMessage(CAN_HandleTypeDef* hcan) 
 {

	 TCAN_Data* CanData = (hcan->Instance == CAN1) ? &Can1Data : (hcan->Instance == CAN2) ? &Can2Data : NULL;
	 if (CanData == NULL)
	 {
		 PRINT_FAIL("Unknown CANBus interface");
		 return NULL;
	 }

     int TxMailbox = (CanData->TxMailbox == 0) ? 2 : CanData->TxMailbox - 1;
	 return &CanData->CanMes[TxMailbox];
 }

 HAL_StatusTypeDef HAL_CAN_ActivateNotification(CAN_HandleTypeDef* hcan, uint32_t ActiveITs)
 {
     
     return HAL_OK;
 }
 ////==========================================================
 void ADC_Set_Input_Channel(int Chan) { PRINT_FUNCT("%d", Chan); }
 void ADC1_Init() { PRINT_FUNC(); }

 HAL_StatusTypeDef HAL_ADC_Init(ADC_HandleTypeDef* hadc)
 {
     PRINT_WARN("Setting ADC");
     return HAL_OK;
 }

 HAL_StatusTypeDef HAL_ADC_ConfigChannel(ADC_HandleTypeDef* hadc, ADC_ChannelConfTypeDef* sConfig)
 {
     PRINT_FUNCT("%d,%d,%d", sConfig->Rank, sConfig->Channel,  sConfig->SamplingTime);
     return HAL_OK;
 }
 HAL_StatusTypeDef HAL_ADC_Start(ADC_HandleTypeDef* hadc)
 {
     //PRINT_WARN("Start");
     return HAL_OK;
 }
 HAL_StatusTypeDef HAL_ADC_Stop(ADC_HandleTypeDef* hadc)
 {
     //PRINT_WARN("Stop");
     return HAL_OK;
 }
 HAL_StatusTypeDef HAL_ADC_PollForConversion(ADC_HandleTypeDef* hadc, uint32_t Timeout)
 {
     //PRINT_WARN("Convert");
     return HAL_OK;
 }

 ////=======================  FLASH ===================================
 
 FLASH_TypeDef FLASH[1];
 void FLASH_Erase_Sector(uint32_t Sector, uint8_t VoltageRange)
 {
     PRINT_WARN("Not implemented");
     return;
 }
 
 struct {
     uint16_t Ch[16];
     int ChNum;
 }ADC1_Data = { {10,20,30,40,50,60,70,80,90,100,110,120,130,140,150,160}, 0  };
  uint32_t HAL_ADC_GetValue(ADC_HandleTypeDef* hadc)
  {
      uint32_t Value = ADC1_Data.Ch[ADC1_Data.ChNum++ & 0xF];
     return Value;
  }
 /* Program operation functions  ***********************************************/
 HAL_StatusTypeDef HAL_FLASH_Program(uint32_t TypeProgram, uint32_t Address, uint64_t Data)
 {
     PRINT_WARN("Not implemented");
     return HAL_ERROR;
 }
 HAL_StatusTypeDef HAL_FLASH_Unlock(void)
 {
     PRINT_WARN("Not implemented");
     return HAL_OK;
 }
 HAL_StatusTypeDef HAL_FLASH_Lock(void)
 {
     PRINT_WARN("Not implemented");
     return HAL_ERROR;
 }
////==========================================================

 int Board_F429_Check() { return 1; }
 void Board_F429_Blink(){}

////==========================================================


 void Delay_us(uint32_t us)
 { }

//#ifdef _CONSOLE //needed for testing
////==========================================================
////To get static buffer for testing
//char* GetStatic_Ptr(unsigned char Uart_Buf_Num)
//{
//    char* ST[6] = { Uart1_Rx, Uart2_Rx, Uart3_Rx, Uart4_Rx, Uart1_Tx, Uart3_Tx };
//    char* Ptr = (Uart_Buf_Num > 5) ? Uart2_Rx : ST[Uart_Buf_Num];
//    return Ptr;
//}
//void Read_StaticPtr(unsigned char Uart_Buf_Num, char* Buf, int Size)
//{
//    char* Ptr = GetStatic_Ptr(Uart_Buf_Num);
//    Size = (Size > 0) ? Size : strlen(Ptr);
//    memcpy(Buf, Ptr, Size);
//}
//
//void WriteTo_StaticPtr(unsigned char Uart_Buf_Num, char* Buf, int Size)
//{
//    char* Ptr = GetStatic_Ptr(Uart_Buf_Num);
//    Size = (Size > 0) ? Size : strlen(Buf);
//    memcpy(Ptr, Buf, Size);
//}


#endif   //0

