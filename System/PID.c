#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

/*
  * @brief  通用型增量式PID
  * @param  Incremental_Pid_Parameter *Parameter //增量式PID结构体参数
  * @param  float target //目标值
  * @param  float actual //当前值
	* @retval float out
	* @tips   Pre_Err<---Last_Err<---Err
*/

float Incremental_Pid(Incremental_Pid_Parameter *Parameter ,
                       float target,
                       float actual)
{
    float out=0,Err=0;
    Err =target - actual;
    out = Parameter->Kp * (Err - Parameter->Last_Err)
            + Parameter->Ki*Err
            + Parameter->Kd*(Err - 2*Parameter->Last_Err + Parameter->Pre_Err);
    Parameter->Pre_Err = Parameter->Last_Err;
    Parameter->Last_Err = Err;
    
    return out;
}

/*
  * @brief  通用型位置式PID
  * @param  Positional_Pid_Parameter *Parameter //位置式PID结构体参数
  * @param  float err //当前误差值
  * @param  float MAX_INTEGRAL_POSITIONAL //积分项最大限幅
	* @retval float out
	* @tips   Last_Err<---Err
*/
float Positional_Pid(Positional_Pid_Parameter *Parameter, 
                      float err,
                      float MAX_INTEGRAL_POSITIONAL)
{
    float Err,out;

    Err =  err;

    Parameter-> Integral_Pool += Err;

    if(Parameter-> Integral_Pool > MAX_INTEGRAL_POSITIONAL)
        Parameter-> Integral_Pool = MAX_INTEGRAL_POSITIONAL;
    if(Parameter-> Integral_Pool < -MAX_INTEGRAL_POSITIONAL)
        Parameter-> Integral_Pool = -MAX_INTEGRAL_POSITIONAL;

    out = Parameter->Kp * Err
            + Parameter->Ki*Parameter->Integral_Pool
            + Parameter->Kd*(Err - Parameter->Last_Err);

    Parameter->Last_Err = Err;

    return out;
}

/*
Error_OUT+=Camera_Error*P_Error2_PID_Address->Kp+
          Camera_Error*abs(Camera_Error)*P_Error2_PID_Address->Kp2+
          (Now_Camera_Error-Last_Camera_Error)*P_Error2_PID_Address->Kd+
          Real_W_Speed*P_Error2_PID_Address->GKd;
*/
