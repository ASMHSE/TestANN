; ==================================================================================================
; Title:   TestANN.asm
; Author:  Héctor S. Enrique @ August 2026
; Version: 1.0.0
; Purpose:  Test Tensor's Artificial Neural Networks
; ==================================================================================================
evaluacion equ TRUE
;evaluacion equ FALSE
    
% include @Environ(OBJASM_PATH)\Code\Macros\Model.inc
SysSetup OOP, WIN32, ANSI_STRING;, DEBUG(WND,INFO)

% includelib &LibPath&Windows\msvcrt.lib
% includelib &LibPath&Windows\shell32.lib
% includelib &LibPath&Windows\shlwapi.lib
% includelib &LibPath&Windows\comdlg32.lib
% includelib &LibPath&windows\Comctl32.lib
% includelib &LibPath&windows\Ntdll.lib

;Load or build the following objects
MakeObjects Primer, Stream
MakeObjects WinPrimer, Button, Hyperlink
MakeObjects LinkedList
MakeObjects Window, Dialog, DialogModal, DialogAbout
MakeObjects WinControl
MakeObjects WinApp, SdiApp

% include &MacPath&fMath.inc    
% include &MacPath&stringF.inc    

include \macros\TnsrMath\math.inc
;include \macros\TnsrMath\accs\macros.inc
 
fSlvSelectBackEnd FPU

    @reg32_64 ecx, r10
    @reg32_64 edx, r11
    @reg32_64 eax, r12

OBJASM equ 1 
   
include accs\ObjHSE.inc
include accs\macs.asm
include accs\ModeloMac.inc

include /macros/TnsrMath/accs/WriteFTr.inc
include /macros/TnsrMath/accs/SDLLH.inc

    NetTypeDeep     equ 0
    NetTypeShallow  equ 1
    NetTypeTwoH     equ 2
NetType         equ 0

    NetIniRandom    equ 0
    NetIniXavier    equ 1
    NetIniKaiming   equ 2
NetInitiation   equ 0

    NetFuncLogistic  equ 0
    NetFuncHardswish equ 1
    NetFuncRelu      equ 2
    NetFuncTanH      equ 3
NetFunction     equ 0

NetShort        equ 0   ; for development

numberOfVariables equ 15

    i0              equ 0
    i2              equ 1
    i2b             equ 2
    i3              equ 3
    i4              equ 4
    i2c             equ 5
    
    i0_levels       equ 3
    if NetType eq 2
        i2_levels       equ 36
        i2b_levels      equ 36
    else
        i2_levels       equ  16
        i2b_levels      equ  16
        i2c_levels      equ  16
    endif
    i3_levels       equ 1
    i4_levels       equ 24
    if NetType eq 0
        include /macros/TnsrMath/nnet/deep.inc
    elseif NetType eq 1
        include /macros/TnsrMath/nnet/shallow.inc
    else
        include /macros/TnsrMath/nnet/twoh.inc
    endif    
.data

    i1          dd          0
    gpRNG       POINTER     0

    if NetType eq 0
        ;deepT_formulation i0, 3, i2,i2b,i2c, i3,0.05
        deep_formulation i0, 3, i2, i2b, i3, 0.05
    elseif NetType eq 1
        shallow_formulation i0, i4, i3, 0.1
    else
        twoh_formulation i0, i2, i2b, i3,0.1
    endif

    nInputs     DWORD   i0_levels 
    nOutputs    DWORD   i3_levels

    greekchars  dw 03bch,03bdh,03c1h,03c3h,03c4h,03c6h,03bah

    fgral1 real8 0.0

.code

if evaluacion
    MakeObjects .\Statics\Polinomial
    MakeObjects .\Statics\Residual2
endif

    ;  Functions to test
    include \macros\TnsrMath\lib\x64\SmplMath\tnsr\TnsrCore.inc
    include \macros\TnsrMath\lib\x64\SmplMath\tnsr\showR8.inc
    
MakeObjects Controls\ButtonW
MakeObjects Controls\Static

MakeObjects problem\TestANNRef   

MakeObjects SmplPlot\SmplPlot
MakeObjects problem\TnsrFullProblem   

include TestANN_Globals.inc
include TestANN_Main.inc

.code

start proc                                                      ;Program entry point
    SysInit                                                 ;Runtime model initialization
    
	;DbgClear
    ;ResGuard_Start                                          ;ResGuard initialization

    if NetType eq 0
        deep_init
    elseif NetType eq 1
        shallow_init
    else
        twoh_init
    endif    
	
    OCall $ObjTmpl(TestANN)::TestANN.Init          ;Initialize application

    OCall $ObjTmpl(TestANN)::TestANN.Run            ;Execute the application
    
    DbgText "affter run"    
    OCall $ObjTmpl(TestANN)::TestANN.Done           ;Finalize it
   
    DbgText "going to done"
    
    if NetType eq 0
        deep_done
    elseif NetType eq 1
        shallow_done
    else
        twoh_done
    endif
    
    DbgText "-----------------------------"
    DbgText "          Terminó            "      
    DbgText "-----------------------------"

    ;ResGuard_Show                                           ;Show ResGuard results
    ;ResGuard_Stop                                           ;Stop ResGuard results
    
    SysDone                                                 ;Runtime model finalization
    
    invoke ExitProcess, 0                                   ;Program exit returning 0 to the OS
start endp
end