#include "epaper.h"
#include "GUI_Paint.h"

static uint8_t buffer[EPD_ARRAY];

//Busy function
void lcd_chkstatus(void)
{ 
  while(1)
  {	 //=0 BUSY
     if(HAL_GPIO_ReadPin(EPAP_BUSY_GPIO_Port, EPAP_BUSY_Pin) == 1) break;
  }  
}

// Full screen update initialization
void EPD_Init(void)
{
    HAL_GPIO_WritePin(EPAP_RST_GPIO_Port, EPAP_BUSY_Pin, GPIO_PIN_RESET); // Module reset
    HAL_Delay(10); // At least 10 ms delay
    HAL_GPIO_WritePin(EPAP_RST_GPIO_Port, EPAP_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(10); // At least 10 ms delay

	EPD_W21_WriteCMD(0x01);			//POWER SETTING
	EPD_W21_WriteDATA (0x07);
	EPD_W21_WriteDATA (0x07);    //VGH=20V,VGL=-20V
	EPD_W21_WriteDATA (0x3f);		//VDH=15V
	EPD_W21_WriteDATA (0x3f);		//VDL=-15V

	//Enhanced display drive(Add 0x06 command)
	EPD_W21_WriteCMD(0x06);			//Booster Soft Start 
	EPD_W21_WriteDATA (0x17);
	EPD_W21_WriteDATA (0x17);   
	EPD_W21_WriteDATA (0x28);		
	EPD_W21_WriteDATA (0x17);	

	EPD_W21_WriteCMD(0x04); //POWER ON
	HAL_Delay(5);  
	lcd_chkstatus();        //waiting for the electronic paper IC to release the idle signal

	EPD_W21_WriteCMD(0X00);			//PANNEL SETTING
	EPD_W21_WriteDATA(0x1F);   //KW-3f   KWR-2F	BWROTP 0f	BWOTP 1f

	EPD_W21_WriteCMD(0x61);        	//tres			
	EPD_W21_WriteDATA (0x03);		//source 800
	EPD_W21_WriteDATA (0x20);
	EPD_W21_WriteDATA (0x01);		//gate 480
	EPD_W21_WriteDATA (0xE0);  

    // // Data entry mode
    // EPD_W21_WriteCMD(0x11);
    // EPD_W21_WriteDATA(0x03);

	EPD_W21_WriteCMD(0X15);		
	EPD_W21_WriteDATA(0x00);		

	EPD_W21_WriteCMD(0X50);			//VCOM AND DATA INTERVAL SETTING
	EPD_W21_WriteDATA(0x10);
	EPD_W21_WriteDATA(0x07);

	EPD_W21_WriteCMD(0X60);			//TCON SETTING
	EPD_W21_WriteDATA(0x22);
	
}

void EPD_Update(void)
{   
	//update
	EPD_W21_WriteCMD(0x12);		//DISPLAY update 	
	HAL_Delay(1);
	lcd_chkstatus();          //waiting for the electronic paper IC to release the idle signal
}

static void EPD_WriteOldImage(uint8_t color)
{
    EPD_W21_WriteCMD(0x10);
    for(uint32_t i = 0; i < EPD_ARRAY; i++)
        EPD_W21_WriteDATA(color);
}

void createAndSendTestPattern()
{ 
	uint32_t i;
    for(i = 0; i < EPD_ARRAY; i+=4)
    {
        buffer[i] = 0xFF;
    }
    // EPD_WriteOldImage(0xFF); // white background

	EPD_W21_WriteCMD(0x13);
	for(i = 0; i < EPD_ARRAY; i++)
	{
		EPD_W21_WriteDATA(buffer[i]);
	}
	EPD_Update();
}

void testPattern2()
{
    Paint_NewImage(buffer, EPD_WIDTH, EPD_HEIGHT, ROTATE_0, BLACK);
    Paint_SelectImage(buffer);

    Paint_DrawRectangle(50,50,750,350,BLACK,0,DOT_PIXEL_DFT);
    HAL_Delay(10);

    char* name = "Beanie";
    Paint_DrawString_EN(80,200,name,&Font20,WHITE,BLACK);
    HAL_Delay(10);
    EPD_W21_WriteCMD(0x13);
    for (int i = 0; i < EPD_ARRAY; i++){
        EPD_W21_WriteDATA(buffer[i]);
    }
    EPD_Update();

}
