#include<lpc21xx.h>
#include<string.h>
 

#define LCD 0xf<<14  
#define RS 1<<12
#define E 1<<13
#define MOISTURE  11

#define IR_SENSOR 10
#define motorin 1<<18
#define motorout 1<<19

void delay_ms(unsigned int ms)
{
	T0PR = 15000-1;
	T0TCR = 0X01;
	while(T0TC<ms);
	T0TCR = 0X03;
	T0TCR = 0X00;
}


void lcd_init(void);
void lcd_cmd(unsigned char);
void lcd_data(unsigned char);
void lcd_str(unsigned char *);
//void lcd_integer(int);
void uart1_config(void); 
void uart1_tx(unsigned char ); 
unsigned char uart1_rx(void); 
void uart1_string(char *);
void MOTOR_ON(void);
//void gsm_receive_sms(char *);
void gsm_config(void);
void MOTOR_OFF(void);
void receive_gsm(void);

char buffer[100];

int main()
{

	//unsigned char ch;
	unsigned int i; 
	IODIR0 |= motorin|motorout;  
	IOCLR0 = motorin|motorout;
	uart1_config();
	delay_ms(2000);
	gsm_config();
	
	IODIR0 |= LCD|RS|E;
	IODIR0 &= ~(1<<IR_SENSOR);
	  lcd_init();
         lcd_cmd(0x80);
	 lcd_str("Smart"); 
	 lcd_cmd(0xc0);
	 lcd_str("Agriculture");
	 lcd_cmd(0x94);
	 lcd_str("Monitoring");
	 lcd_cmd(0xd4);
	 lcd_str("System");
	 delay_ms(2000);
	 lcd_init();

	//gsm_config();	  

	while(1)
	{



		if(((IOPIN0>>11)&1)==1)   // Dry soil
        {
			lcd_cmd(0x01);
			lcd_cmd(0x80);
			lcd_str("Soil Dry");
			delay_ms(1000);
			
			uart1_string("Soil Dry Please Turn on Motor");
			uart1_string("\r");
			uart1_string("\n");
			uart1_tx(0x1A); //1A
			delay_ms(5000);
			lcd_cmd(0xC0);
            lcd_str("WAIT FOR MSG...");      // Turn ON motor
        	delay_ms(2000);
			lcd_cmd(0x01);
			//lcd_init();

			receive_gsm();
			delay_ms(4000);


			do
			{
				i=uart1_rx();
			}while(i!='*');
			i=0;
			do
			{
				buffer[i++]=uart1_rx();
			}while(buffer[i-1]!='#');
			buffer[i-1]='\0';

			//uart1_string(buffer);
			lcd_cmd(0x01);
			lcd_cmd(0x80);
			lcd_str(buffer);
			delay_ms(4000);
		
		
		 	lcd_cmd(0x01);
			//lcd_init();

			
			
			 

			//gsm_receive_sms(response);
			//lcd_str(response);
			//delay_ms(1000);
			if(strstr(buffer,"MOTOR ON") != NULL)
        	{
				lcd_cmd(0x01);
				lcd_cmd(0x80);
				lcd_str("MOTOR ON");
            	                MOTOR_ON();
				MOTOR_OFF();
				delay_ms(3000);
				lcd_cmd(0x01);
				lcd_cmd(0x80);
				lcd_str("MOTOR OFF");
				delay_ms(3000);
        	}
		}
       	
		
		if(((IOPIN0>>11)&1)==0)                    // Wet soil
       	{
           	lcd_cmd(0x01);
			lcd_cmd(0x80);
			lcd_str("Soil Wet");
			gsm_config();
			uart1_string("Soil Wet");
       		uart1_string("\r");
			uart1_string("\n");
			lcd_cmd(0xC0);
			lcd_str("MOTOR OFF");      // Turn OFF motor
       		delay_ms(3000);
			lcd_init();
       	}


   		if(((IOPIN0>>IR_SENSOR)&1)==0)
   		{
       		lcd_cmd(0x01);
       		lcd_cmd(0x80);
       		lcd_str("Intrusion Detect");
			gsm_config();
			uart1_string("Intrusion Detect");
       		uart1_string("\r");
			uart1_string("\n");
			delay_ms(3000);
			lcd_init();
   		}
		else
		{
       		lcd_cmd(0x01);
       		lcd_cmd(0x80);
       		lcd_str("Clear");
       		delay_ms(1000);
			lcd_init();
		}
	}
}



void lcd_init(void)
{
	lcd_cmd(0x01);
	lcd_cmd(0x02);
	lcd_cmd(0x0C);
	lcd_cmd(0x28);
}

void lcd_cmd(unsigned char cmd)
{
 IOCLR0=LCD;
 IOSET0=(0xf0&cmd)<<10;
 IOCLR0=RS;
 IOSET0=EN;
 delay_ms(2);
 IOCLR0=EN;

 IOCLR0=LCD;
 IOSET0=(0x0f&cmd)<<14;
 IOCLR0=RS;
 IOSET0=EN;
 delay_ms(2);
 IOCLR0=EN;
}

void lcd_data(unsigned char data)
{
 IOCLR0=LCD;
 IOSET0=(0xf0&data)<<10;
 IOSET0=RS;
 IOSET0=EN;
 delay_ms(2);
 IOCLR0=EN;

 IOCLR0=LCD;
 IOSET0=(0x0f&data)<<14;
 IOSET0=RS;
 IOSET0=EN;
 delay_ms(2);
 IOCLR0=EN;
}

void lcd_str(unsigned char *s)
{
	while(*s)
	{
		lcd_data(*s++);
	}
}

void uart1_config(void) 
{ 
	PINSEL0 |= 0X00050000; 
	U1LCR=0X83; 
	U1DLL=97; 
	U1LCR=0X03; 
} 

void uart1_tx(unsigned char ch) 
{ 
	while ((U1LSR & (1<<5)) == 0); 
	U1THR = ch;
	 
} 

unsigned char uart1_rx(void) 
{ 
	while ((U1LSR & (1<<0)) == 0); 
	return U1RBR; 
} 


void uart1_string(char *s) 
{ 
	while(*s) 
	{ 
		uart1_tx(*s++); 
	} 
}

void gsm_config(void) 
{ 
	delay_ms(500); 
	uart1_string("at"); 
	uart1_string("\r"); 
	uart1_string("\n"); 
	delay_ms(1000); 
	uart1_string("at+cmgf=1"); 
	uart1_string("\r"); 
	uart1_string("\n"); 
	delay_ms(1000); 
	uart1_string("at+cmgs=\"+916385497521\""); 
	uart1_string("\r");
	uart1_string("\n"); 
	delay_ms(2000); 
}

void receive_gsm(void)
{
	uart1_string("at+cnmi=2,2,0,0,0"); 
	uart1_string("\r");
	uart1_string("\n"); 
	delay_ms(2000);
}


/*
void gsm_receive_sms(char *response)
{
    unsigned char ch;
    int i = 0;

    while(1)
    {
        ch = uart1_rx();

        // Detect start of SMS text after CMGL header
        if(ch == '\n')
        {
            ch = uart1_rx();

            if(ch != '+')   // SMS content does not start with '+'
            {
                response[i++] = ch;
                break;
            }
        }
    }

    while(i < 49)
    {
        ch = uart1_rx();

        if(ch == '\r' || ch == '\n')
        {
            response[i] = '\0';
            break;
        }

        response[i++] = ch;
    }
}
*/ 

void MOTOR_ON(void) 
{ 
	
	IOSET0 = motorin;
	IOCLR0 = motorout; // Motor ON IOCLR0 = motorout; 
	delay_ms(3000); 
}
void MOTOR_OFF(void)
{
    IOCLR0 = motorin;
    IOCLR0 = motorout;
}
