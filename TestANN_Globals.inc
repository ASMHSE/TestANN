; ==================================================================================================
; Title:   TestANN_Globals.inc
; Author:  Héctor S. Enrique
; Version: 1.0.0
; Purpose: Test Tensor's Artificial Neural Networks
; History: Version 1.0.0, March 2027
; ==================================================================================================
include TestANN_Shared.inc

CStr szIcoName,   "ICON_APP" 
CStr szIcoEntry,  "ICON_ENTRY" 

%CStr szAboutText,"&ABOUT_TEXT", 13, 10, \ 
                  "Version &VER_PRODUCTVERSION_STR", 13, 10, \ 
                  "Designed with ObjAsm", 13, 10, \ 
                  "&COPYRIGHT", 13, 10, 13, 10, \ 
                  @CatStr(<!">, %BUILD_DATE_STR, \ 
                          <  -  Build: >, %BUILD_NUMBER, <->, %ASSEMBLER, <->, \
                          %TARGET_MODE_STR, <->, %TARGET_BITNESS, <!">)
TestANNID         equ     2000

hilofin dd 0

  
hRes$ dd 0
hResE$ dd 0
;for TestANN
; Frequents ----------------------------------------------------------------------
CStr formato1, "%10.2f"
dos   real8  2.0
diez  real8 10.0

tres       real8 3.0
menostres  real8 -3.0
seis       real8 6.0

    
gral1 real8 0.0

	CStr formato2,	"%3g"
	CStr formato84, "%8.2e"
	CStr formato102, "%12.2e"
	CStr formato5,  " %1.4e"
	;formato1 db	 ">%10.2f",0

	CStr nulo$	,	0
	CStr space$	,	"  ",0
	CStr crlf$	,	13, 10, 0
	CStr guion$	, 	"-", 0
	CStr tb$	,	9, 0	
	CStr colon$	, 	",", 0
	CStr comma$	, 	",", 0

