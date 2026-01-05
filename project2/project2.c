/*
 * project2.c
 * Author: Nawal Hussein
 * Group: Standard Diploma 95
 *
 */
/*
 * Important Notes:
 * - When incrementing the stopwatch in the countdown mode, overflow occurs
 * - When decrementing the stopwatch in the countdown mode, it stops at zero and overflow doesn't occur
 * - When the stopwatch reaches zero in the countdown mode, the alarm is triggered for 2 seconds,and all interrupts are stopped, then the stopwatch automatically returns to its default mode
 * - The hours can reach up to 99 hours not 24 only
 * - If the hex file in "Debug" didn't work in the simulation, use the hex file in "Release"
 */


#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
unsigned long  count=0;
unsigned int ms=0;
unsigned char running=1; //a flag for status, if 1->running, 0->paused
unsigned char hrs=0;
unsigned char mins=0;
unsigned char secs=0;
//defining interrupts

ISR(TIMER1_COMPA_vect) { //interrupt every 1 ms for default, we use channel A
	if(running)
	{
		ms++;
		if(ms>=1000)
		{
			ms=0; //every time we restart ms
			if(PORTD&(1<<PD4))
			{   secs++;
			if(secs==60) {secs=0; mins++;}
			if(mins==60) {mins=0; hrs++;}
			if(hrs==100) {hrs=0;}
			count= hrs*10000 + mins*100 + secs;
			}
			if(PORTD&((1<<PD5)))
			{ if(count>0)
			{
                secs= count%100;
                mins= (count/100)%100;
                hrs= count/10000;
               unsigned long total= hrs*3600 + mins*60 + secs; //convert all into seconds
               total--;
               secs= total%60;
               mins= (total%3600)/60;
               hrs= total/3600;
               count= hrs*10000 + mins*100 + secs;

			} else  {PORTD|=(1<<0); //turn on alarm for 1 sec
			_delay_ms(2000);
			PORTD&=~(1<<PD0); //turn off alarm
			//return to default mode
			PORTD|=(1<<PD4);
			PORTD&=~(1<<PD5);
			}
			}
		}
	}}


ISR(INT0_vect){ //reset interrupt
	//reset count and ms
	count=0; ms=0; hrs=0; mins=0; secs=0;

}

ISR(INT1_vect){ //pause interrupt
	running=0; //display the very recent count and pause on it
}

ISR(INT2_vect){ //resume interrupt
	running=1;
	TIMSK|=(1<<OCIE1A); //enable in case if it's disabled by countdown
}

//defining required functions
//Note that the multiplexing technique in the following function only works in while(1)
void display_num(unsigned long num)
{
	unsigned char ones,tens,hundreds,thousands,ten_thousands,hun_thousands;
	ones=num%10;
	tens=num/10%10; //drop the digit in the ones place
	hundreds=num/100%10; //drop the rest of digits from the right by /100 then %10 to get the digit in the hundreds place
	thousands=num/1000%10;
	ten_thousands=num/10000%10;
	hun_thousands=num/100000%10;
	//Then we display each digit by multiplexing
	PORTC=ones; //display ones then enable the ones digit
	PORTA|=1; _delay_ms(2); PORTA&=~1;	//multiplexing by enabling then disabling really fast to deceive human eye and which helps in this is the while(1) loop
	//then we display the rest of the digits by the same way
	PORTC=tens;
	PORTA|=2; _delay_ms(2); PORTA&=~2;

	PORTC=hundreds;
	PORTA|=4; _delay_ms(2); PORTA&=~4;

	PORTC=thousands;
	PORTA|=8; _delay_ms(2); PORTA&=~8;

	PORTC=ten_thousands;
	PORTA|=16; _delay_ms(2); PORTA&=~16;

	PORTC=hun_thousands;
	PORTA|=32; _delay_ms(2); PORTA&=~32;

}
//Function in case of mode toggle:
void countdown(void){
if(running==0){ //the user can't toggle if it is not paused
	if(!(PINB&(1<<7))) //toggle button pressed

	{ _delay_ms(50);
	PORTD^=(1<<5); //toggle the yellow led
	PORTD^=(1<<4); //toggle the red led
	while(!(PINB&(1<<7)));
	}
}

	if(!(PINB&(1<<6)) && (PORTD&(1<<5)) ) //increment sec button
	{ _delay_ms(50);
	if(!(PINB&(1<<6))){
		secs++;
		if(secs==60) secs=0; //overflow
		while(!(PINB&(1<<6)));
	}}

	if(!(PINB&(1<<5)) && (PORTD&(1<<5))) //decrement sec button
	{ _delay_ms(50);
	if(!(PINB&(1<<5)) && (count%100!=0)){ //if the tens and ones digits are zeroes, it won't decrement anymore
		secs--;
		while(!(PINB&(1<<5)));
	}}

	if(!(PINB&(1<<4)) && (PORTD&(1<<5)) ) //increment min button
	{ _delay_ms(50);
	if(!(PINB&(1<<4))){
		mins++;
		if(mins==60) mins=0; //overflow
		while(!(PINB&(1<<4)));
	}}

	if(!(PINB&(1<<3)) && (PORTD&(1<<5)) ) //decrement min button
	{ _delay_ms(50);
	if(!(PINB&(1<<3)) && ((count/100)%100!=0) ){ //if the hundreds and thousands digits are zeroes, it won't decrement anymore
		mins--;
		while(!(PINB&(1<<3)));
	}}

	if(!(PINB&(1<<1)) && (PORTD&(1<<5)) ) //increment hrs button
	{ _delay_ms(50);
	if(!(PINB&(1<<1))){
		hrs++;
		if(hrs==100) hrs=0; //overflow
		while(!(PINB&(1<<1)));
	}}

	if(!(PINB&(1<<0)) && (PORTD&(1<<5)) ) //decrement hrs button
	{ _delay_ms(50);
	if(!(PINB&(1<<0)) && ((count/10000)!=0) ){ //if the ten thousands and hundred thousands digits are zeroes, it won't decrement anymore
		hrs--;
		while(!(PINB&(1<<0)));
	}}
	count= hrs*10000 + mins*100 + secs;
}

void timer1_A(void){
	TCCR1B=(1<<WGM12)|(1<<CS11)|(1<<CS10);
	//enable ctc mode, top is OCR1A
	//prescaler=64
	//no. of cycles needed to interrupt every millisecond ->250
	OCR1A=249;
	TIMSK|=(1<<OCIE1A); //enable interrupt on channel A

}

void external_intx(void){ //this is the enabling of int0,int1,int2
	MCUCR|=(1<<ISC01)|(1<<ISC10)|(1<<ISC11); //falling edge on INT0,rising edge on INT1
	GICR|=(1<<INT0)|(1<<INT1)|(1<<INT2); //enable external interrupts
	MCUCSR&=~(1<<ISC2); //falling edge on INT2
}


int main(void){
	DDRA|= 0x3F; //set the 1st 6 pins of port A as enable/disable of the six 7 segments
	DDRC|=0x0F; //set the 1st 4 pins of port C as output to the decoder
	PORTC&=~0x0F; //off at 1st
	PORTA&=~0x3F; //disable 7 segments
	DDRD&=~((1<<2)|(1<<3)); //reset,pause buttons
	PORTD|=(1<<2); //reset button is internal pullup
	DDRB&=~(1<<2);//resume button
	PORTB|=(1<<2); //resume is internal pullup
	DDRB&=~(1<<7); //toggle button
	PORTB|=(1<<7); //toggle button is internal pullup
	DDRD|=(1<<4)|(1<<5); //leds to indicate mode, yellow->countdown,red->increment
	PORTD&=~(1<<5); //yellow led off at first
	PORTD|=(1<<4); //red led indicates increment mode
	DDRB&=~ 0x7B; //control buttons for countdown mode
	PORTB|=0x7B; //pull up enable
	sei();//enable global interrupt
	DDRD|=(1<<0); //alarm/buzzer
	PORTD&=~(1<<0); //alarm off at first
	external_intx();
	timer1_A(); //activate timer1A to generate an interrupt every 1 sec
	while(1){
		//increment the stopwatch by default

		countdown(); //always check if there's toggle
		display_num(count);
	}}
