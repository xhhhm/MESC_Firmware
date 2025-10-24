//First, include the header specific to your board, which includes hardware parameters like ABS MAX, shunts, potential divdiders
//第一，包含特定于您的板的头文件，其中包括硬件参数，如ABS MAX，分流器，潜在的分压器
//Ensure only one board's header file is uncommented!
//确保只取消注释一个板的头文件！
#include <math.h>
#include "MESC_FOC_ESC_V0.5.h"

//这指的是对相位的电压检测，而非电流检测！
#define HAS_PHASE_SENSORS //This refers to VOLTAGE sensing on phase, not current!

#define NUM_MOTORS 1

// 只有当这两个电流传感器是相位传感器时，您才能使用它们。
//#define MISSING_UCURRSENSOR //You can run two current sensors ONLY if they are phase sensors.
//使用低侧传感器运行此程序可能会引发火灾。
//#define MISSING_VCURRSENSOR //Running this with low side sensors may result in fire.
//此外，还需要在 MESChw_setup.c 文件中的 getRawADC(void) 函数中对第三个 ADC 进行欺骗处理，以避免出现误报情况。
//#define MISSING_WCURRSENSOR //Also requires that the third ADC is spoofed in the getRawADC(void) function in MESChw_setup.c to avoid trips



////////////////////USER DEFINES//////////////////
	///////////////////RCPWM//////////////////////
#define IC_DURATION_MAX 25000
#define IC_DURATION_MIN 15000

#define IC_PULSE_MAX 2100
#define IC_PULSE_MIN 900
#define IC_PULSE_MID 1500

#define IC_PULSE_DEADZONE 100


	/////////////////ADC///////////////
#define  ADC1MIN 900
#define  ADC1MAX 2500
#define  ADC2MIN 1200
#define  ADC2MAX 4095

#define ADC1_POLARITY 1.0f
#define ADC2_POLARITY -1.0f

#define DEFAULT_INPUT	0b1001 //0b...wxyz where w is UART, x is RCPWM, y is ADC2 z is ADC1


//Use the Ebike Profile tool
//使用电动自行车配置工具
#define USE_PROFILE

#ifndef FIELD_WEAKENING_CURRENT
//这并不会决定是否使用 FW，只是设置了默认的当前状态。
#define FIELD_WEAKENING_CURRENT 10.0f //This does not set whether FW is used, just the default current
#endif

#ifndef FIELD_WEAKENING_THRESHOLD
#define FIELD_WEAKENING_THRESHOLD 0.8f
#endif



/////////////////////Related to CIRCLE LIMITATION////////////////////////////////////////
//适用于高脉宽调制频率（减少时钟周期）的情况，或者如果在电压调节方面出现稳定性问题且倾向于使用该选项的话（这种情况不太可能发生）
//#define USE_SQRT_CIRCLE_LIM //Use for high PWM frequency (less clock cycles) or try if stability issues seen with Vd favouring option (unlikely)
//用于磁场减弱作用
#define USE_SQRT_CIRCLE_LIM_VD //Use for Field weakening

//#define USE_MTPA

/////////////////////Related to ONLINE PARAMETER ESTIMATION//////////////////////////////
#ifndef LR_OBS_CURRENT
//在慢循环频率下向 d 轴注入如此多的电流，并观察 Vd 和 Vq 的变化情况。
//需要一个很小的电流，对运行参数没有太大影响。
#define LR_OBS_CURRENT 0.1*MAX_IQ_REQUEST 	//Inject this much current into the d-axis at the slowloop frequency and observe the change in Vd and Vq
								//Needs to be a small current that does not have much effect on the running parameters.
#endif

/////////////////////Related to OBSERVER//////////////////////////////
//这能够实时监测磁通量的变化情况。
#define USE_FLUX_LINKAGE_OBSERVER //This tracks the flux linkage in real time,
//设定跟踪的限制条件。
#define MAX_FLUX_LINKAGE DEFAULT_FLUX_LINKAGE*2.0f //Sets the limits for tracking.
//更快的收敛速度以及更接近的起始点
#define MIN_FLUX_LINKAGE DEFAULT_FLUX_LINKAGE*0.7f//Faster convergence with closer start points
//磁通增益
#define FLUX_LINKAGE_GAIN 10.0f * sqrtf(DEFAULT_FLUX_LINKAGE)//*(DEFAULT_FLUX_LINKAGE*DEFAULT_FLUX_LINKAGE)*PWM_FREQUENCY

//#define USE_NONLINEAR_OBSERVER_CENTERING //This is not a preferred option, since it relies on gain tuning and instability,
										//which is precisely what the original observer intended to avoid.
										//Also, incompatible with flux linkage observer for now...
#define NON_LINEAR_CENTERING_GAIN 5000.0f
#define USE_CLAMPED_OBSERVER_CENTERING //Pick one of the two centering methods... preferably this one

/////////////////////Related to COMMs INTERFACE//////////////////////////////
#define MESC_UART_USB 		MESC_USB
#define HW_UART huart3

/////////////////////Prototype stuff that does not really work nicely//////////////////////////////

//#define USE_DEADSHORT //This can be used in place of the phase sensors for startup from running.
#define DEADSHORT_CURRENT 30.0f	//When recovering from tracking phase without phase sensors, the
							//deadshort function will short the phases
							//until the current exceeds this value. At this point, it calculates the Vd Vq and phase angle
							//Don't set too high, after 9PWM periods, it will run the calc and start the motor regardless.
							//This seems to work best with a higher current bandwidth (~10krads-1) and using the non-linear observer centering.
							//Broadly incompatible with the flux observer
							//Only works for forward direction presently
							//^^WIP, not completely stable yet
