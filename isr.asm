;-------------------------------------------------------------------------------
; MSP430 Assembler Code Template for use with TI Code Composer Studio
;
;
;-------------------------------------------------------------------------------
            	.cdecls C,LIST,"msp430.h", "config.h"       	; Include device header file
;-------------------------------------------------------------------------------
				.ref	measured_interval_sum		; reference the global variable
				.ref    flag
				.ref 	start_time
			    .ref	stop_time
			    .ref	cnt
			    .ref 	sum
;-------------------------------------------------------------------------------
				.text
CCR2ISR			add.w	&TA0IV, PC				 	; set PC to go to wanted label
				reti								; vector 0 - no interrupt
				reti       						    ; vector 2: TA0CCR1
				jmp 	ccifg2_isr 					; vector 4: TA0CCR2
				reti        						; vector 6: TA0CCR3
				reti        						; vector 8: TA0CCR4
ccifg2_isr  	bit.w   #CCI, &TA0CCTL2         	; check CCI bit
				jnz 	rising_edge                 ; CCI = 1 -> echo rising edge
													; CCI = 0 -> echo falling edge
falling_edge	mov.w 	&TA0CCR2, &stop_time		; take stop_time value
				push.w 	R15							; save R15 value to stack
				mov.w 	&stop_time, R15
				sub.w 	&start_time, R15			; R15 = stop_time - start_time
				add.w  	R15, &sum					; sum += R15
				pop.w 	R15							; remove R15 from stack
			    adc.w   &(sum+2)
				inc.b 	&cnt						; cnt++
				cmp.b  	#SAMPLING_WINDOW, &cnt      ; check if cnt >= #SAMPLING_WINDOW
				jlo		done
				mov.b   #1, &flag					; set flag to 1
				mov.w   &sum, &measured_interval_sum	; measured_interval = sum
				mov.w   &(sum+2), &(measured_interval_sum+2)
				clr.w   &sum						; reset sum
    			clr.w   &(sum+2)
    			clr.b  	&cnt						; reset cnt
				reti
rising_edge		mov.w   &TA0CCR2, &start_time       ; take start_time value
done			reti
;-------------------------------------------------------------------------------
; Interrupt Vectors
;-------------------------------------------------------------------------------
            .sect   ".int52"                		; MSP430 TIMER0_A1_VECTOR
            .short  CCR2ISR
