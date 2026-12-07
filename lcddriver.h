#include<lpc21xx.h>
#define lcd_d 0x00000FF0
#define rs 1<<12
#define E 1<<13
void lcd_init(void);
void lcd_data(unsigned char );
void lcd_command(unsigned char);
void delay(int ms);
void delay1(int s);
void lcd_integer(int n);
void lcd_str(unsigned char *s);
//void lcd_show(const char* line1,const char* line2);
void lcd_string(unsigned char *s1,unsigned char *s2);

		
void lcd_init(void){			  
 PINSEL0|=0;                         
 IODIR0|=rs|lcd_d|E;
 lcd_command(0x01);				
 lcd_command(0x02);
 lcd_command(0x0c);
 lcd_command(0x38);
 }
 void lcd_command(unsigned  char cmd){

	IOCLR0=lcd_d;
	IOSET0=cmd<<4;	    
	IOCLR0=rs;
	IOSET0=E;
	delay(2);
	IOCLR0=E;
	}
	void lcd_data(unsigned  char ch){
	IOCLR0=lcd_d;
	IOSET0=ch<<4;
	IOSET0=rs;
	IOSET0=E;
	delay(2);
	IOCLR0=E;
		}

void lcd_integer(int n)
{
unsigned char arr[15];
signed char i=0;
if(n==0)
{
lcd_data('0');
}
else{
if(n<0){
lcd_data('-');
n=-n;
}		 
while(n>0){
arr[i]=n%10;
n=n/10;
i++;
}
for(i=i-1;i>=0;i--){
lcd_data(arr[i]+48);
}
 }
}
void lcd_string(unsigned char *s1,unsigned char *s2){
lcd_command(0x80);
while(*s1){
lcd_data(*s1);
s1++;
}
lcd_command(0xC0);
while(*s2){
lcd_data(*s2);
s2++;
}
}

void lcd_str(unsigned char *s){
while(*s){
lcd_data(*s++);
}
}
/*void lcd_show(const char* line1,const char* line2){
lcd_command(0x01);
lcd_command(0x80);
lcd_str(line1);
//lcd_command(0x01);
lcd_command(0xC0);
lcd_str(line2);
} */



void delay(int  ms)
{
T0PR=15000-1;
T0TCR=0X01;
while(T0TC<ms);
T0TCR=0X03;
T0TCR=0X00;
}
void delay1(int s)
{
T0PR=15000000-1;
T0TCR=0X01;
while(T0TC<s);
T0TCR=0X03;
T0TCR=0X00;
}








	
