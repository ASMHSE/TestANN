; ==================================================================================================
; Title:   TnsrFullProblem.inc
; Author:  Héctor S. Enrique
; Version: 1.0.0
; Purpose: Test Tensor's Artificial Neural Networks
; History: Version 1.0.0, March 2027
; ==================================================================================================

; 27/05/2020
;            registra maximos y minimos mientras se depositan valores

Object TnsrBasicProblem,, LinkedList
    DefineVariable nInputs, dword, 0
    DefineVariable nOutputs, dword, 0
    DefineVariable InputsArray, POINTER, 0
    DefineVariable OutputsArray, POINTER, 0
ObjectEnd

Object TnsrEvalProblem,,TnsrBasicProblem
    RedefineMethod Init, POINTER, DWORD, DWORD
    RedefineMethod Done
    
    StaticMethod Initialization
    StaticMethod Addition, POINTER
;    StaticMethod Varianzas
;    StaticMethod VHrel

    DefineVariable lpsumaO,   POINTER, 0
    DefineVariable lpsumaO2,  POINTER, 0
    DefineVariable lpmediaO,  POINTER, 0

    DefineVariable comparados, DWORD, 0

    DefineVariable lpSo, POINTER, 0
    DefineVariable lpso, POINTER, 0
    
ObjectEnd

Object TnsrFullProblem,,TnsrEvalProblem
    
    VirtualMethod Inicia
    
    VirtualMethod TrainCharge
    VirtualMethod TrainClean
    VirtualMethod TrainRun
    VirtualMethod Run

    VirtualMethod Evaluate
    
    VirtualMethod Muestra2

    DefineVariable seven, dword, 0
    DefineVariable ejex, dword, 0
    DefineVariable cuales, dword, 6 dup (0)    
    DefineVariable colors, dword, 6 dup (0)

    DefineVariable calculado, dword, 0
    DefineVariable hilof, dword, 0        
    
    DefineVariable smplplot, $ObjPtr(SmplPlot),0
    if evaluacion
        Embed residual , Residual
    endif
    
        
ObjectEnd

if IMPLEMENT

.data

    uno    real8 1.0
    cero   real8 0.0
    
    lineas dd 0FFFFFFFFh
           dd 0FFFFFF00h
           dd 0FFFF0000h
           dd 0FF00FF00h

    inputs_train  real8 numberOfVariables dup (0.0)
    outputs_train real8 numberOfVariables dup (0.0)

    neurimin real8 numberOfVariables dup (0.0)
    neurimax real8 numberOfVariables dup (0.0)
    neuromin real8 numberOfVariables dup (0.0)
    neuromax real8 numberOfVariables dup (0.0)
.code
        invoke_tR8 macro func1, args:VARARG
            local sale
            args2 textequ <>
            for arg, <args>
                ifidn <arg>, <show>
                    if NetShort eq 0
                        goto sale
                    endif
                endif
                args2 CATSTR args2,<,addr >,<arg>,<_tensor>
            endm
            ;%echo     invoke &func1&_R8 args2
            invoke &func1&_R8 args2
            :sale
        endm

    if NetType eq 0
        %deep_procs i0, 3, i2, i2b, i3
    elseif NetType eq 1
        %shallow_procs i0, i4, i3
    else
        %twoh_procs i0, i2, i2b, i3
    endif


include neurons.inc    

Method TnsrFullProblem.TrainCharge, uses xsi xbx
    local i        : dword
    local r8_i     : real8
    local iniciado : dword
    local fSlvTLS(,80)
    local accessi  : POINTER, accesso : POINTER
    local lgral1   : dword
    
    DbgText "TnsrFullProblem.TrainCharge"
    
    SetObject xsi

    mov iniciado, 0
    
    NeuronStage = 3
    NeuronsIn
    NeuronsOut
    
    DbgDec [xsi].nInputs
    
    mov   eax, [xsi].nInputs
    mov   ecx, NeuronStore
    mul   ecx
    shl   eax, 3
    invoke StrAlloc, eax
    mov   [xsi].InputsArray, xax
    
    mov   eax, [xsi].nOutputs
    mov   ecx, NeuronStore
    mul   ecx
    shl   eax, 3
    invoke StrAlloc, eax
    mov   [xsi].OutputsArray, xax

    mrm   accessi, [xsi].InputsArray, xax
    mrm   accesso, [xsi].OutputsArray,xax
    OCall xsi.GetFirst
    .while xax != NULL
        mov xbx, xax
        ForLpR r8_i, FP8(NeuronIni), FP8(NeuronTope), FP8(NeuronStep)
                    
            OCall xbx::TestANNRef.Calc, r8_i

            NeuronStage = 4
            mov _ecx, accessi
            NeuronsIn

            mov _ecx, accesso 
            NeuronsOut    

            mov   iniciado, 1
            
            mov   eax, [xsi].nOutputs
            shl   eax, 3
            add   accesso, xax

            mov   eax, [xsi].nInputs
            shl   eax, 3
            add   accessi, xax
        
        NextR r8_i
        OCall xsi.GetNext
    .endw
    
    
    ;DbgText    "------------------        Normalization"
    
    mrm   accessi, [xsi].InputsArray, xax
    mrm   accesso, [xsi].OutputsArray,xax
    OCall xsi.GetFirst
    .while xax != NULL
        ForLpR r8_i, FP8(NeuronIni), FP8(NeuronTope), FP8(NeuronStep)
            ;DbgText "-----------------------"        
            NeuronStage = 5
            mov _ecx, accessi
            NeuronsIn

            mov _ecx, accesso
            NeuronsOut    
            
            mov eax, [xsi].nOutputs
            shl eax, 3
            add accesso, xax

            mov eax, [xsi].nInputs
            shl eax, 3
            add accessi, xax
        
        NextR r8_i
        OCall xsi.GetNext
    .endw    
MethodEnd
Method TnsrFullProblem.TrainClean, uses xsi xbx
    SetObject xsi

    invoke StrDispose, [xsi].InputsArray
    invoke StrDispose, [xsi].OutputsArray
MethodEnd

Method TnsrFullProblem.TrainRun, uses xsi xbx xdi
    local r8_i : real8
    local fSlvTLS()
    local fregTLS()
    local accessi:POINTER, accesso:POINTER
    local i:dword
    
    ;DbgText "TnsrFullProblem.TrainRun"
    SetObject xsi


    ForLp i, 0, NeuronPasadas, eax 
    
        mrm accessi, [xsi].InputsArray, xax
        mrm accesso, [xsi].OutputsArray,xax
        
        OCall xsi.GetFirst
        .while xax != NULL
            
;            DbgHex xax,"++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++"
            ForLpR r8_i, FP8(NeuronIni), FP8(NeuronTope), FP8(NeuronStep)
                NeuronStage = 7
                ;int 3
                mov   _ecx, accessi
;                DbgDec _ecx
                mov   xdi, inputs_mtx
                NeuronsIn
                ;CopiaArray inputs_mtx, accessi
                ;invoke_tR8 show, inputs
                     
                mov   _ecx, accesso
                mov   xdi, target_mtx
                
                NeuronsOut    
                ;CopiaArray target_mtx, accesso     
                ;invoke_tR8 show, target
         
                
                if NetType eq 0
                    call tnsr_deep_train_R8
                elseif NetType eq 1
                    call tnsr_shallow_train_R8
                else
                    call tnsr_twoh_train_R8
                endif
                ;OCall lpXorNet::NNet.train, addr inputs_train, addr outputs_train
        
                ;mov xax, outputs_mtx
                ;DbgFloat real8 ptr [xax]        
                .if hilofin
                    invoke ExitThread, 0
                    DbgText "Saliendo  ++++++"
                .endif             
    
                mov   eax, [xsi].nOutputs
                shl   eax, 3
                add   accesso, xax
                ;DbgDec accesso
    
                mov   eax, [xsi].nInputs
                shl   eax, 3
                add   accessi, xax
            
            NextR r8_i
            OCall xsi.GetNext
        .endw    
    Next i
    mov [xsi].calculado, 1

;    OCall lpXorNet::NNet.calcOutputDeltas

MethodEnd

Method TnsrFullProblem.Inicia, uses xsi
    SetObject xsi

if 1
    New TestANNRef
    mov [xax].$Obj(TestANNRef).tratamiento, 0
    OCall xsi.Append, xax

    New TestANNRef
    mov [xax].$Obj(TestANNRef).tratamiento, 1
    OCall xsi.Append, xax

    New TestANNRef
    mov [xax].$Obj(TestANNRef).tratamiento, 2
    OCall xsi.Append, xax
endif

    New TestANNRef
    mov [xax].$Obj(TestANNRef).tratamiento, 3
    OCall xsi.Append, xax
MethodEnd

Method TnsrFullProblem.Muestra2, uses xsi xbx xdi
    local gral_1: real8
    local v1    : dword
    local vk     : dword, vj    :dword

    local vueltas : dword
    local inix:real8, finx:real8
    
    local resultado1  : real8
    local tratamiento : dword
    local accessi : POINTER, accessi2 : POINTER, accesso:POINTER    
    local tratpt  : POINTER
    local fSlvTLS()
    local fregTLS(,80)
        
    ;DbgText "TnsrFullProblem.Muestra2"
            
    SetObject xsi

;    tanda equ 0
    OCall [xsi].smplplot::SmplPlot.Clear

;    mrm vueltas, [xsi].seven, eax;, @if64bits(eax)
    ;.while vueltas > 0
    
    if evaluacion
        OCall [xsi].residual::Residual.R2Inicia, 0
    endif
    
    mrm accesso, [xsi].OutputsArray, xax
    mrm accessi, [xsi].InputsArray, xax
    mov accessi2, xax
    mov tratamiento, 0
    OCall xsi.GetFirst
    .while xax != NULL
        ;DbgDec tratamiento
        ;DbgHex xax
        
        mov xbx, xax
        
        ;DbgHex [xsi].smplplot
        mov   xcx, [xsi].smplplot
        mov   eax, tratamiento
        mov   eax, dword ptr [xcx+DWORD*xax].$Obj(SmplPlot).ColorBas
        _push  eax
        OCall [xsi].smplplot::SmplPlot.InitSerie, tratamiento, eax, SG_Modo_Circle
        mov xdi, xax

        ForLpR gral_1, FP8(NeuronIni), FP8(NeuronTope), FP8(NeuronShow)

            if 1
                OCall xbx::TestANNRef.Calc, gral_1
                OCall xdi::SerieGraph.CargaPunto, gral_1, [xbx].$Obj(TestANNRef).R8_r_dX2X1
            else    

                NeuronStage = 9
                mov   _ecx, outputs_mtx
                lea   xax, outputs_train
                NeuronsOut xax
                OCall xdi::SerieGraph.CargaPunto, gral_1, real8 ptr [xax]
                   mov   eax, [xsi].nInputs
                shl   eax, 3
                add   accessi, xax
            endif
        NextR gral_1

        _pop  eax
        OCall [xsi].smplplot::SmplPlot.InitSerie, tratamiento, eax, SG_Modo_Linea
        mov xdi, xax
        mov tratpt , xax


        ForLpR gral_1, FP8(NeuronIni), FP8(NeuronTope), FP8(NeuronStep)

            ;-------------------------------------------------------
            ;    Trained                        
            ;-------------------------------------------------------
            ;.if [xsi].calculado
                NeuronStage = 7
                ;int 3
                mov   _ecx, accessi2
                mov   xdi, inputs_mtx
                NeuronsIn


;                OCall xsi.Run
                if NetType eq 0
                    call tnsr_deep_forward_R8
                elseif NetType eq 1
                    call tnsr_shallow_forward_R8
                else
                    call tnsr_twoh_forward_R8
                endif    
                ;invoke_tR8 show, outputs

        if 1
                _pushad
                ;lea xax, outputs_train
                ;CopiaArray  xax, outputs_mtx     
                NeuronStage = 9
                mov   _ecx, outputs_mtx
                lea   xax, outputs_train
                NeuronsOut xax
                _popad  
                ;mov   xax, outputs_mtx
                ;DbgFloat real8 ptr [xax]
                mov xdi, tratpt
                ;OCall xdi::SerieGraph.CargaPunto, gral_1, real8 ptr [xax]
                OCall xdi::SerieGraph.CargaPunto, gral_1, outputs_train

                mov   eax, [xsi].nInputs
                shl   eax, 3
                add   accessi2, xax
                
                
        endif        
            ;OCall xbx::TestANNRef.Calc, gral_1
            ;OCall xdi::SerieGraph.CargaPunto, gral_1, [xbx].$Obj(TestANNRef).R8_r_dX2X1

                ;fld REAL8 ptr [eax]
                ;fstp resultado1
                ;NeuronStage = 2
                
                ;NeuronsOut
                            
                if evaluacion    
                    _pushad
                    NeuronStage = 9
                    mov   _ecx, accesso
                    mov   xax, target_mtx
                    
                    NeuronsOut xax    
                    ;DbgFloat real8 ptr [xax]
                    ;DbgFloat outputs_train
                    OCall [xsi].residual::Residual.R2Deposita, 0, real8 ptr [xax], outputs_train 

                    mov   eax, [xsi].nOutputs
                    shl   eax, 3
                    add   accesso, xax
                    _popad
                endif
@cut1:            
        NextR gral_1

        inc tratamiento
        OCall xsi.GetNext
    .endw
    .if [xsi].calculado
        
        if evaluacion
        
        OCall [xsi].residual::Residual.R2Final, 0
        OCall [xsi].residual::Residual.LoadR2, 0
        ;OCall [xsi].residual::Residual.calcR2Adj, 0, 0

        ;fstp gral_1
        ;DbgFloat gral_1
        else
;            DbgText "Inner loop complete"
        endif
    .endif
MethodEnd

Method TnsrFullProblem.Done, uses xsi
    SetObject xsi
    mov [xsi].hilof, 1


MethodEnd

Method TnsrFullProblem.Evaluate, uses xsi
    local i : dword
    local r8_i : real8
    local accessi:POINTER, accesso : POINTER
    local gralx:real8, graly : real8 

    DbgText "TnsrFullProblem.Evaluate"
    SetObject xsi
    
    OCall xsi.Initialization
    
    mrm accessi, [xsi].InputsArray, xax
    mrm accesso, [xsi].OutputsArray,xax
    OCall xsi.GetFirst
    .while xax != NULL
        mov xbx, xax
        ForLpR r8_i, FP8(NeuronIni), FP8(NeuronTope), FP8(1.0)
    
            NeuronStage = 6
            mov _ecx, accessi
            NeuronsIn
            mov _ecx, accesso
            NeuronsOut
    
            OCall xsi.Addition, addr inputs_train
    
        NextR r8_i
        OCall xsi.GetNext
    .endw
    
    invoke GetTickCount

    pop xcx
    sub xax, xcx
    DbgDec xax," count"    

MethodEnd

;******************************************************************************

Method TnsrEvalProblem.Init, uses xsi, lpOwner:POINTER, xinputs:DWORD, xoutputs:DWORD

    local fregTLS()
    
    SetObject xsi

;    ACall xsi.Init, lpOwner, lpNNInfo, pRNG

    mov   eax, xinputs
    mov   [xsi].nInputs, eax
       shl   eax, 3
       _push eax
       MemAlloc eax, MEM_INIT_ZERO
    mov   [xsi].lpsumaO, xax
    _pop eax
       MemAlloc eax, MEM_INIT_ZERO
    mov   [xsi].lpmediaO, xax
    
    mov   eax, [xsi].nInputs
    mov   ecx, eax
    mul   ecx
    shl   eax, 3
    _push eax
       MemAlloc eax, MEM_INIT_ZERO
    mov   [xsi].lpsumaO2, xax
    _pop  eax
       MemAlloc eax, MEM_INIT_ZERO
    mov   [xsi].lpSo, xax
    
MethodEnd
Method TnsrFullProblem.Run, uses xsi
    
MethodEnd

Method TnsrEvalProblem.Initialization, uses xsi

    SetObject xsi
    
    mov   eax, [xsi].nInputs
    DbgDec eax
    fldz
        mov   xcx, [xsi].lpsumaO
@@0:    
        dec   eax
        fst   real8 ptr  [xcx+xax*8]
    jnz @@0
    
    mov   eax, [xsi].nInputs
    mov   ecx, eax
    mul   ecx
        mov   xcx, [xsi].lpsumaO2
@@1:    
        dec   eax
        fst      real8 ptr [xcx+xax*8]
    jnz @@1

    fstp  st
    mov   [xsi].comparados, 0
MethodEnd

Method TnsrEvalProblem.Addition, uses xsi xdi xbx,  lpInputs:POINTER 

    local i : dword, j : dword
    local tope : dword
    local fregTLS()
    
    SetObject xsi
    
    inc   [xsi].comparados
    mov   xdi, lpInputs        
    mov   eax, [xsi].nInputs
    dec   eax
    mov   tope, eax

    mov   ecx, [xsi].nInputs

    ForLp i, 0, tope, eax
        fld   real8 ptr [xdi+xax*8]
        mov   xbx, [xsi].lpsumaO
        fadd  real8 ptr [xbx+xax*8] 
        fstp  real8 ptr [xbx+xax*8]  
        
        mul   ecx
        mov   edx, eax
        
        mov   xbx, [xsi].lpsumaO2
        
        ForLp j, i, tope, eax
            _push edx
            mov   edx, i
            fld   real8 ptr [xdi+xdx*8]
            fmul  real8 ptr [xdi+xax*8]
            
            _pop  edx
            add   eax, edx
            fadd  real8 ptr [xbx+xax*8] 
            fstp  real8 ptr [xbx+xax*8]  
        Next j
    Next i
MethodEnd

Method TnsrEvalProblem.Done, uses xsi
    SetObject xsi

    .if [xsi].lpSo!=0
        MemFree [xsi].lpmediaO
        MemFree [xsi].lpsumaO
        MemFree [xsi].lpsumaO2
        MemFree [xsi].lpSo
    .endif
    ACall xsi.Done
MethodEnd
    
endif