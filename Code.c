/*
* Atmega328 
*
*
* Arduino nano board 
*/

#define F_CPU 16000000UL // define the clock speed 
//#define BAUD 9600

#include <inttypes.h>
#include <avr/io.h>
#include <util/delay.h>   // delay module

void    forward(void);
void    backward(void);
void    rightward(void);
void    leftward(void);
void    stop(void);


int main(void)
{
    DDRD   = _BV (PD2) | _BV (PD3);    //define direction outputs
    DDRD   = _BV (PD4) | _BV (PD5);    //define direction outputs
    DDRB   = _BV (PB1) | _BV (PB2);    // PWM outputs 
    
    //  Set up Timer 1. Timer 1 should reset when
    //  it reaches TOP = ICR1 (WGM13:0 = 1110b). On
    //  compare match clear output, at TOP set (COM1A1:0 = 10b).
    
    TCCR1A = _BV(COM1A1) | !_BV(COM1A0)//  Both PWM outputs set at TOP,
                | _BV(COM1B1) | !_BV(COM1B0)//    clear on compare match
                | !_BV(FOC1A) | !_BV(FOC1B)//  PWM mode, can't force output
                | _BV(WGM11) | !_BV(WGM10);//  Fast PWM, TOP = ICR1
    
    TCCR1B = !_BV(ICNC1) | !_BV(ICES1)//  Disable input capture noise canceler,
                                      //    edge select to negative.
                | _BV(WGM13) | _BV(WGM12)//  Fast PWM, TOP = ICR1
                | !_BV(CS12) | _BV(CS11) | !_BV(CS10);
                
                
    ICR1 = 4000;// PWM period ( 50 Hz)
    
    //speed control
    OCR1A = 2000;  
    OCR1B = 2000;

    
    DDRB |= _BV(PB4); // PortB pin 4 as output
            
    while(1){
             
        forward();
              
    }  	
   
}

void forward(void){

        int x;
        
    	PORTB &= !_BV(PB4); // PB4 = 0
    	_delay_ms(200);
    	PORTB |= _BV(PB4); // PB4 = 1
    	_delay_ms(500);
    	PORTB &= !_BV(PB4); // PB4 = 0 - falling edge
    	x=0;
    	while(!(PINB & _BV(PB0))){
      	  ; // do nothing until echo goes high
        }
        while((PINB & _BV(PB0))){
          x++; // count as long as echo is high
        }
        if(x<3000){
        
            PORTD = PORTD & !(_BV (PD4) | _BV (PD2));
            PORTD =   _BV (PD5) | _BV (PD3);
            _delay_ms(1000);
            PORTD =   _BV (PD5);
            _delay_ms(1000);
            
        }
        else{
        
           PORTD = _BV (PD4) | _BV (PD2);	

        }    
}
