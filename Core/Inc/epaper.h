#include "spi.h"

#define EPD_WIDTH   800 
#define EPD_HEIGHT  480
#define EPD_ARRAY  EPD_WIDTH*EPD_HEIGHT/8 

void EPD_Init(void);
void createAndSendTestPattern();
void testPattern2();