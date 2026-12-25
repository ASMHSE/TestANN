; ==================================================================================================
; Title:   ModeloMac.inc
; Author:  Héctor S. Enrique  @ March 2016
; Version: 1.0.0
;               1           hse October 2017
;               _muestraT & _muestraP
; Purpose:  General Model code - IntegAsm32 Light
; ==================================================================================================

DefineDD macro nombre , valor
	DefineVariable	@CatStr(  < >,DD35_ , &nombre ) , dword , &valor
	&nombre textequ <[xsi].DD35_&nombre>
endm

DefineR8 macro nombre , valor
	DefineVariable	@CatStr(  < >,R8_ , &nombre ) , REAL8 , &valor
	&nombre textequ <[xsi].R8_&nombre>
endm

DefineDD_ macro nombre , valor:=<0>
	DefineVariable	@CatStr(  < >,DD35_ , &nombre ) , dword , &valor
endm

DefineR8_ macro nombre , valor:=<0.0>
	DefineVariable	@CatStr(  < >,R8_ , &nombre ) , REAL8 , &valor
endm

	

; ——————————————————————————————————————————————————————————————————————————————————————————————————
