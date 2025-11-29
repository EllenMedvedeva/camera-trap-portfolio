
#ifndef W5500_CM_H_
#define W5500_CM_H_

#include "stm32f4xx.h"

void init_W5500(void);
void reset_W5500(void);
void test_W5500(void);

#define TCP_SOCKET	1

#define HTTP_SOCKET	0
#define HTTP_PORT	80

#endif
