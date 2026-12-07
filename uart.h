#include<lpc21xx.h>
void uart_config(void);
void uart_tx(unsigned char d);
unsigned char uart_rx(void);
void uart_str(const char* s);
void uart_config(void){
PINSEL0|=0X00000005;
U0LCR=0X83;
U0DLL=97;
U0DLM=0;
U0LCR=0X03;
//U0FCR=0X07;//ENABLE FIFO
}
void uart_tx(unsigned char d){
while(((U0LSR>>5)&1)==0);
		U0THR=d;
		}
unsigned char uart_rx(void){
while(((U0LSR>>0)&1)==0);
	return U0RBR;
	}
void uart_str(const char* s){
while(*s){
uart_tx(*s++);
}
}




   



