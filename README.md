# STM32 PMSM FOC — 电流环 / 速度环 / EKF 无感 / 参数辨识

> 一套完整的永磁同步电机磁场定向控制（FOC）嵌入式实现：Simulink 建模生成 C 代码，Keil MDK 编译，STM32F446 + DRV8301 三相驱动板运行。

[![MCU](https://img.shields.io/badge/MCU-STM32F446RET6-black)](#硬件)
[![Toolchain](https://img.shields.io/badge/Toolchain-Keil%20MDK5%20%2B%20MATLAB%2FSimulink-orange)](#编译)
[![License](https://img.shields.io/badge/License-MIT-blue)](LICENSE)

---

## 这是什么

一个可以直接拿来学习和二次开发的三相 PMSM 控制工程，覆盖从建模、代码生成到板级驱动的完整链路：

| 模块 | 实现 | 说明 |
|---|---|---|
| 坐标变换 | Clarke / Park / 反 Park | 定点/浮点可选，CMSIS-DSP 加速 |
| 电流环 | dq 轴双 PI + 前馈解耦 | 开关频率 10 kHz |
| 速度环 | 增量式 PI（带抗积分饱和） | 外环输出 Iq 指令 |
| SVPWM | 七段式，三路比较值输出 | 死区由 DRV8301 硬件插入 |
| 转子位置 | 霍尔传感器 / EKF 无感 | 两套方案可切换 |
| **EKF 观测器** | 四状态扩展卡尔曼（id, iq, ω, θ） | 无位置传感器运行 |
| **参数辨识** | 定子电阻 R、电感 L、磁链 ψf | 在线注入辨识，wrapper 已封装 |
| 驱动 | DRV8301 SPI 配置 + 故障读取 | 过流/过温/欠压保护 |
| 采样 | 双电阻/三电阻 ADC + 定时器触发 | 与 PWM 中心对齐 |
| 调试 | USB CDC 虚拟串口上传实时波形 | 上位机可直接画图 |
| 显示 | 0.96" OLED 状态页 | 转速/电流/故障码 |

## 硬件

- **主控**：STM32F446RET6（Cortex-M4F，180 MHz，512 KB Flash / 128 KB RAM）
- **驱动**：TI DRV8301 三相栅极驱动 + 功率级（SPI 配置，支持电流采样放大）
- **反馈**：霍尔传感器（120° 安装）+ 三相电流采样 + 母线电压采样
- **调试口**：USB OTG FS（CDC 虚拟串口）+ SWD

> 引脚定义见 `firmware/user/board_config.h`，换板子只改这一个文件。

## 目录结构

```
pmsm-foc-stm32/
├── firmware/
│   ├── motor/                 电机控制核心（Simulink 生成 + 手写驱动）
│   │   ├── foc_algorithm.c/h      FOC 主算法（Simulink 生成）
│   │   ├── speed_pid.c/h          速度环 PI
│   │   ├── stm32_ekf_wrapper.c    EKF 无感观测器封装
│   │   ├── L_identification_*     电感辨识
│   │   ├── R_flux_identification_* 电阻/磁链辨识
│   │   ├── adc.c / hall_sensor.c / drv8301.c  外设驱动（手写）
│   ├── user/                  板级初始化、OLED、USB 通信、主循环
│   ├── Libraries/             STM32F4xx 标准外设库 + CMSIS DSP（ST/ARM 官方）
│   └── Keil_Project/          Keil MDK 工程（stm32_drv8301_keil.uvprojx）
├── simulink/
│   ├── foc.slx                    顶层 FOC 模型（含代码生成配置）
│   ├── PMSM_FOC_dian_liu_huan.slx 电流环模型
│   └── PMSM_FOC_zhuan_su_huan.slx 转速环模型
└── docs/
```

## 编译

1. 安装 **Keil MDK 5** + `Keil.STM32F4xx_DFP`（>= 2.17.1）
2. 打开 `firmware/Keil_Project/stm32_drv8301_keil.uvprojx`
3. 编译目标 `Debug`，下载到板子

Simulink 侧（可选，改算法时用）：

```matlab
open('simulink/foc.slx')      % 修改后 Ctrl+B 重新生成代码到 firmware/motor/
```

生成配置：Embedded Coder，ERT 目标，`ARM_MATH_CM4` + `__FPU_PRESENT`，单精度浮点。

## 运行

1. 上电后 OLED 显示 `Ready`
2. 通过 USB 虚拟串口发送指令（协议见 `firmware/user/pc_communication/`）
3. 速度模式：给定 rpm；电流模式：给定 Iq
4. 无感模式：切换到 EKF，观测器收敛后自动切入闭环

## 已验证 / 未验证

- ✅ 电流环闭环、速度环闭环在实验台架上跑通
- ✅ EKF 无感在额定转速 30% 以上收敛
- ✅ 参数辨识 wrapper 在空载下能收敛到标称值附近
- ⚠️ 弱磁未实现；低速（< 5% 额定转速）无感未验证
- ⚠️ 未做完整的热测试和长期稳定性测试

## 参考

- 袁雷《现代永磁同步电机控制原理及 MATLAB 仿真》
- TI DRV8301 Datasheet / STM32F446 Reference Manual

## License

MIT — 见 [LICENSE](LICENSE)
