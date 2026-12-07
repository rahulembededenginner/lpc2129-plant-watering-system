#include<lpc21xx.h>
#include<string.h>
#define state_wet 0
#define state_dry 1
#define dry_level 1
#define sensor 2
#define motor (1<<17)|(1<<18)
#define greenled 1<<14
#define redled 1<<15
#define buzzer 1<<16
void set_state(int state);
int read_soil(void);
void check_bluetooth(int state);
//void pll_init(void);

void set_state(int state){
if(state==0){
IOSET0=redled|buzzer|motor;
IOCLR0=greenled;
lcd_command(0x01);
lcd_string("SOIL DRY","MOTOR ON");
uart_str("SOIL DRY,MOTOR ON\r\n");
}
else{
	IOCLR0=redled|buzzer|motor;
	IOSET0=greenled;
	lcd_command(0x01);
    lcd_string("SOIL WET","MOTOR OFF");
    uart_str("SOIL WET,MOTOR OFF\r\n");
}
}
int read_soil(void){
  lcd_command(0x01);
  lcd_command(0x80);
  if(((IOPIN0>>2)&1)==0){
	lcd_str("WET");
	return 1;
	}
	else
	{
     lcd_str("DRY");
	 return 0;
	 }
	  }
void check_bluetooth(int state){
  static char buf[16];
  static int idx=0;
  while(U0LSR&0X01){
  char c=U0RBR;
  if(c>='a' && c<='z')
  c-=32;
  if(c=='\r'||c=='\n'){
  buf[idx]='\0';
  if(idx>0 &&strcmp(buf,"STATUS")==0){
  if(state==state_dry)
  uart_str("STATUS:SOIL DRY,MOTOR ON\r\n");
  else
  uart_str("STATUS:SOIL WET,MOTOR OFF\r\n");
  }
  idx=0;
  }else if(idx<15){
  buf[idx++]=c;
  }
  }
  }
/*void pll_init(void){
PLLCFG=0X24;
PLLCON=0X01;
PLLFEED=0XAA;
PLLFEED=0X55;
while(!(PLLSTAT&(1<<10)));
PLLCON=0X03;
PLLFEED=0XAA;
PLLFEED=0X55;
MAMTIM=0X04;
MAMCR=0X02;
VPBDIV=0X00;
}
  */




