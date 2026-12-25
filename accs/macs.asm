; ==================================================================================================
; Title:   mac.asm
; Author:  Héctor S. Enrique  @ March 2016
; Version: 1.0.0
; Purpose:  macros used in IntegAsm32 
; ==================================================================================================
ifndef no_math
; round to integer in current rounding mode
fslv_fnc_rndint macro
	;echo usando FPU rndint
	frndint
endm
default_fnc_dscptr2 <rndint>,nArgs=1,fpu=-1,x64=-1
endif

;	m21 macro var
;		mov var, 1
;	endm
	compvalR macro a1,a2
		Fld	a1
		fcomp a2
		fstsw ax
	endm

ifndef FP_LESSTHAN
	FP_LESSTHAN equ	01h
endif
ifndef FP_EQUALTO
	FP_EQUALTO	equ	40h
endif

f2f macro dest, orig
	fld		orig
	fstp	dest
endm

matrix macro x, y , xlarge
	 mov	eax , x
	 mov	ecx , xlarge
	 mul	ecx
	 add	eax, y
endm 
matrixh macro x, y , xlarge
	mov	eax , y
	 mov	ecx , xlarge
	 mul	ecx
	 add	eax, x
endm 

matrixd macro y , xlarge
	 mov	ecx , xlarge
	 mul	ecx
	 add	eax, y
endm 

; ——————————————————————————————————————————————————————————————————————————————————————————————————

;	String macros
;                 using MASM32 library


Textcr MACRO pz801
		invoke lstrcat, hRes$, addr pz801 
	endm
Textcd MACRO pz801
		invoke lstrcat, hRes$, <pz801> 
	endm

Textcrm MACRO items:VARARG
        LOCAL arg
        FOR arg,<items>
		 Textcr arg
        ENDM

    ENDM

TextcrOA MACRO pz801
		invoke StrCat, hRes$, addr pz801 
	endm
TextcdOA MACRO pz801
		invoke StrCat, hRes$, <pz801> 
	endm

TextcrmOA MACRO items:VARARG
        LOCAL arg
        FOR arg,<items>
		 TextcrOA arg
        ENDM
    ENDM

Text_cr MACRO res, pz801
		invoke lstrcat, &res, addr pz801 
	;DbgText "macro"
	endm
Text_cd MACRO res,pz801
		invoke lstrcat, &res, <pz801> 
	endm

Text_crm MACRO res, items:VARARG
        LOCAL arg
        FOR arg,<items>
	    Text_cr &res, arg
        ENDM
    ENDM


TextcrMW MACRO pz801
		invoke UnicodeStr, addr pz801, addr bufferW
		lea eax,  bufferW
		DbgStr eax
		invoke StrCatW, hRes$, addr bufferW 
	endm
TextcrW MACRO pz801
		;invoke UnicodeStr, addr pz801, addr bufferW
		invoke StrCatW, addr pz801, hRes$ 
	endm

TextcdW MACRO pz801
		invoke UnicodeStr, pz801, addr bufferW
		invoke StrCat, hRes$, addr bufferW 
	endm

TextcrmW MACRO items:VARARG
        LOCAL arg
        FOR arg,<items>
		 TextcrW arg
        ENDM
    ENDM



    ; ----------------------
    ; Switch/Case emulation
    ; ----------------------
    $casflg equ <>
    $casvar equ <>
    $casstk equ <>
    
    switch macro _var:req, _reg:=<eax>
        mov _reg, _var
        $casstk catstr <_reg>, <#>, $casflg, <#>, $casstk
        $casvar equ _reg
        $casflg equ <0>         ;; 0 = emit an .if, 1 an .elseif
    endm
    
    case macro _args:vararg     ;; like Pascal: case id1. id4 .. id8, lparam, ...
                                ;; does an or (case1 || case2 || case3...)
      $cas textequ <>
      irp $v, <_args>         ;; for each case
          t@ instr <$v>, <..> ;; range ?
          if t@               ;; yes
              $LB substr <$v>, 1, t@-1                  ;; lbound = left portion
              $LB catstr <(>, $casvar, <!>=>, $LB, <)>  ;; ($casvar >= lbound)
              $UB substr <$v>, t@+2                     ;; ubound = right portion
              $UB catstr <(>, $casvar, <!<=>, $UB, <)>  ;; ($casvar <= ubound)
              $t catstr <(>, $LB, <&&> , $UB,<)>        ;; (($casvar >= $lb) && ($casvar <= $ub))
          else    ;; no, it's a value (var/const)
              $t catstr <(>, $casvar, <==>, <$v>, <)>   ;; ($casvar == value)
          endif
          $cas catstr <|| >, $t, $cas                   ;; or this case w/ others
      endm
      $cas substr $cas, 3 ;; lose the extra "|| " in front
        ifidn $casflg, <0> ;; 0 = 1'st case
            % .if $cas ;; emit ".if"
        else ;; all others
            % .elseif $cas ;; emit ".elseif"
        endif
        $casflg equ <1> ;; NOT 1'st
    endm
    
    default macro _default:vararg
        .else
        _default
    endm
    
    endsw macro _cmd:vararg
        ifidn $casstk, <>
            .err <Endsw w/o Switch>
        else
            t@ instr $casstk, <#>
            $casvar substr $casstk, 1, t@-1
            $casstk substr $casstk, t@+1
            t@ instr $casstk, <#>
            $casflg substr $casstk, 1, t@-1
            ifidn $casstk, <#>
                $casstk equ <>
            else
                $casstk substr $casstk, t@+1
            endif
            .endif
        endif
    endm

  ; --------------------------------------------------
  ; equates for name and case variation in macro names
  ; --------------------------------------------------
    Case equ <case>
    CASE equ <case>
    Switch equ <switch>
    SWITCH equ <switch>

    Endsw equ <endsw>
    EndSw equ <endsw>
    ENDSW equ <endsw>

    Select equ <switch>
    ;; select equ <switch>
    SELECT equ <switch>

    Endsel equ <endsw>
    endsel equ <endsw>
    ENDSEL equ <endsw>

    Default equ <default>
    DEFAULT equ <default>

    CaseElse equ <default>
    Caseelse equ <default>
    CASEELSE equ <default>
    caseelse equ <default>


 
   
;######################################################
;	A wrapper to OCall
;	pushing register s before, ans poping after
;	ej:		invope <eax, ecx>, StrCat, addr [esi].salida, addr [esi].str_op
;			invope ecx, StrCat, addr [esi].salida, addr [esi].str_op
 
OCallp macro regis:REQ, params:VARARG
	local count
	
	argstr textequ <OCall >
	PushAll <regis>
	count = 0
	FOR param1, <params>
		if count eq 0
		   argstr CATSTR argstr, <param1>
			count = count+1 
		else
		  argstr CATSTR argstr, <,param1> 
		endif
	ENDM
	argstr
	PopAllRev <regis>      	
	endm
;######################################################
;	A wrapper to invoke 
;	pushing register s before, ans poping after
;	ej:		invope <eax, ecx>, StrCat, addr [esi].salida, addr [esi].str_op
;			invope ecx, StrCat, addr [esi].salida, addr [esi].str_op
 
invope macro regis:REQ, params:VARARG
	local count
	
	argstr textequ <invoke >
	PushAll <regis>
	count = 0
	FOR param1, <params>
		if count eq 0
		   argstr CATSTR argstr, <param1>
			count = count+1 
		else
		  argstr CATSTR argstr, <,param1> 
		endif
	ENDM
	argstr
	PopAllRev <regis>      	
	endm


; ——————————————————————————————————————————————————————————————————————————————————————————————————

;	Masm32 macros      (in macros.asm )
;                      perhaps minor modifications
;                      
; ——————————————————————————————————————————————————————————————————————————————————————————————————


;#######################################################
	; Return a register size in BYTES or  *
	; 0 if the argument is not a register *
	; *************************************
    regsize MACRO item
      LOCAL rval,ln
      rval = 0
      ln SIZESTR <item>
    
      IF ln EQ 2
        goto two
      ELSEIF ln EQ 3
        goto three
      ELSEIF ln EQ 4
        goto four
      ELSEIF ln EQ 5
        goto five
      ELSEIF ln EQ 6
        goto six
      ELSEIF ln EQ 8
        goto eight
      ELSE
        goto notreg
      ENDIF
    
    :two
      for arg,<al,ah,bl,bh,cl,ch,dl,dh>
        IFIDNI <arg>,<item>
          rval = 1
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
    
      for arg,<ax,bx,cx,dx,sp,bp,si,di>
        IFIDNI <arg>,<item>
          rval = 2
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
      goto notreg
    
    :three
      for arg,<eax,ebx,ecx,edx,esp,ebp,esi,edi>
        IFIDNI <arg>,<item>
          rval = 4
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
    
      for arg,<st0,st1,st2,st3,st4,st5,st6,st7>
        IFIDNI <arg>,<item>
          rval = 10
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
    
      for arg,<mm0,mm1,mm2,mm3,mm4,mm5,mm6,mm7>
        IFIDNI <arg>,<item>
          rval = 8
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
      goto notreg
    
    :four
      for arg,<xmm0,xmm1,xmm2,xmm3,xmm4,xmm5,xmm6,xmm7>
        IFIDNI <arg>,<item>
          rval = 16
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
      goto notreg
    
    :five
      for arg,<mm(0),mm(1),mm(2),mm(3),mm(4),mm(5),mm(6),mm(7)>
        IFIDNI <arg>,<item>
          rval = 8
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
    
      for arg,<st(0),st(1),st(2),st(3),st(4),st(5),st(6),st(7)>
        IFIDNI <arg>,<item>
          rval = 10
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
      goto notreg
    
    :six
      for arg,<xmm(0),xmm(1),xmm(2),xmm(3),xmm(4),xmm(5),xmm(6),xmm(7)>
        IFIDNI <arg>,<item>
          rval = 16
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF
      
    :eight
      for arg,<edx::eax,ecx::ebx>
        IFIDNI <arg>,<item>
          rval = 8
          EXITM
        ENDIF
      ENDM
      IF rval NE 0
        EXITM %rval
      ENDIF  
    
    :notreg
      EXITM %rval
    ENDM

;---------------------------------------------------

    issize MACRO var:req, bytes:req
        LOCAL rval
        rval = regsize(var) 
        IFE rval ; if not a register use SIZE 
            IF SIZE var EQ bytes
                EXITM <1>
            ELSE
                EXITM <0>
            ENDIF
        ELSE   ; it's a register       
            IF rval EQ bytes
                EXITM <1>        
            ELSE
                EXITM <0>
            ENDIF    
        ENDIF
    ENDM

    real8$ MACRO r8value:req
        LOCAL buffer
        .data?
            buffer CHR 320 dup(?)
        IFNDEF r8fmt    
        .data    
            ;CStr r8fmt  ," !%lf"
            CStr r8fmt  ," %1.4e"
        ENDIF    
        .code
            mov    buffer[0], 0
         IFNDEF __UNICODE__
		   invoke crt_sprintf, ADDR buffer, ADDR r8fmt, r8value
         ELSE
		   invoke crt_swprintf, ADDR buffer, ADDR r8fmt, r8value
	ENDIF	   
     ;       invoke crt_vswprintf, ADDR buffer, ADDR r8fmt, r8value
		
       ;lea eax, buffer
        ;EXITM <eax>
        EXITM <offset buffer>
    ENDM
real8b$ MACRO r8value:req
        LOCAL buffer
        .data?
            buffer CHR 320 dup(?)
        IFNDEF r8fmt    
        .data    
            ;CStr r8fmt  ," !%lf"
            CStr r8fmt  ," %4.2f"
        ENDIF    
        .code
            mov    buffer[0], 0
         IFNDEF __UNICODE__
		   invoke crt_sprintf, ADDR buffer, ADDR r8fmt, r8value
         ELSE
		   invoke crt_swprintf, ADDR buffer, ADDR r8fmt, r8value
	ENDIF	   
     ;       invoke crt_vswprintf, ADDR buffer, ADDR r8fmt, r8value
		
       ;lea eax, buffer
        ;EXITM <eax>
        EXITM <offset buffer>
    ENDM


    ireal8$ MACRO r8value:req
        LOCAL buffer
        .data?
            buffer CHR 320 dup(?)
        IFNDEF r8fmt    
        .data    
            r8fmt  CHR "%lf", 0
        ENDIF    
        .code
            IFE issize(r8value, 8)
                echo ------------------------
                echo real8$ - requires REAL8
                echo ------------------------
                .ERR
            ENDIF            
            mov    buffer[0], 0
	        fld        &r8value
	        invoke St0ToStr, addr buffer, 0, 8, f_NOR or f_TRIM
	        fUnload
	    EXITM <OFFSET buffer>
    ENDM

freal8$ macro valor:req;, pos1:req, pos2:req, tipo:req

    fld valor
    invoke St0ToStr, addr buffer, 8, 2, 0
    fstp st
endm
;	CStr formato1,	" %10.2f"
;	CStr formato2,	"%3g"
;	CStr formato4,	" %10.4f"

;	formato1 db	" %10.2f",0
;	formato2 db "%3g",0
;	formato4 db " %10.4f",0

f4real8$ macro valor
    IFNDEF __UNICODE__
		invoke crt_sprintf, addr buffer, addr formato4, valor
	ELSE
		invoke crt_swprintf, addr buffer, addr formato4, valor
	ENDIF
endm


   sdword$ MACRO sdwordvalue:req
    IFNDEF __UNICODE__
            invoke crt_sprintf, ADDR buffer, ADDR sdfmt, sdwordvalue
    ELSE
            invoke crt_swprintf, ADDR buffer, ADDR sdfmt, sdwordvalue
    ENDIF
    ENDM
 
; ----------------------------------------------


u4dword$ MACRO udwordvalue:req
        ;; unsigned dword
        LOCAL udtmp
         .data?
            udtmp  DWORD ?
           ; buffer CHR  12 dup(?)
        IFNDEF udfmt    
        .data    
        	CStr udfmt , "%lu", 0
        ENDIF    
        .code
		mov    buffer, 0
        IFNDEF __UNICODE__
	        	invoke crt_sprintf, ADDR buffer, ADDR udfmt, udwordvalue
		ELSE
	        	invoke crt_swprintf, ADDR buffer, ADDR udfmt, udwordvalue
		ENDIF
	        ;EXITM <OFFSET buffer>
ENDM

      remove$ MACRO src,substr
        IFDEF __UNICODE__
          invoke ucRemove,reparg(src),reparg(src),reparg(substr)
          EXITM <eax>
        ENDIF
        invoke szRemove,reparg(src),reparg(src),reparg(substr)
        EXITM <eax>
      ENDM

   a2sd MACRO pStr:req
        LOCAL sd
        .data 
           sd SDWORD 0    
        IFNDEF sdfmt   
        .const
            sdfmt BYTE "%d",0
        ENDIF    
        .code
        invoke crt_sscanf, pStr, ADDR sdfmt, ADDR sd
        EXITM <OFFSET sd>
    ENDM   
   ; ----------------------------------------------
    a2r8 MACRO pStr:req
        LOCAL r8
        .data
          align 8
          r8 REAL8 0.0
        IFNDEF r8fmt   
        .const
            r8fmt BYTE "%lf",0
        ENDIF
        .code
        invoke crt_sscanf, pStr, ADDR r8fmt, ADDR r8 
        EXITM <OFFSET r8>
    ENDM   
    ;--------------------------------------------
sdd$ MACRO sdwordvalue:req
    ;; signed dword
    LOCAL buffer
    .DATA?
         buffer BYTE   12 dup(?)
    IFNDEF sdfmt   
    .DATA   
        sdfmt BYTE "%ld", 0
    ENDIF   
    .CODE
        mov    buffer[0], 0
        INVOKE 	crt_sprintf, ADDR buffer, ADDR sdfmt, sdwordvalue
        EXITM <OFFSET buffer>
ENDM

    ; ----------------------------------------------
   
    xdword10$ MACRO xdwordvalue:req
        ;; unsigned hex dword
        LOCAL buffer, xdtmp
        .data?
            xdtmp  DWORD ?
            buffer BYTE  12 dup(?)
        IFNDEF xdfmt    
        .data    
            xdfmt BYTE "06X", 0
        ENDIF    
        .code
;            IFE issize(xdwordvalue, 4)
 ;               echo ------------------------
  ;              echo xdword$ - requires DWORD
   ;             echo ------------------------
    ;        ENDIF        
            mov    buffer[0], 0
            invoke crt_sprintf, ADDR buffer, ADDR xdfmt, xdwordvalue 
            EXITM <OFFSET buffer>
    ENDM
    
    ; ----------------------------------------------
    ;---------------------------------------
    h2ud MACRO pStr:req
        LOCAL ud
        .data 
            ud DWORD 0    
        IFNDEF xdfmt   
        .const
            xdfmt BYTE "%X",0
        ENDIF 
        .code
        invoke crt_sscanf, pStr, ADDR xdfmt, ADDR ud
        EXITM <OFFSET ud>    
    ENDM   

      FP8 MACRO value
        LOCAL vname
        .data
        align 4
          vname REAL8 value
        .code
        EXITM <vname>
      ENDM

	comment * ------------------------------------------------
    The following 2 macros are for general purpose memory
    allocation where fine granularity in memory is required
    or where the memory attribute "execute" is useful.
    ------------------------------------------------------ *

HIWORD	MACRO   bigword	;; Retrieves the high word from double word argument

	mov	ebx,bigword
	shr	ebx,16		;; Shift 16 for high word to set to high word
				
	ENDM

      alloc MACRO bytecount
        invoke GlobalAlloc,GMEM_FIXED or GMEM_ZEROINIT,bytecount
        EXITM <eax>
      ENDM
      
      ifndef OBJASM
      free MACRO hmemory
        invoke GlobalFree,hmemory
      ENDM
      endif

  ; -----------------------------------------------------------
  ; This macro replaces quoted text with a DATA section OFFSET
  ; and returns it in OFFSET "name" format. It is used by other
  ; macros that handle optional quoted text as a parameter.
  ; NOTE that while this macro behaves identically on single
  ; byte characters, it now supports 2 byte characters if the
  ; __UNICODE__ equate is set.
  ; -----------------------------------------------------------
    reparg MACRO arg
      LOCAL nustr
      LOCAL quot
        quot SUBSTR <arg>,1,1
      IFIDN quot,<">                ;; if 1st char = "

        IFNDEF __UNICODE__
          .data
            nustr db arg,0          ;; write arg to .DATA section
          .code
          EXITM <OFFSET nustr>      ;; append name to OFFSET operator
        ELSE
          EXITM <uni$(arg)>         ;; use the "uni$()" macro
        ENDIF

      ELSE
        EXITM <arg>                 ;; else return arg
      ENDIF
    ENDM

    lineout$ MACRO source,buffer,spos,op_crlf
      invoke writeline,reparg(source),buffer,spos,op_crlf
      EXITM <eax>
    ENDM

; ************************************************************
    ;                     File Output macros                     *
    ;                                                            *
    ; 3 versions are presented here.                             *
    ;                                                            *
    ; 1. OutputFile     determined by the __UNICODE__ equate.    *
    ; 2. OutputFileA    ASCII only version                       *
    ; 3. OutputFileW    UNICODE only version                     *
    ;                                                            *
    ; If you specify either the ASCII or UNICODE version of the  *
    ; macro you must match the text type for the file name       *
    ; to the macro being called.                                 *
    ;                                                            *
    ; For ASCII use the "ascii()" macro.                         *
    ; for UNICODE use either the "uni$()" or the "uc$()" macro.  *
    ;                                                            *
    ; If you are providing an address instead of a literal       *
    ; string, the text must be in the matching format for either *
    ; ASCII or UNICODE.                                          *
    ;                                                            *
    ; ************************************************************

      OutputFileA MACRO lpFile,lpMem,lof
        invoke write_disk_file,reparg(lpFile),lpMem,lof
        EXITM <eax>
      ENDM

      OutputFileW MACRO lpFile,lpMem,lof
        invoke write_disk_fileW,reparg(lpFile),lpMem,lof
        EXITM <eax>
      ENDM
      

      OutputFile MACRO lpFile,lpMem,lof
        IFNDEF __UNICODE__
          invoke write_disk_file,reparg(lpFile),lpMem,lof
          EXITM <eax>
        ENDIF
        invoke write_disk_fileW,reparg(lpFile),lpMem,lof
        EXITM <eax>
      ENDM

  len MACRO lpString
        IFNDEF __UNICODE__
          invoke szLen,reparg(lpString)
        ELSE
          invoke ucLen,reparg(lpString)
        ENDIF
        EXITM <eax>
      ENDM



; ——————————————————————————————————————————————————————————————————————————————————————————————————

;	ObjAsm32      (specific macros for )


; ——————————————————————————————————————————————————————————————————————————————————————————————————

 
; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Macro:      LoadObjectsD
; Purpose:    LoadsObjects adptation, used if lib and inc are not in same folder.
; Arguments:  Arg1: Library path.
;             Arg2: Include path.
;             Arg3: Object file name.
  
LoadObjectsD macro pathLib, pathInc, FileName
	ifnb <FileName>
		IMPLEMENT = FALSE
	      	includelib &pathLib&&FileName.lib                        ;;Load library
	        ;%echo &pathInc&&FileName.inc
	        include &pathInc&&FileName.inc
		IMPLEMENT = TRUE
	endif
endm

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Macro:      CopiaObjeto
; Purpose:    Output a specified wide string on the debug device.
; Arguments:  Arg1: Object class.
;             Arg2: Destination object.
;             Arg3: Source object.

CopiaObjeto1 macro tipo_de_objeto, ObjectDest, ObjectOrig

	push esi
	
		cld
		mov edi, &ObjectDest;[Dest]
		add edi , 16
		mov esi, &ObjectOrig
		add esi, 16
		;mov ecx , sizeof TPL_&tipo_de_objeto;[ln]
		mov ecx , sizeof &tipo_de_objeto;[ln]
		;DbgDec ecx
    	sub ecx , 16
    	rep movsb

	pop esi
endm

CopiaObjeto macro tipo_de_objeto, ObjectDest, ObjectOrig

	push esi
	cld
	mov edi, &ObjectDest;[Dest]
	add edi, 4 * @WordSize
	mov esi, &ObjectOrig
	add esi, 4 * @WordSize
		;mov ecx , sizeof TPL_&tipo_de_objeto;[ln]
	$$SizetoCopy = sizeof( &tipo_de_objeto) - 4 * @WordSize
	mov ecx , $$SizetoCopy/@WordSize;[ln]
	if @WordSize eq 8
        rep movsq                                       ;;Copy all possible QWORDs
        if ($$SizetoCopy and 4) eq 4
          movsd
        endif
	else
		if $$SizetoCopy ge 4
	    	rep movsd                                       ;;Copy all possible DWORDs
    	endif
    endif
    if ($$SizetoCopy and 2) eq 2
        movsw
    endif
    if ($$SizetoCopy and 1) eq 1
        movsb
    endif
  
	pop esi
endm

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Macro:      CargaStruct
; Purpose:    Output a specified wide string on the debug device.
; Arguments:  Arg1: Structure.
;             Arg2: Destination structure.
;             Arg3: Source structure.

		CargaStruct1 macro tipo_de_objeto, ObjectDest, ObjectOrig
			
			push esi
			
   				cld
				mov edi, &ObjectDest;[Dest]
        		mov esi, &ObjectOrig
        		mov ecx , sizeof &tipo_de_objeto;[ln]
	          	rep movsb
		
			pop esi
		endm

		CargaStruct macro tipo_de_objeto, ObjectDest, ObjectOrig
			
			push esi
			
			cld
			mov edi, &ObjectDest;[Dest]
    		mov esi, &ObjectOrig
			$$SizetoCopy = sizeof( &tipo_de_objeto)
			
			if $$SizetoCopy ge 4
				mov ecx , $$SizetoCopy/@WordSize;[ln]
				if @WodSize eq 8
					if $$SizetoCopy ge 8
			        	rep movsq
			        endif                                       ;;Copy all possible QWORDs
			        if ($$SizetoCopy and 4) eq 4
			          movsd
			        endif
				else
			    	rep movsd                                       ;;Copy all possible DWORDs
		    	endif
		    endif
		    if ($$SizetoCopy and 2) eq 2
		        movsw
		    endif
		    if ($$SizetoCopy and 1) eq 1
		        movsb
		    endif
		
			pop esi
		endm


; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Macro:      DbgStrWFloat
; Purpose:    Output a specified wide string and a floating number on the debug device.
; Arguments:  Arg1: Wide string.
;             Arg3: Floating number.
;             Arg2: Additional information.
;             Arg3: Destination Window Name address.

DbgStrWFloat macro Var:req, Num:req, InfoText, Dest
    if DEBUGGING
 
       ??DbgDataSize = $GetSize(Num)
      if (??DbgDataSize ne 4) and (??DbgDataSize ne 8)
        .err <wrong argument>
      else
	 
	      DbgSaveContext
	      DbgSetDestWnd Dest
	      if (type(Var) eq 4)  or (type(Var) eq 0)
	        	mov ebx, Var
	      else
	        	lea ebx, Var
	      endif
	      invoke EnterCriticalSection, offset DbgCritSect
	
	      if type(Var) eq 4
	        	invoke DbgOutTextA, $OfsCStrA($Esc("&Var& -\] ")), \
	                           $RGB(200,201,202), DBG_EFFECT_NORMAL, ??DbgDstWnd
	      else
	        	invoke DbgOutTextA, $OfsCStrA("&Var& = "), \
	                           $RGB(200,201,202), DBG_EFFECT_NORMAL, ??DbgDstWnd
	      endif
	      invoke DbgOutTextW, ebx, $RGB(0,0,255), DBG_EFFECT_NORMAL, ??DbgDstWnd
	
	
        if (opattr Num) and 00010000b
          push Num                                  ;;In case that the float is in a register
        endif
        sub esp, FPU_CONTEXT_SIZE                   ;;Reserve FPU storage. Keep stack aligned!
        fnsave [esp]
        if (opattr Num) and 00010000b
          fld REAL4 ptr [esp + FPU_CONTEXT_SIZE]
        else
          fld Num
        endif
        mov edi, esp
        sub esp, DBG_FLOAT_BUFFERSIZE               ;;Reserve a buffer for the number
        mov esi, esp                                ;; Keep stack aligned!
        invoke St0ToStrA, esi, 0, DBG_FLOAT_RESOLUTION, 1
    ;    invoke EnterCriticalSection, offset DbgCritSect
        invoke DbgOutTextA, $OfsCStrA("  =  "),$RGB(200,201,202), DBG_EFFECT_NORMAL, ??DbgDstWnd
        invoke DbgOutTextA, esi,$RGB(200,201,202), DBG_EFFECT_NORMAL, ??DbgDstWnd
        add esp, DBG_FLOAT_BUFFERSIZE               ;;Restore stack
        frstor [edi]
        if (opattr Num) and 00010000b
          add esp, FPU_CONTEXT_SIZE + 4             ;;Restore stack
        else
          add esp, FPU_CONTEXT_SIZE                 ;;Restore stack
        endif
	
	      DbgShowTxtInfo InfoText, ??DbgDstWnd
	      DbgShowSrcInfo ??DbgDstWnd
	      invoke LeaveCriticalSection, offset DbgCritSect
	      DbgLoadContext
      endif
    
    endif
    
endm

SDLL_AppenddH macro ParentReg:req, ChildObj:req, ChildReg:req, AuxReg:req

	.if [ParentReg].Items.SDLL_SENTINEL.pFirstItem == NULL
		mov [ParentReg].Items.SDLL_SENTINEL.pFirstItem, ChildReg
   	 	mov [ParentReg].Items.SDLL_SENTINEL.pLastItem, ChildReg
	.else
      	SetObject AuxReg, ChildObj, [ParentReg].Items.SDLL_SENTINEL.pLastItem
	  	mov 	[AuxReg].cadena.SDLL_ITEM.pNextItem , ChildReg
		SetObject ChildReg, ChildObj, ChildReg
		mov		[ChildReg].cadena.SDLL_ITEM.pPrevItem, AuxReg
		mov		[ParentReg].Items.SDLL_SENTINEL.pLastItem, ChildReg
   	.endif
endm

SDLL_InsertLasttH macro ParentReg:req, Sentinel:req, ChildObj:req, ChildReg:req, Chain:req, AuxReg:req

		.if [ParentReg].&Sentinel.SDLL_SENTINEL.pFirstItem == NULL
			mov [ParentReg].&Sentinel.SDLL_SENTINEL.pFirstItem, ChildReg
	   	 	mov [ParentReg].&Sentinel.SDLL_SENTINEL.pLastItem, ChildReg
		.else
	      	SetObject AuxReg, ChildObj,[ParentReg].&Sentinel.SDLL_SENTINEL.pLastItem
		  	mov [AuxReg].&Chain.SDLL_ITEM.pNextItem , ChildReg
			SetObject ChildReg, ChildObj, ChildReg
			mov	[ChildReg].&Chain.SDLL_ITEM.pPrevItem, AuxReg
			mov	[ParentReg].&Sentinel.SDLL_SENTINEL.pLastItem, ChildReg
	   	.endif
endm

SDLL_DoneH macro ParentReg:req, Sentinel:req, ChildObj:req, ChildReg:req, Chain:req;, AuxReg:req
		push ParentReg	
		mov ChildReg, [ParentReg].&Sentinel.SDLL_SENTINEL.pFirstItem
		.while ChildReg != NULL
	  		assume ChildReg: ptr &ChildObj
	 		push [ChildReg].&Chain.SDLL_ITEM.pNextItem   ;Preserve address of next node
	  		push	ChildReg
	  			OCall ChildReg::&ChildObj.Done
	  		pop		ChildReg
	  		MemFree   ChildReg	;Free the linked node
	  		pop	ChildReg			;Restore address of next node
		.endw
		pop ParentReg
endm
;---------------------------------------------------------------------------
; ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤

  ; -------------
  ; expand prefix
  ; -------------
    expand_prefix MACRO txtitm
      LOCAL prefix1,wrd,nu,varname

      prefix1 SUBSTR <txtitm>,1,1

   ;; usable characters are "&" "*" "@" "#" "?" "^" "~" "`" "/"

        IFIDN prefix1,<&>                   ;; reference operator
          nu SUBSTR <txtitm>,2
          wrd CATSTR <ADDR >,nu
          EXITM <wrd>
        ENDIF

        IFIDN prefix1,<*>                   ;; indirection operator
          nu SUBSTR <txtitm>,2
          .data?
            varname dd ?
          .code
          push ebx
          mov ebx, nu
          mov ebx, [ebx]                    ;; dereference variable in EBX
          mov varname, ebx
          pop ebx
          EXITM <varname>
        ENDIF

      EXITM <txtitm>                        ;; exit with original argument
    ENDM

  ; ----------------------------------------------------------------
  ; invoke enhancement. Add quoted text support to any procedure
  ; or API call by using this macro instead of the standard invoke.
  ; LIMITATION : quoted text must be plain text only, no ascii 
  ; values or macro reserved characters IE <>!() etc ..
  ; use chr$() or cfm$() for requirements of this type.
  ; ----------------------------------------------------------------
    fn MACRO FuncName:REQ,args:VARARG
      p@arg equ <invoke FuncName>           ;; construct invoke and function name
      FOR var,<args>                        ;; loop through all arguments
        p@arg CATSTR p@arg,<,expand_prefix(reparg(var))>   ;; replace quotes and append p@arg
      ENDM
      p@arg                                 ;; write the invoke macro
    ENDM

  ; ------------------------------------------------
  ; Function return value version of the above macro
  ; ------------------------------------------------
    rv MACRO FuncName:REQ,args:VARARG
      the@arg equ <invoke FuncName>         ;; construct invoke and function name
      FOR var,<args>                        ;; loop through all arguments
        the@arg CATSTR the@arg,<,expand_prefix(reparg(var))>   ;; replace quotes and append the@arg
      ENDM
      the@arg                               ;; write the invoke macro
      EXITM <eax>                           ;; EAX as the return value
    ENDM

  ; ---------------------------------------------------
  ; The two following versions support C style escapes.
  ; ---------------------------------------------------
    fnc MACRO FuncName:REQ,args:VARARG
      the@arg equ <invoke FuncName>         ;; construct invoke and function name
      FOR var,<args>                        ;; loop through all arguments
        the@arg CATSTR the@arg,<,expand_prefix(cfm$(var))> ;; replace quotes and append the@arg
      ENDM
      the@arg                               ;; write the invoke macro
    ENDM

    rvc MACRO FuncName:REQ,args:VARARG
      the@arg equ <invoke FuncName>         ;; construct invoke and function name
      FOR var,<args>                        ;; loop through all arguments
        the@arg CATSTR the@arg,<,expand_prefix(cfm$(var))> ;; replace quotes and append the@arg
      ENDM
      the@arg                               ;; write the invoke macro
      EXITM <eax>                           ;; EAX as the return value
    ENDM

; ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤


  ; ¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤

    arralloc$ MACRO member_count        ;; create a new empty array
      EXITM <rv(arralloc,member_count)>
    ENDM

    arrealloc$ MACRO arr,cnt            ;; change the size of an existing array
      EXITM <rv(arrealloc,arr,cnt)>
    ENDM

    arrfree$ MACRO arr                  ;; destroy an array freeing all of the memory it uses
      EXITM <rv(arrfree,arr)>
    ENDM

  ; ¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤

    arrset$ MACRO arr,indx,ptxt         ;; write text data to an array member
      EXITM <rv(arrset,arr,indx,reparg(ptxt))>
    ENDM

    arrbin$ MACRO arr,indx,psrc,lsrc    ;; write binary data to an array member
      EXITM <rv(arrbin,arr,indx,psrc,lsrc>)
    ENDM

    arrtxt$ MACRO ptxt                  ;; load multiline text buffer into array
      EXITM <rv(arrtxt,ptxt)>
    ENDM

    arrfile$ MACRO file_name            ;; load multiline text file into array
      EXITM <rv(arrfile,reparg(file_name))>
    ENDM

  ; ¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤

    arrget$ MACRO arr,indx              ;; get the address of an array member
      EXITM <rv(arrget,arr,indx)>
    ENDM

    arrcnt$ MACRO arr                   ;; get the stored member count
      EXITM <rv(arrcnt,arr)>
    ENDM

    arrlen$ MACRO arr,indx              ;; get the stored length of a single member
      EXITM <rv(arrlen,arr,indx)>
    ENDM

    arrtotal$ MACRO arr,crlf            ;; calculate entire array storage
      EXITM <rv(arrtotal,arr,crlf)>     ;; with or without trailing CRLF
    ENDM

; ¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤

    arr2file$ MACRO arr,ptxt            ;; write array to text file with CRLF line termination
      EXITM <rv(arr2file,parr,reparg(ptxt))>    ;; returning written file length
    ENDM

    arr2mem$ MACRO arr,pmem             ;; binary write array to memory with
      EXITM <rv(arr2mem,arr,pmem)>      ;; no trailing CRLF
    ENDM

    arr2text$ MACRO arr,pmem            ;; write array to text buffer
      EXITM <rv(arr2text,arr,pmem)>
    ENDM

; ¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤

    arrtrunc$ MACRO arr,indx            ;; truncate an existing array
      EXITM <rv(arrtrunc,arr,indx)>
    ENDM

    arrextnd$ MACRO arr,indx            ;; extend an existing array
      EXITM <rv(arrextnd,arr,indx)>
    ENDM

; ¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤=÷=¤

DefineDD_ macro nombre , valor:=<0>
	DefineVariable	@CatStr(  < >, &nombre ) , dword , &valor
endm

DefineR8_ macro nombre , valor:=<0.0>
	DefineVariable	@CatStr(  < >, &nombre ) , REAL8 , &valor
endm

ConstanR8 equ DefineR8



    a2d MACRO pVar:req, pStr:req
        IFNDEF sdfmt   
        .const
            sdfmt BYTE "%d",0
        ENDIF    
        .code
        invoke crt_sscanf, pStr, ADDR sdfmt, ADDR pVar
    ENDM   



    ; ************************************************************
    ;                      File Input macros                     *
    ;                                                            *
    ; 3 versions are presented here.                             *
    ;                                                            *
    ; 1. InputFile      determined by the __UNICODE__ equate.    *
    ; 2. InputFileA     ASCII only version.                      *
    ; 3. InputFileW     UNICODE only version.                    *
    ;                                                            *
    ; NOTE: With the address returned by InputFile that contains *
    ; the data in the file, it must be deallocated using the API *
    ; function GlobalFree() or the macro "free".                 *
    ; EXAMPLE: invoke GlobalFree,pMem                            *
    ;                                                            *
    ; If you specify either the ASCII or UNICODE version of the  *
    ; macro you must match the text type for the file name       *
    ; to the macro being called.                                 *
    ;                                                            *
    ; For ASCII use the "ascii()" macro.                         *
    ; for UNICODE use either the "uni$()" or the "uc$()" macro.  *
    ;                                                            *
    ; If you are providing an address instead of a literal       *
    ; string, the text must be in the matching format for either *
    ; ASCII or UNICODE.                                          *
    ;                                                            *
    ; ************************************************************

      InputFileA MACRO lpFile
      ;; ----------------------------------------------------------
      ;; The untidy data? names are to avoid duplication in normal
      ;; code. The two values are reused by each call to the macro
      ;; ----------------------------------------------------------
        IFNDEF ipf@@flagA           ;; if the flag is not defined
          .data?
            ipf@__@mem@__@PtrA dd ? ;; write 2 DWORD variables to
            ipf@__file__@lenA dd ?  ;; the uninitialised data section
          .code
          ipf@@flagA equ <1>        ;; define the flag
        ENDIF

        invoke read_disk_file, addr lpFile,
               ADDR ipf@__@mem@__@PtrA,
               ADDR ipf@__file__@lenA
  		if 0
        invoke read_disk_file,reparg(lpFile),
               ADDR ipf@__@mem@__@PtrA,
               ADDR ipf@__file__@lenA
		endif
        mov ecx, ipf@__file__@lenA   ;; file length returned in ECX
        mov eax, ipf@__@mem@__@PtrA  ;; address of memory returned in EAX
        EXITM <eax>
      ENDM

      InputFileW MACRO lpFile
      ;; ----------------------------------------------------------
      ;; The untidy data? names are to avoid duplication in normal
      ;; code. The two values are reused by each call to the macro
      ;; ----------------------------------------------------------
        IFNDEF ipf@@flagW           ;; if the flag is not defined
          .data?
            ipf@__@mem@__@PtrW dd ? ;; write 2 DWORD variables to
            ipf@__file__@lenW dd ?  ;; the uninitialised data section
          .code
          ipf@@flagW equ <1>        ;; define the flag
        ENDIF

        invoke read_disk_fileW,reparg(lpFile),
               ADDR ipf@__@mem@__@PtrW,
               ADDR ipf@__file__@lenW

        mov ecx, ipf@__file__@lenW  ;; file length returned in ECX
        mov eax, ipf@__@mem@__@PtrW ;; address of memory returned in EAX
        EXITM <eax>
      ENDM

InputFileAX MACRO lpFile ; es la dirección
      ;; ----------------------------------------------------------
      ;; The untidy data? names are to avoid duplication in normal
      ;; code. The two values are reused by each call to the macro
      ;; ----------------------------------------------------------
        IFNDEF ipf@@flagA           ;; if the flag is not defined
          .data?
            ipf@__@mem@__@PtrA dd ? ;; write 2 DWORD variables to
            ipf@__file__@lenA dd ?  ;; the uninitialised data section
          .code
          ipf@@flagA equ <1>        ;; define the flag
        ENDIF

        invoke read_disk_fileA, lpFile,
               ADDR ipf@__@mem@__@PtrA,
               ADDR ipf@__file__@lenA
  		if 0
        invoke read_disk_file,reparg(lpFile),
               ADDR ipf@__@mem@__@PtrA,
               ADDR ipf@__file__@lenA
		endif
        mov ecx, ipf@__file__@lenA   ;; file length returned in ECX
        mov eax, ipf@__@mem@__@PtrA  ;; address of memory returned in EAX
        EXITM <eax>
      ENDM

      InputFile MACRO lpFile
        IFNDEF __UNICODE__
          EXITM <InputFileA(lpFile)>
        ENDIF
        EXITM <InputFileW(lpFile)>
      ENDM

 ; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Macro:      VirtualEvent
; Purpose:    This is a shortcut for VirtualMethod and Event macros.
; Arguments:  Arg1: Method name.
;             Arg2: EventID list, like WM_CLOSE.

ReVirtualEvent macro MName:req, Events:vararg
    RedefineMethod MName, WPARAM, LPARAM
    ;DefineEvent MName, Events
endm
	sonar5 macro
		invoke MessageBeep, MB_ICONQUESTION	;ystemQuestion
	endm

    ; ---------------------
    ; literal string MACRO
    ; ---------------------
      literal MACRO quoted_text:VARARG
        LOCAL local_text
        .data
          local_text db quoted_text,0
        ;align 4
        .code
        EXITM <local_text>
      ENDM
		literal2 MACRO quoted_text:VARARG
        LOCAL local_text
        .const
          local_text db quoted_text,0
        ;align 4
        .data
        EXITM <local_text>
      ENDM
    ; --------------------------------
    ; string address in INVOKE format
    ; --------------------------------
      SADD MACRO quoted_text:VARARG
        EXITM <ADDR literal(quoted_text)>
      ENDM
    ; --------------------------------
    ; string OFFSET for manual coding
    ; --------------------------------
      CTXT MACRO quoted_text:VARARG
        EXITM <offset literal(quoted_text)>
      ENDM
		;TXT MACRO quoted_text:VARARG
        ;	EXITM <offset literal2(quoted_text)>
      	;ENDM

    ; -----------------------------------------------------
    ; string address embedded directly in the code section
    ; -----------------------------------------------------
      CADD MACRO quoted_text:VARARG
        LOCAL vname,lbl
          jmp lbl
            vname db quoted_text,0
          ;align 4
          lbl:
        EXITM <ADDR vname>
      ENDM

IncAPI macro FileName
    ifnb <FileName>
%     Includelib &FileName&.lib                ;;Load library
%     Include &FileName&.inc                    ;;Load interfaceing file
    endif
endm

IncAPIs macro FN0, FN1, FN2, FN3, FN4, FN5, FN6, FN7, FN8, FN9
    IncAPI FN0
    IncAPI FN1
    IncAPI FN2
    IncAPI FN3
    IncAPI FN4
    IncAPI FN5
    IncAPI FN6
    IncAPI FN7
    IncAPI FN8
    IncAPI FN9
endm

DbgDecs macro regis:VARARG
	For item,<regis>
		DbgDec item 
	Endm
endm

if 1
    ; ej  aperturaFile htablon, "tablon01.txt"
    aperturaFile macro pfile, pname
    .data
      &pfile dd 0
      nfile db @CatStr( < >, &pname,<, 0> )
    .code
    %    .if rv(exist, addr nfile) != 0           ; if file already exists
    %      test fdelete(addr nfile), eax         ; delete it
        .endif
    %    mov pfile, fcreate(addr nfile)
    endm
else    
    ; ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤
    aperturaFile macro pfile, pname
    .data
      &pfile dd 0
    .code
        .if rv(exist,<pname>) != 0           ; if file already exists
          test fdelete(<pname>), eax         ; delete it
        .endif
        mov pfile, fcreate(<pname>)
    endm
endif

; para ser usadas en projectos ???
if 1
    writetab macro pfile, value
    	ifndef bwrt
    		.data
    			bwrt dd 0
    		.code
    	endif
    	ifndef tab$
    		.data
    			tab$ db 9,0
    		.code
    	endif
    	ifndef semicolon$
    		.data
    			semicolon$ db 59,0
    		.code
    	endif
    	ifndef comma$
    		.data
    			comma$ db ",",0
    		.code
    	endif
        push edx
        mov edx , real8$(value)
        ;freal8$ value , formato5
		;lea edx , buffer
        ;DbgStr edx
        push edx
        invoke StrLength, edx
        pop edx
        mov bwrt, fwrite(pfile, edx, eax) 
        ifndef writetab_char
            mov bwrt, fwrite(pfile, addr tab$, 1)
        else
            mov bwrt, fwrite(pfile, addr %writetab_char, 1)
        endif
        ;mov bwrt, fwrite (pfile, addr colon$, 1)
        pop edx
   endm

    writecrlf macro pfile, value
    	ifndef crlf$
    		.data
    			crlf$ db 13,10,0
    		.code
    	endif
        push edx
        mov edx, real8$(value)
        ;freal8$ value , formato5
		;lea edx , buffer
        push edx
        invoke StrLength, edx
        pop edx
        mov bwrt, fwrite(pfile, edx, eax) 
        ;mov bwrt, fwrite (pfile, addr colon$, 1)
        mov bwrt, fwrite (pfile, addr crlf$, 2)
        pop edx
    endm
else
    writetab macro pfile, value
    	ifndef bwrt
    		.data
    			bwrt dd 0
    		.code
    	endif
    	ifndef tab$
    		.data
    			tab$ db 9,0
    		.code
    	endif
        push edx
        mov edx , real8$(value)
;	 mov bwrt, fwrite( pfile, edx, len(edx) ) 
        mov bwrt, fwrite(pfile, addr tab$, 1)
        ;mov bwrt, fwrite (pfile, addr colon$, 1)
        pop edx
   endm

    writecrlf macro pfile, value
    	ifndef crlf$
    		.data
    			crlf$ db 13,10,0
    		.code
    	endif
        push edx
        mov edx, real8$(value)
        mov bwrt, fwrite(pfile, edx, len(edx) ) 
        ;mov bwrt, fwrite (pfile, addr colon$, 1)
        mov bwrt, fwrite (pfile, addr crlf$, 2)
        pop edx
    endm
endif

					polinomica0 macro xname, respuesta, variable, terminos:VARARG
							local count
							count = 0
							;int 3
							fldz
							;fSlv8 &respuesta = 0.0
							FOR termino, <terminos>
							;%	echo @CatStr(< fSlv8  = termino * &variable^>, %count)
							;if count eq 0
							;%	@CatStr( fSlv8  = termino )
							;	fSlv8  = termino 
							;else
							;%	@CatStr(< fSlv8  = termino * &variable^>,%count)
								 fSlv8  = termino * &variable^%count
							;endif
								fadd
								count=count+1
							ENDM
							fstp &respuesta
						endm		

					polinomica macro xname, respuesta, variable, terminos:VARARG
							local count
							count = 0
							;int 3
							;fldz
							;fSlv8 &respuesta = 0.0
							;%echo xname
							FOR termino, <terminos>
							;%echo termino
							;%	echo @CatStr(< fSlv8  = termino * &variable^>, %count)
							if count eq 0
							;%	@CatStr( fSlv8  = termino )
								fSlv8  = termino 
							else
							;%	@CatStr(< fSlv8  = termino * &variable^>,%count)
								fSlv8 = termino * &variable^%count
								fadd
							endif
								count = count+1
							ENDM
							fstp &respuesta
						endm		


    carga_sam macro estructura, EnFloat_single, EnFloat_mat_dir, EnFloat_mat_num
	
		mov  eax ,  EnFloat_mat_num
		mov   ecx, sizeof estructura		
        mul   ecx
		add	 eax , EnFloat_mat_dir
	
		invoke MemCopy, addr EnFloat_single, eax , sizeof estructura
	endm

	carga_mas macro estructura, EnFloat_mat_dir, EnFloat_mat_num, EnFloat_single
		mov	eax ,  EnFloat_mat_num
		mov ecx, sizeof estructura		
        mul ecx
		lead  ebx , EnFloat_mat_dir
		add	ebx , eax

		invoke MemCopy, ebx , EnFloat_single, sizeof estructura
	endm


    real8o$ MACRO r8value:req
        LOCAL buffer
        .data?
            buffer BYTE 320 dup(?)
        IFNDEF r8fmt    
        .data    
            ;r8fmt  BYTE "%lf", 0
            r8fmt  BYTE " %1.4e", 0
 
        ENDIF    
        .code
            mov    buffer[0], 0
            invoke crt_sprintf, ADDR buffer, ADDR r8fmt, r8value
            ;invoke crt_vswprintf, ADDR buffer, ADDR r8fmt, r8value
            EXITM <OFFSET buffer>
    ENDM

NewR8 macro nombre
    .data
    align 4
        nombre REAL8 0.0
    .code
    exitm <nombre>
endm

peek macro reg
	pop &reg
	push &reg
endm

f102real8$ macro valor
    fld valor
    invoke St0ToStr, addr buffer, 10, 2, f_SCI
    fstp st
endm

CopiaArray macro ObjectDest, ObjectOrig

    $$SizetoCopy = count * 8
	_push xsi
	_push xdi
	cld
	mov   xdi, &ObjectDest
	mov   xsi, &ObjectOrig
		;mov ecx , sizeof TPL_&tipo_de_objeto;[ln]
	mov   xcx , $$SizetoCopy
	rep   movsd
    _pop  xdi
	_pop  xsi
endm
