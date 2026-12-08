
#include "mgc3130.h"
#include "main.h"
extern I2C_HandleTypeDef hi2c1;




void MCLR_set(void)//主复位
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);  // 输出低电平
	HAL_Delay(200);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);  // 输出高电平

}

void DisableTouchDetection(void)//禁止触摸检测
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2, 0x97, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}


void DisableApproachDetection(void)//禁用接近检测
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2,  0x97, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}


void DisableAirWheel(void)//禁用滚轮功能
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2,  0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}

void DisableGestures(void)//禁用手势识别
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2 ,  0x85, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}

void EnableGestures(void)//启用手势检测
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2 ,  0x85, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}

void EnableDataOutput(void)//启用数据输出
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2 ,  0xA0, 0x00, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}

void LockDataOutput(void)//锁定数据输出格式
{
	uint8_t sendbuffer[16]={0x10, 0x00, 0x00, 0xA2 , 0xA1, 0x00, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF};
	HAL_I2C_Master_Transmit(&hi2c1, 0x84, sendbuffer,16, 500);
}


void EIO0_set(void)//配置eio0
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};


	__HAL_RCC_GPIOA_CLK_ENABLE();

	// 配置引脚为浮空输入
	GPIO_InitStruct.Pin = GPIO_PIN_3;          // 选择引脚
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;    // 输入模式
	GPIO_InitStruct.Pull = GPIO_NOPULL;        // 无上拉无下拉 → 浮空
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // 输入模式下此参数无效，但需填写
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}


int EIO0_output(void)//检测eio0电平，若低改为开漏输出低电平
{
	if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == GPIO_PIN_RESET)
	{

		GPIO_InitTypeDef GPIO_InitStruct = {0};

		    /* 启用 GPIOF 时钟 */
		    __HAL_RCC_GPIOA_CLK_ENABLE();

		    /* 配置 PF5 为开漏输出低电平 */
		    GPIO_InitStruct.Pin = GPIO_PIN_3;
		    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;      // 开漏输出模式
		    GPIO_InitStruct.Pull = GPIO_NOPULL;              // 无上下拉（外部已有上拉电阻）
		    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;     // 低速（降低功耗和噪声）
		    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

		    /* 初始状态设置为低电平 */
		    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
		    return 1 ;
	}
	else
		{
		return 0;
		}
}





































