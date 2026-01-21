/*
 * @Author: Caibinbin
 * @Date: 2026-01-19 11:52:04
 * @LastEditTime: 2026-01-19 13:42:18
 * @FilePath: \压电读出电路\User\main.c
 */
#include "MLX90393.h"
#include "Delay.h"
#include "SensorManager.h"
#include "Serial.h"
#include "ADC.h"

// 定义需要读取的轴
uint8_t flags = MLX90393_FLAG_X | MLX90393_FLAG_Y | MLX90393_FLAG_Z;

// 标定函数标志位
uint8_t calibrationFlag = 0;
void SensorManager_start()
{
	// 初始化传感器管理器
    SensorManager_Init(flags);
    
    // 添加传感器1
    SensorManager_AddSensor(
        0x0c,       // 地址
        0, 0,       // A1, A0
        -1,         // DRDY_pin (未使用)
        0,          // I2C ID
        0.00002f, 0.00002f, 0.00002f,  // kx, ky, kz
        20.0f, 20.0f, 50.0f,        // 死区阈值
        0.5f,        // 平滑系数
        0.00005
    );
    // 添加传感器2（参考传感器）
    SensorManager_AddSensor(
        0x0c,       // 地址
        0, 0,       // A1, A0
        -1,         // DRDY_pin (未使用)
        1,          // I2C ID
        0.0002f, 0.0002f, 0.0001f,  // kx, ky, kz
        20.0f, 20.0f, 25.0f,        // 死区阈值
        0.3f,        // 平滑系数
        0.05
    );
    // 添加传感器3（参考传感器）
    SensorManager_AddSensor(
        0x0c,       // 地址
        0, 0,       // A1, A0
        -1,         // DRDY_pin (未使用)
        2,          // I2C ID
        0.0002f, 0.0002f, 0.0001f,  // kx, ky, kz
        20.0f, 20.0f, 25.0f,        // 死区阈值
        0.3f,        // 平滑系数
        0.005
    );
    // 标定所有传感器（采集3个样本）
   // SensorManager_CalibrateAll(10);
}
int main(void)
{

    SensorManager_start();
    MyADC_Init();  // 初始化ADC

    // 主循环
    while(1)
    {        
        // 延时
        Delay_ms(10);
        
        // 读取并打印ADC电压值
        float voltage = ADC_GetVoltage();
        Serial_Printf("ADC Voltage: %.3f\n", voltage);
    }
}
