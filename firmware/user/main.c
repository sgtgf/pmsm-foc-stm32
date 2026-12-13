#include "main.h"
#include "UpperComputer.h"
#include "USART2.h"

static __IO uint32_t uwTimingDelay;

int main(void)
{
  // 初始化
  Usart2_config();
	USART_ConfigInterrupt();
	
  hard_init();
  OLED_Init();    
  drv8301_init(); 
  pc_communication_init();
  foc_algorithm_initialize();
  if(get_offset_flag==0)
  {
    get_offset_flag = 1;
    TIM_CtrlPWMOutputs(PWM_TIM,ENABLE);
  }
	GPIO_SetBits(DRV8301_ENGATE_GPIO_PORT,DRV8301_ENGATE_PIN);
	
  while (1)// 主循环
  {
    drv8301_protection();
    oled_display_handle();
  }
}

/* 延时n毫秒，例如 Delay(1000) = 1秒 */
void Delay(__IO uint32_t nTime)
{ 
  uwTimingDelay = nTime;
  
  while(uwTimingDelay != 0);
}

/* 由SysTick中断每1ms调用一次，将延时计数减1 */
void TimingDelay_Decrement(void)
{
  if (uwTimingDelay != 0x00)
  { 
    uwTimingDelay--;
  }
}

#ifdef  USE_FULL_ASSERT

/* 断言失败处理：参数检查不通过时进入死循环 */
void assert_failed(uint8_t* file, uint32_t line)
{ 
  
  while (1)
  {
  }
}
#endif
