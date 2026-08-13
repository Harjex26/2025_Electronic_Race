#ifndef __Track_h__
#define __Track_h__


extern int Final_Track_Error;
extern int num_follow[7];
extern uint8_t flag_will_stop;
extern int flag_into_roll;
extern int count_black ;

void Track_GPIO_Init(void);
int Get_Track_Error(void);
void get_io_number(int* arr);
int count_of_black(int* arr);
void go_into_roll(int* arr);
void ready_to_stop(int* arr);
void Avoid(void);

#endif
