STM32_double_timer这是一个基于 STM32F103C8T6 的嵌入式演示项目，重点展示了多路通用定时器（TIM2、TIM4）的中断嵌套处理、硬件 IO 翻转逻辑以及 OLED 屏的数据实时刷新。🛠 硬件资源分配模块名称引脚/外设功能描述核心板STM32F103C8T6主频 72MHz (HSE 8MHz -> PLL 9x)LED 信号灯PA0由 TIM2 控制，中断周期为 1.0s调试 LEDPC13由 TIM4 控制，中断周期为 0.5s显示模块OLED (I2C)显示 TIM4_COUNT 实时计数值⏱ 定时器配置逻辑系统主频 $f_{clk} = 72\text{MHz}$，APB1 定时器时钟频率为 72MHz。1. 周期计算公式根据定时器溢出公式：$$T_{out} = \frac{(\text{Prescaler} + 1) \times (\text{Period} + 1)}{f_{clk}}$$2. 参数设定TIM2 (1s 周期)：$\text{Prescaler} = 7200-1$，$\text{Period} = 10000-1$。TIM4 (0.5s 周期)：通过 CubeMX 配置实现 500ms 定时触发。💻 核心代码解析项目采用 HAL 库的中断回调机制实现业务逻辑解耦。中断回调分发 (main.c)Cvoid HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) // TIM2 1s 任务
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0);
    }
    
    if (htim->Instance == TIM4) // TIM4 0.5s 任务
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); 
        // 软件延时测试（注：工程实践中应避免在 ISR 中使用阻塞延时）
        volatile uint32_t i = 0;
        for(i = 0; i < 500000; i++) { __NOP(); }
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); 
        
        TIM4_COUNT++;
        OLED_ShowNum(1, 12, TIM4_COUNT, 4); // OLED 刷新
    }
}
⚠️ 技术关键点数据原子性与优化：变量 TIM4_COUNT 声明为 volatile uint8_t，防止编译器在多任务环境下将其优化至寄存器导致数据不一致。16位寄存器溢出限制：STM32 通用定时器 PSC 与 ARR 均为 16位，最大计数值为 65535。配置时需确保参数乘积不超过硬件上限。ISR 阻塞风险：TIM4 中断内部包含 for 循环延时测试。注意：在正式的测控项目或大厂工程规范中，中断服务函数（ISR）应遵循“快进快出”原则。长时间阻塞会影响低优先级中断的实时性。
