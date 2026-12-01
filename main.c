#include <msp430.h> 
#include <stdint.h>
#include "function.h"
#include "config.h"

volatile uint32_t measured_interval_sum = 0; // global accumulator for measured echo duration
                                           //ISR stores measured delta between SAMPLING_WINDOW consecutive periods

volatile uint8_t flag = 0; // synchronization flag

static volatile float distance = 0;     // variable where calculated distance of an object is stored

static volatile float frequency = 1.0; // LED blinking frequency

volatile uint16_t start_time = 0;
volatile uint16_t stop_time = 0;
volatile uint8_t cnt = 0;
volatile uint32_t sum = 0;

volatile uint8_t stopLED = 0;

/**
 * main.c
 */

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

    // Initialize UART
    P4SEL |= BIT4 + BIT5;           // enable P4.4 and P4.5 for UART

    UCA1CTL1 |= UCSWRST;            // set software reset

    UCA1CTL0 = 0;                   // no parity, 8bit, 1 stop bit
    UCA1CTL1 |= UCSSEL__SMCLK;      // use SMCLK = 1 048 576 Hz
    UCA1BRW = BR9600;              // BR = 109
    UCA1MCTL |=BRS9600 + UCBRF_0;  // BRS = 2 for 9600 bps

    UCA1CTL1 &= ~UCSWRST;           // release software reset

    // set ld1 and ld2 as outputs
    P2OUT &= ~BIT4;    // set P2.4 output to '0'
    P2OUT |= BIT5;     // set P2.5 output to '1'
    P2DIR |= BIT4 + BIT5;       // configure P2.4 and P2.5 as out

    /* initialize Timer A0 for measurement trigger */
    TA0CCR0 = MEASUREMENT_PERIOD; // pwm period
    // timer is in compare mode with active OUT signal
    TA0CCR1 = IMPULSE_DURATION;
    TA0CCTL1 |= OUTMOD_7;      // reset/set mode

    // initialize P2.0 as output pin
    P2DIR |= BIT0;              // configure P2.0 as out

    //initialize P1.2 as alternate function pin
    P1SEL |= BIT2;              // alternate function
    P1DIR |= BIT2;              // configure P1.2 as out

    // configure P1.6 as input signal (echo)
    P1DIR &= ~BIT6;             // configure P1.6 as in
    P1REN |= BIT6;              // enable pull up/down
    P1OUT &= ~BIT6;              // configure pull down

    //configure P1.3 as CCI2 for timer A0
    P1SEL |= BIT3;              // alternate function
    P1REN |= BIT3;              // enable pull up/down
    P1OUT &= ~BIT3;              // configure pull down
    P1DIR &= ~BIT3;             // configure P1.3 as in

    /* initialize Timer A0 for echo signal capture */
    TA0CCTL2 |= CM_3 + SCS + CAP + CCIE; // enable capture on both edges
                                         // synchronize capture source with a timer clock
                                         // enable capture mode
                                         // capture interrupt enable

    TA0CTL |= TASSEL__SMCLK + MC__UP; // activate timer in up mode and enable interrupts

    /* initialize Timer A1 for LED blinking*/
    TA1CCR0 = INITIAL_TIMER_PERIOD/2 - 1;
    TA1CCTL0 = CCIE;
    TA1CTL |= TASSEL__ACLK + ID__8 + MC__UP; // use ACLK frequency divided by 8 => f_out = 4096 Hz

    __enable_interrupt();

    while(1){
        while(!flag);
        /* do processing */
        measured_interval_sum /= SAMPLING_WINDOW; // average echo duration
        distance = measured_interval_sum / 58; // calculate distance in cm
        UCA1TXBUF = (uint8_t)distance; // sent the result via UART
        if (distance > 200.0) {
            stopLED = 1;           // if distance is greater than 2m, stop blinking
            P2OUT &= ~(BIT4+BIT5);
        }
        else {
            if (stopLED) {         // reset LED state
                P2OUT &= ~BIT4;    // set P2.4 output to '0'
                P2OUT |= BIT5;     // set P2.5 output to '1'
            }
            stopLED = 0;
            frequency = calculateFrequency(distance); // new blinking frequency
            TA1CCR0 = (uint16_t)(INITIAL_TIMER_PERIOD / (2 * frequency) - 1); // set new period
        }
        flag = 0;                  // reset flag
    }

    return 0;
}

/*void __attribute__ ((interrupt(TIMER0_A1_VECTOR))) CCR2ISR (void)
{
   static uint16_t start_time = 0;
   static uint16_t stop_time = 0;
   static uint8_t cnt = 0;
   static uint32_t sum = 0;


   if (TA0IV == TA0IV_TACCR2)  // check if the highest priority is CCR2 interrupt
   {
       if (TA0CCTL2 & CCI) // rising edge of an echo signal
       {
           start_time = TA0CCR2;
       }
       else // falling edge of an echo
       {
           stop_time = TA0CCR2;
           uint16_t delta = stop_time - start_time;
           sum += delta;
           cnt++;

           if (cnt >= SAMPLING_WINDOW)
           {
               flag = 1;
               measured_interval_sum = sum;
               sum = 0;
               cnt = 0;
           }
       }
   }
}*/

void __attribute__ ((interrupt(TIMER1_A0_VECTOR))) TA1CCR0ISR (void)
{
    if (!stopLED) {
       P2OUT ^= BIT4;  // toggle LED
       P2OUT ^= BIT5;
    }
    return;
}
