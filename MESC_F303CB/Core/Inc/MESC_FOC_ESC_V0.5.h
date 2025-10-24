// /*
//  * MP2_V0_1.h
//  * 添加中文注释版本
//  */

// #ifndef INC_MESC_FOC_ESC_V0_5_H_
// #define INC_MESC_FOC_ESC_V0_5_H_
// // 选择默认电机型号
// #define G30 // VOILAMART1500W 电机配置
// // PWM频率设置（FOC调制频率为该值的两倍）
// #define PWM_FREQUENCY 20000 // 此处20k等效于VESC的40k

// //#define CUSTOM_DEADTIME 600 // ns 自定义死区时间

// // 分流电阻极性
// #define SHUNT_POLARITY -1.0

// // 最大相电流限制
// #define ABS_MAX_PHASE_CURRENT 100.0f
// // 总线电压上限和下限
// #define ABS_MAX_BUS_VOLTAGE 40.0f
// #define ABS_MIN_BUS_VOLTAGE 24.0f
// // 分流电阻阻值（单位：欧姆）
// #define R_SHUNT 0.0005f
// // 分流电阻上拉电阻（用于离散运放）
// #define R_SHUNT_PULLUP 4700.0f
// // 分流电阻串联电阻（用于离散运放）
// #define R_SHUNT_SERIES_RESISTANCE 150.0f
// // 总线电压测量分压电阻（下端和上端）
// #define R_VBUS_BOTTOM 1500.0f
// #define R_VBUS_TOP 82000.0f
// // 运放增益
// #define OPGAIN 16.0f
// // 使用内部运放
// #define USE_INTERNAL_OPAMPS
// // ADC偏置默认值
// #define ADC_OFFSET_DEFAULT 1870.0f;

// // 最大d轴和q轴电流请求
// #define MAX_ID_REQUEST 10.0f
// #define MAX_IQ_REQUEST 30.0f

// // 使用七扇区SVPWM（中点钳位）
// #define SEVEN_SECTOR
// //#define DEADTIME_COMP
// #define DEADTIME_COMP_V 5 // 死区补偿参数

// // 输入配置：油门信号采集
// #define GET_THROTTLE_INPUT _motor->Raw.ADC_in_ext1 = hadc2.Instance->JDR4;  // MP2使用F405 pill的ADC2

// // 是否使用Ebike控制配置文件
// //#define USE_PROFILE

// // 磁场削弱功能配置
// //#define USE_FIELD_WEAKENING
// #define USE_FIELD_WEAKENINGV2
// #define FIELD_WEAKENING_CURRENT 20.0f // 削弱电流
// #define FIELD_WEAKENING_THRESHOLD 0.8f // 削弱阈值

// /////////////////////角度估计算法相关////////////////////////////////////////
// #define DEFAULT_SENSOR_MODE MOTOR_SENSOR_MODE_SENSORLESS // 默认无感模式
// //#define DEFAULT_SENSOR_MODE MOTOR_SENSOR_MODE_HALL // 霍尔传感器模式
// //#define DEFAULT_SENSOR_MODE MOTOR_SENSOR_MODE_OPENLOOP // 开环模式
// //#define DEFAULT_SENSOR_MODE MOTOR_SENSOR_MODE_ENCODER // 编码器模式
// //#define DEFAULT_SENSOR_MODE MOTOR_SENSOR_MODE_HFI // 高频注入模式

// //#define INTERPOLATE_V7_ANGLE

// // 高频注入配置
// #define USE_HFI // 启用高频注入无感估算
// #define HFI_VOLTAGE 4.0f // 高频注入电压
// #define HFI_TEST_CURRENT 0.0f // 测试电流
// #define HFI_THRESHOLD 2.5f // 高频注入切换阈值
// #define DEFAULT_HFI_TYPE HFI_TYPE_NONE // 默认不启用具体类型
// //#define DEFAULT_HFI_TYPE HFI_TYPE_45
// //#define DEFAULT_HFI_TYPE HFI_TYPE_D
// //#define DEFAULT_HFI_TYPE HFI_TYPE_SPECIAL
// #define MAX_MODULATION 0.5f // 最大调制率

// // 霍尔启动相关设置
// #define USE_HALL_START
// #define HALL_VOLTAGE_THRESHOLD 1.5f
// #define MIN_HALL_FLUX_VOLTS 5.0f

// //#define USE_SPI_ENCODER // SPI编码器支持（如TLE5012B）
// #define POLE_PAIRS 10 // 电机极对数
// #define ENCODER_E_OFFSET 25000 // 编码器电角度偏移
// #define POLE_ANGLE (65536/POLE_PAIRS) // 每极角度（定点格式）

// //#define USE_SALIENT_OBSERVER // 使用凸极观测器（未定义则默认Ld=Lq）

// #endif /* INC_MESC_FOC_ESC_V0_5_H_ */