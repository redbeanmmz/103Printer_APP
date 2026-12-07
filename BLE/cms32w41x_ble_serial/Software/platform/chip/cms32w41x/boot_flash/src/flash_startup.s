
                PRESERVE8
                THUMB

                AREA    |.FLASH.BOOT|, CODE, READONLY

; flash_entry
                
flash_entry     PROC
                EXPORT  flash_entry
                IMPORT  __main
	
                LDR     R0, = __main
                BLX     R0
                ENDP

fault_handler	PROC
                EXPORT 	fault_handler		[WEAK]
                IMPORT  fault_irq_handler

                PUSH    {r4-r7}
                MRS     R0, MSP
                BL      fault_irq_handler
                ENDP


 ;User Initial Stack
                ;EXPORT  __user_initial_stackheap
;__user_initial_stackheap
;				BX      LR

                ALIGN

                END               
