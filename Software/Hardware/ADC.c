#include "stm32f10x.h"                  // Device header
#include "ADC.h"

/**
  * 函    数：ADC初始化
  * 参    数：无
  * 返 回 值：无
  */
void MyADC_Init(void)
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);	//开启ADC1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//开启GPIOA的时钟

	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;				//模拟输入模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;					//PA0引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);						//将PA0引脚初始化为模拟输入

	/*ADC初始化*/
	ADC_InitTypeDef ADC_InitStructure;											//定义结构体变量
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;							//模式，选择独立模式
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;						//数据对齐，选择右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;			//外部触发，使用软件触发，不需要外部触发
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;							//连续转换，失能，每转换一次后停止
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;								//扫描模式，失能，只转换一个通道
	ADC_InitStructure.ADC_NbrOfChannel = 1;										//通道数，1个
	ADC_Init(ADC1, &ADC_InitStructure);											//将结构体变量交给ADC_Init，配置ADC1

	/*配置规则组通道*/
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);	//配置规则组通道，PA0，采样时间55.5周期

	/*ADC校准*/
	ADC_Cmd(ADC1, ENABLE);														//使能ADC1
	ADC_ResetCalibration(ADC1);													//复位校准
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);							//等待复位校准完成
	ADC_StartCalibration(ADC1);													//开始校准
	while (ADC_GetCalibrationStatus(ADC1) == SET);								//等待校准完成
}

/**
  * 函    数：ADC获取转换值
  * 参    数：无
  * 返 回 值：转换结果，范围：0~4095
  */
uint16_t ADC_GetValue(void)
{
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);							//软件触发ADC开始转换
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);			//等待转换完成
	return ADC_GetConversionValue(ADC1);								//返回转换结果
}

/**
  * 函    数：ADC获取电压值
  * 参    数：无
  * 返 回 值：电压值，单位：V，范围：0.0~3.3
  */
float ADC_GetVoltage(void)
{
	uint16_t value = ADC_GetValue();									//获取ADC转换值
	return (float)value / 4095.0f * 3.3f;								//将转换值转换为电压值
}

