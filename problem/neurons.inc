; ==================================================================================================
; Title:   Neurons.inc
; Author:  Héctor S. Enrique
; Version: 1.0.0
; Purpose: Test Tensor's Artificial Neural Networks
; History: Version 1.0.0, March 2027
; ==================================================================================================

    NSI_MinMax     equ     0     ; Store min and max
    NSI_Directo    equ     1     ; Normalizacion and store in input
    ;NS_     equ     2
    NSI_Count     equ     3  
    NSI_Store     equ     4      ; MinMax and store value in array
    NSI_Normal    equ     5      ; Normalize array
    NSI_Input     equ     6      ; store array  in input
    NSI_InputI    equ     7      ; Store array in array
    NSI_NormalA   equ     8      ; Normalize array and store in array

    NSO_MinMax     equ     0     ; Store min and max
    NSO_Directo    equ     1     ; Normalize value and store in output
    NSO_DNormalO   equ     2     ; Denormalize array and store in output   
    NSO_Count      equ     3  
    NSO_Store      equ     4      ; MinMax and store value in array
    NSO_Normal     equ     5      ; Normalize array
    NSO_Output     equ     6      ; store array in output
    NSO_OutputO    equ     7      ; Store array in array
    NSO_NormalA    equ     8      ; Normalize array and store in array
    NSO_DNormalA   equ     9     ; Denormalize array and store in output   


	NeuronStore     textequ < 900*4 >
	NeuronIni       textequ <  165.0 >
    if NetShort eq 0
	NeuronTope      textequ < 1000.0 >
	NeuronStep      textequ <   10.0 >
	NeuronPasadas   textequ <   100   >  
    NeuronShow      textequ <   30.0 >
    else
	NeuronTope      textequ <  168.0 >
	NeuronStep      textequ <    1.0 >
	NeuronPasadas   textequ <    1   >  
    NeuronShow      textequ <    1.0 >
    endif
    
	_neuronminmax macro xvector, valor1
		.if iniciado
			.if fLT(&valor1, @CatStr(<neur>,&xvector,<min[>,%count,<*8]>))
				@CatStr(<fSlv8 neur>,&xvector,<min[>,%count,<*8] = &valor1>)
			.endif	
			.if fGT(&valor1, @CatStr(<neur>,&xvector,<max[>,%count,<*8]>))
				@CatStr(<fSlv8 neur>,&xvector,<max[>,%count,<*8] = &valor1>)
			.endif
		.else
			@CatStr(<fSlv8 neur>,&xvector,<max[>,%count,<*8] = &valor1>)
			@CatStr(<fSlv8 neur>,&xvector,<min[>,%count,<*8] = &valor1>)
		.endif
		;@CatStr(<DbgFloat neur>,&xvector,<min[>,%count,<*8]>) 
		;@CatStr(<DbgFloat neur>,&xvector,<max[>,%count,<*8]>) 
	endm
	_neuronsIn macro valor1, InReg :=<xdi>
		if NeuronStage eq 0
	
			_neuronminmax i, <&valor1>
            DbgFloat valor1					
		elseif NeuronStage eq 1				;; calculo directo
		
			@CatStr(<fSlv8 inputs_train[>,%count,<*8] = (&valor1 - neurimin[>,%count,<*8])/(neurimax[>,%count,<*8]-neurimin[>,%count,<*8])>)
            ;@CatStr(<DbgFloat inputs_train[>,%count,<*8]>)
		elseif NeuronStage eq 3
		    ; just to make the count now
		    
		elseif NeuronStage eq 4
	
			_neuronminmax i, <&valor1>
		
			fld &valor1
			@CatStr(<fstp real8 ptr [_ecx+>,%count,<*8]>)
			;@CatStr(<DbgFloat real8 ptr [_ecx+>,%count,<*8]>)
			
		elseif NeuronStage eq 5
			@CatStr(<fSlv8 real8 ptr [_ecx+>,%count,<*8]= (real8 ptr [_ecx+>,%count,<*8] - neurimin[>,%count,<*8])/(neurimax[>,%count,<*8]-neurimin[>,%count,<*8])>)
            ;@CatStr(<DbgFloat real8 ptr [_ecx+>,%count,<*8]>)
		elseif NeuronStage eq 6
			@CatStr(<fld  real8 ptr [_ecx+>,%count,<*8]>)
			@CatStr(<fstp inputs_train[>,%count,<*8]>)
		elseif NeuronStage eq 7
			@CatStr(<fld  real8 ptr [_ecx+>,%count,<*8]>)
			@CatStr(<fstp real8 ptr [&InReg+>,%count,<*8]>)
		elseif NeuronStage eq 8
			@CatStr(<fSlv8 real8 ptr [&InReg+>,%count,<*8]= (real8 ptr [_ecx+>,%count,<*8] - neurimin[>,%count,<*8])/(neurimax[>,%count,<*8]-neurimin[>,%count,<*8])>)
		endif
		count = count + 1
	endm

	_neuronsOut macro valor1, OutReg :=<xdi>
		if NeuronStage eq 0

			_neuronminmax o, <&valor1>
			
		elseif NeuronStage eq 1
		
			@CatStr(<fSlv8 outputs_train[>,%count,<*8] = (&valor1 - neuromin[>,%count,<*8])/(neuromax[>,%count,<*8]-neuromin[>,%count,<*8])>)
		
		elseif NeuronStage eq 2
		
			@CatStr(<fSlv8 outputs_train[>,%count,<*8] = real8 ptr [_ecx+>,%count,<*8] * ( neuromax[>,%count,<*8]-neuromin[>,%count,<*8])+neuromin[>,%count,<*8]>)

		elseif NeuronStage eq 3
			
		elseif NeuronStage eq 4
	
			_neuronminmax o, <&valor1>
		
			fld &valor1
			@CatStr(<fstp real8 ptr [_ecx+>,%count,<*8]>)
			;@CatStr(<DbgFloat real8 ptr [_ecx+>,%count,<*8]>)
			

		elseif NeuronStage eq 5
	
			@CatStr(<fSlv8 real8 ptr [_ecx+>,%count,<*8]= (real8 ptr [_ecx+>,%count,<*8] - neuromin[>,%count,<*8])/(neuromax[>,%count,<*8]-neuromin[>,%count,<*8])>)
			;@CatStr(<fSlv8 fgral1 = real8 ptr [_ecx+>,%count,<*8]>)
            ;DbgFloat fgral1 		
		elseif NeuronStage eq 6
		
			@CatStr(<fld  real8 ptr [_ecx+>,%count,<*8]>)
			@CatStr(<fstp outputs_train[>,%count,<*8]>)

		elseif NeuronStage eq 7
			@CatStr(<fld  real8 ptr [_ecx+>,%count,<*8]>)
			@CatStr(<fstp real8 ptr [&OutReg+>,%count,<*8]>)
		elseif NeuronStage eq 8
	
			@CatStr(<fSlv8 real8 ptr [&OutReg+>,%count,<*8]= (real8 ptr [_ecx+>,%count,<*8] - neuromin[>,%count,<*8])/(neuromax[>,%count,<*8]-neuromin[>,%count,<*8])>)
		elseif NeuronStage eq 9
			@CatStr(<fSlv8 real8 ptr [&OutReg+>,%count,<*8] = real8 ptr [_ecx+>,%count,<*8] * ( neuromax[>,%count,<*8]-neuromin[>,%count,<*8])+neuromin[>,%count,<*8]>)
		endif
		count = count + 1
	endm

	NeuronsIn macro InReg
		count = 0
		_neuronsIn < [xbx].$Obj(TestANNRef).R8_r_X3>, InReg
		_neuronsIn < [xbx].$Obj(TestANNRef).R8_r_dX2>,InReg
		_neuronsIn < [xbx].$Obj(TestANNRef).R8_r_X123>,InReg

		if NeuronStage eq 3
			mov [xsi].nInputs, count
		endif

	endm 

	NeuronsOut macro OutReg
		count = 0
		_neuronsOut < [xbx].$Obj(TestANNRef).R8_r_dX2X1>,OutReg

		if NeuronStage eq 3
			mov [xsi].nOutputs, count
		endif
	endm 

