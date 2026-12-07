#include"lcddriver.h"
#include"uart.h"
#include"header.h"
#include<lpc21xx.h>
#define sensor 2
#define motor (1<<17)|(1<<18)
#define greenled 1<<14
#define redled 1<<15
#define buzzer 1<<16

int main() {
int current,last=-1;
IODIR0=motor|greenled|redled|buzzer;//output
IODIR0&=~(unsigned int)sensor;//input
IOCLR0=motor|greenled|redled|buzzer;
uart_config();
lcd_init();
lcd_string("plant watering","Systemready");
uart_str("plant watering Systemready\r\n");
delay(1500);
while(1){
current=read_soil();
if(current!=-1 && current!=last){
set_state(current);
last=current;
}
if(last!=-1)
check_bluetooth(last);
delay(1000);
}
}


