; G8RTOS_SchedulerASM.s
; Created: 2022-07-26
; Updated: 2022-07-26
; Contains assembly functions for scheduler.

	; Functions Defined
	.def G8RTOS_Start, PendSV_Handler

	; Dependencies
	.ref CurrentlyRunningThread, G8RTOS_Scheduler

	.thumb		; Set to thumb mode
	.align 2	; Align by 2 bytes (thumb mode uses allignment by 2 or 4)
	.text		; Text section

; Need to have the address defined in file
; (label needs to be close enough to asm code to be reached with PC relative addressing)
RunningPtr: .field CurrentlyRunningThread, 32 ; Stores address of "CurrentlyRunningThread", whose VALUE is the address of the tcb

; G8RTOS_Start
;	Sets the first thread to be the currently running thread
;	Starts the currently running thread by setting Link Register to tcb's Program Counter
G8RTOS_Start:
	.asmfunc

	; Disable interrupts
	CPSID I

	; CurrentlyRunningThread pts to first thread from Launch()
	LDR r0, RunningPtr ; r0 stores address of CurrentlyRunningThread
	LDR r1, [r0] ; r1 stores address of TCB
	LDR SP, [r1] ; Point CPU_SP at t0's SP

	; Restore context
	POP {R4-R11}
	POP {R0-R3}
	POP {R12}

	; Puts LR to PC
	ADD SP, SP, #4 ; Skip LR (garbage)
	POP {LR} ; Puts PC into LR so it can jump there when function ends
	ADD SP, SP, #4 ; Discard PSR (why?)

	; Enables Interrupts
	CPSIE I

	BX LR				;Branches to the first thread
	.endasmfunc

; PendSV_Handler
; - Performs a context switch in G8RTOS
; 	- Saves remaining registers into thread stack
;	- Saves current stack pointer to tcb
;	- Calls G8RTOS_Scheduler to get new tcb
;	- Set stack pointer to new stack pointer from new tcb
;	- Pops registers from thread stack
PendSV_Handler:
	.asmfunc

	; Disable Interrupts
	CPSID I

	; Save remaining registers
	PUSH {R4 - R11}

	; Grab value of CPU's SP into current TCB's SP (address)
	LDR r0, RunningPtr ; R0 stores address of CurrentlyRunningThread
	LDR r1, [r0] ; R1 stores address of tcb in interest
	STR SP, [r1] ; Stores CPU's SP into address of tcb in interest

	; Call G8RTOS_Scheduler
	PUSH {LR}
	BL G8RTOS_Scheduler
	POP {LR}

	; Set CPU's SP to next thread's SP
	LDR r0, RunningPtr ; R0 holds address of CurrentlyRunningThread
	LDR r1, [r0] ; R1 holds value of CurrentlyRunningThread (address of TCB)
	LDR r2, [r1] ; R2 holds value of thread's SP
	MOV SP, r2 ; CPU's SP holds thread's SP

	; Pop registers
	POP {R4 - R11}
	
	;enable interrupts
	CPSIE I

	; Branch to new thread
	BX LR

	.endasmfunc
	.align
	.end
