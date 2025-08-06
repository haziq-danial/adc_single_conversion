#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

#define ADC_ERROR_BASE         0x00003000
#define ADC_SUCCESS            0
#define ADC_ERROR_RANGE        (ADC_ERROR_BASE + 1) //0x00003001
#define ADC_ERROR_VALUE        (ADC_ERROR_BASE + 2) //0x00003002

#define ADC_MIN                0
#define ADC_MAX                1023
#define ADC_CHANNEL_MAX        5
#define ADC_CHANNEL_MIN        0       


extern int32_t ADC_Init(void);
extern int32_t ADC_Read_Single(uint8_t ch, uint16_t* value);

#ifdef __cplusplus
}
#endif

#endif