
#ifndef MAIN_H_
#define MAIN_H_

#include "stm32f4xx.h"

void initClk(void);
void send_frame_1_W5500(void);
void send_frame_2_W5500(void);
void convert_frames_to_gray(void);
void send_frame_Y1_W5500(void);
bool detect_motion(void);
void send_frame_mqtt(void);
void send_page_1(void);

#endif
