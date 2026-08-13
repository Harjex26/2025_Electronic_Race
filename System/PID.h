#ifndef __PID_h__
#define __PID_h__

/*增量式PID参数结构体*/
typedef struct{

        float Kp;
        float Ki;
        float Kd;
        float Last_Err;     //上一次误差
        float Pre_Err;      //上上一次误差

}Incremental_Pid_Parameter;

/*位置式PID参数结构体*/
typedef struct {

        float Kp;
        float Ki;
        float Kd;
        float Integral_Pool;//积分累计项
        float Last_Err;     //上一次误差

}Positional_Pid_Parameter;

/*转角控制PID参数结构体*/
typedef struct {

        float Kp;
        float Kp2;
        float Kd;
        float GKd;

}Positional_Error_Pid_Parameter;

float Incremental_Pid(Incremental_Pid_Parameter *Parameter ,float target,float actual);
float Positional_Pid(Positional_Pid_Parameter *Parameter, float err,float MAX_INTEGRAL_POSITIONAL);

#endif

