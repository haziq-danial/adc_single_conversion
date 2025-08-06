#include "global.h"

int main(void) {
  volatile uint32_t delay;
  volatile uint64_t LED_timeout, sw_timeout;
  uint8_t toggle = 0;
  uint8_t sw, byte, byte_num;
  char str[20];

  #define AVE_NUM       4
  uint16_t ADC_write = 0;
  uint16_t ADC_value[AVE_NUM] = {0};
  uint32_t ADC_sum  = 0;
  uint8_t i;

  SYS_Error_Check(SYS_Init());
  // sprintf(str, "Hello World\n");
  // SYS_Error_Check(USART_Write_String(str, strlen(str)));

  LED_timeout = SYS_TICK + 1000;
  sw_timeout = SYS_TICK + 20;

  for (;;) {
    SYS_Error_Check(USART_Process());
    if (SYS_TICK > LED_timeout) {
      LED_timeout = SYS_TICK + 1000;

      if (toggle) {
        SYS_Error_Check(GPIO_Write(LED_DEBUG_PIN, GPIO_LOW));
        toggle = 0;
      } else {
        SYS_Error_Check(GPIO_Write(LED_DEBUG_PIN, GPIO_HIGH));
        toggle = 1;
      }

      // for(i = AVE_NUM - 1; i > 0; i--){ 
      //   ADC_value[i] = ADC_value[i - 1];
      // }
      // SYS_Error_Check(ADC_Read_Single(POT_PIN, &ADC_value[0]));

      // ADC_sum = 0;

      // for (i = 0; i < AVE_NUM; i++) {
      //   ADC_sum += ADC_value[i];
      // }

      ADC_sum -= ADC_value[ADC_write];
      SYS_Error_Check(ADC_Read_Single(POT_PIN, &ADC_value[ADC_write]));
      ADC_sum = ADC_value[ADC_write];
      ADC_write = (ADC_write + 1) & (AVE_NUM - 1);
      sprintf(str, "ADC {ave} = %u\n", ADC_sum / AVE_NUM);
      SYS_Error_Check(USART_Write_String(str, strlen(str)));

      // sprintf(str, "SYS TICK = %lu\n", SYS_TICK);
      // SYS_Error_Check(USART_Write_String(str, strlen(str)));

      // SYS_Error_Check(ADC_Read_Single(POT_PIN, &ADC_value));
      // sprintf(str, "ADC = %u\n", ADC_value);
      // SYS_Error_Check(USART_Write_String(str, strlen(str)));
    }

    // if (SYS_TICK > sw_timeout) {
    //   sw_timeout = SYS_TICK + 20;

    //   SYS_Error_Check(GPIO_Read(SW1_PIN, &sw));

    //   if(sw == GPIO_HIGH) SYS_Error_Check(GPIO_Write(LED_GREEN_PIN, GPIO_HIGH));
    //   else SYS_Error_Check(GPIO_Write(LED_GREEN_PIN, GPIO_LOW));

    // }
    
    SYS_Error_Check(USART_Read(&byte_num, &byte));
    if(byte_num > 0) {
      SYS_Error_Check(USART_Write(byte));
    }
  }
}