# STM32_double_timer

这是一个基于 **STM32F103C8T6** 的嵌入式演示项目。项目重点展示了多路通用定时器（TIM2、TIM4）的中断嵌套处理、硬件 IO 翻转逻辑以及 OLED 屏幕的数据实时刷新。

---

## 🛠 硬件资源分配

| 模块名称 | 引脚/外设 | 功能描述 |
| :--- | :--- | :--- |
| **核心板** | STM32F103C8T6 | 主频 72MHz (HSE 8MHz -> PLL 9x) |
| **LED 信号灯** | PA0 | 由 **TIM2** 控制，中断周期为 **1.0s** |
| **调试 LED** | PC13 | 由 **TIM4** 控制，中断周期为 **0.5s** |
| **显示模块** | OLED (I2C) | 实时显示 `TIM4_COUNT` 计数值 |

---

## ⚙️ 定时器配置逻辑

### 1. 周期计算公式
根据定时器溢出公式：
> **$T_{out} = \frac{(\text{Prescaler} + 1) \times (\text{Period} + 1)}{f_{clk}}$**

* **系统主频 ($f_{clk}$)**: 72MHz
* **APB1 定时器时钟频率**: 72MHz

### 2. 参数设定
* **TIM2 (1s 周期)**: `Prescaler = 7200-1`, `Period = 10000-1`
* **TIM4 (0.5s 周期)**: 通过 CubeMX 配置实现 500ms 定时触发。

---

## 💻 核心代码解析

项目采用 STM32 HAL 库的**中断回调机制**实现业务逻辑解耦。中断回调函数位于 `main.c` 中：

```c
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) 
{
    // --- TIM2 1s 任务 ---
    if (htim->Instance == TIM2) 
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0);
    }

    // --- TIM4 0.5s 任务 ---
    if (htim->Instance == TIM4) 
    {
        // 1. 状态翻转
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);

        // 2. 软件延时测试（注意：工程实践中应避免在 ISR 中使用阻塞延时）
        volatile uint32_t i = 0;
        for(i = 0; i < 500000; i++) { __NOP(); }
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);

        // 3. 数据处理与 OLED 刷新
        TIM4_COUNT++;
        OLED_ShowNum(1, 12, TIM4_COUNT, 4); 
    }
}
