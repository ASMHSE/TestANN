;/************************************************************
; * This file is an extension of the TnsrMath macros-system. *
; *                                                          *
; *            Copyright by HSE, 2019-2027                   *
; *                                                          *
; *          https://github.com/ASMHSE/TnsrMath/             *
; *                                                          *
; *    Further Copyright and Legal statements are located    *
; *    in the documentation (Documentation.pdf).             *
; *                                                          *
; ************************************************************/

ifndef varis
    varis equ 6
endif

Object Polinomial,, Primer
        
    ; REgresion polinomial
    
    DefineVariable  nParam, dword, 2
    DefineVariable  nObs  , dword, 0
    DefineVariable  aa, real8, (varis+1)*varis dup(?)
    DefineVariable  bb, real8, (varis+1)*varis dup(?)
    DefineVariable  y2, real8, ?

    DefineVariable  Sy, real8, ?
    DefineVariable  Sxy, real8, ?

    DefineVariable  topex, dword, 0 
    DefineVariable  topey, dword, 0

    DefineVariable  pName, POINTER, 0

    VirtualMethod   iniPolinomial, dword, dword
    VirtualMethod   depPolinomial, REAL8, REAL8
    VirtualMethod   depPolinomialMM, REAL8, REAL8
    VirtualMethod   solPolinomial
    VirtualMethod   cffPolinomial, POINTER
    VirtualMethod   cffPolinomialShow, POINTER
    VirtualMethod   estimation, REAL8
    VirtualMethod   derivate, REAL8
     
    DefineVariable  maximox, real8, 0.0
    DefineVariable  minimox, real8, 0.0
    DefineVariable  maximoy, real8, 0.0
    DefineVariable  minimoy, real8, 0.0
    ;DefineVariable    R2, real8, ?
    ;DefineVariable    R2aj, real8, ?

ObjectEnd

Method Polinomial.iniPolinomial, uses xsi, xParam:dword, xname:dword  ; variables
    local i:dword, j:dword
    
    SetObject xsi

    m2m [xsi].pName, xname, @if64bits(r8)    

;        DbgStr [xsi].pName

    mov eax , xParam
;        DbgDec eax
    mov [xsi].nParam , eax
    mov [xsi].topey , eax
    add eax , 1
    mov [xsi].topex , eax
    
    fldz
    ForLp i, 0, [xsi].topex, eax
        ForLp j, 0, [xsi].topey, eax
            matrix i, j, [xsi].topex
            fst   [xsi].aa[xax*8]
        Next j
    Next i 
    
    fist  [xsi].nObs
    ;fldz
    fstp  [xsi].y2
    ;DbgDec [xsi].topey
MethodEnd

Method Polinomial.depPolinomial, uses xsi, _valx:REAL8, _valy:REAL8
    local i:dword, j:dword;, k:dword
    
    SetObject xsi
    
    ForLp j, 0, [xsi].topey, eax
        ForLp i, 0, [xsi].topey, eax
            matrix i, j, [xsi].topex
            fSlv8 [xsi].aa[xax*8] = [xsi].aa[xax*8] + _valx^(i+j)
        Next i
        matrix [xsi].topex, j, [xsi].topex
        fSlv8 [xsi].aa[xax*8] = [xsi].aa[xax*8] + _valy * _valx^j 
    Next j
    
    fSlv8 [xsi].y2 = [xsi].y2 + _valy^2
MethodEnd

Method Polinomial.depPolinomialMM, uses xsi, _valx:REAL8, _valy:REAL8
    local i:dword, j:dword;, k:dword
    local fSlvTLS()
    
    SetObject xsi
    
    ForLp j, 0, [xsi].topey, eax
       ForLp i, 0, [xsi].topey, eax
            matrix i, j, [xsi].topex
            fSlv8 [xsi].aa[xax*8] = [xsi].aa[xax*8] + _valx^(i+j)
       Next i
       matrix [xsi].topex, j, [xsi].topex
       fSlv8 [xsi].aa[xax*8] = [xsi].aa[xax*8] + _valy * _valx^j 
    Next j
    
    fSlv8 [xsi].y2 = [xsi].y2 + _valy^2

    .if [xsi].nObs > 0
        .if fGT(_valx, [xsi].maximox)
            fSlv8 [xsi].maximox = _valx
        .endif
        .if fLT(_valx, [xsi].minimox)
            fSlv8 [xsi].minimox = _valx
        .endif

        .if fGT(_valy, [xsi].maximoy)
            fSlv8 [xsi].maximoy = _valy
        .endif
        .if fLT(_valy, [xsi].minimoy)
            fSlv8 [xsi].minimoy = _valy
        .endif
    .else
        fld   _valx
        fst   [xsi].maximox    
        fstp  [xsi].minimox    
        fld   _valy
        fst   [xsi].maximoy    
        fstp  [xsi].minimoy    
    .endif
    mov    eax, [xsi].nObs
    add    eax , 1
    mov    [xsi].nObs , eax
 
MethodEnd

Method Polinomial.solPolinomial, uses xsi
    local i:dword, j:dword, k:dword
;    local i1:dword, j1:dword, k_1:dword
    local pivot :real8
    local pivot2 :real8
    local fSlvTLS()
     
    local totss : real8, redss: real8 
    local fregTLS()
        
    SetObject xsi

    ;matrix 0, 0, [xsi].topex
    ;DbgFloat [xsi].aa[eax*8]


    ; Guarda para acalcular el R2
    ForLp j, 0, [xsi].topey, eax
        ForLp i, 0, [xsi].topey, eax
            matrix i, j, [xsi].topex
            fSlv8  [xsi].bb[xax*8]  = [xsi].aa[xax*8]
        Next i
        matrix [xsi].topex, j, [xsi].topex
        fSlv8 [xsi].bb[xax*8] = [xsi].aa[xax*8]
    Next j


    ForLp i, 0, [xsi].topey, eax
        matrix i, i, [xsi].topex
        fld   [xsi].aa[xax*8]
        fstp  pivot
        ForLp k, 0, [xsi].topex, eax
            matrix k, i, [xsi].topex
            fld   [xsi].aa[xax*8]
            fdiv  pivot
            fstp  [xsi].aa[xax*8]
        Next k

        ForLp j, 0, [xsi].topey, eax
            mov eax, j
            .if eax != i    
                matrix i, j, [xsi].topex
                fld   [xsi].aa[xax*8]
                fstp  pivot2
                ForLp k, 0, [xsi].topex, eax
                    matrix k, i, [xsi].topex
                    fld   [xsi].aa[xax*8]
                    fmul  pivot2
                    matrix k, j, [xsi].topex
                    fld   [xsi].aa[xax*8]
                    _push xsi
                    _push xax
                    fsubr
                    _pop xax
                    _pop xsi
                    fstp  [xsi].aa[xax*8]
                Next k
            .endif
        Next j 
    Next i 
    fSlv8 [xsi].Sxy = [xsi].y2
       
    ForLp i, 0, [xsi].topey, eax
        matrix j, [xsi].topex, [xsi].topex
        fSlv8 [xsi].Sxy = [xsi].Sxy - [xsi].aa[xax*8]*[xsi].bb[xax*8]
    Next i

    fSlv8 [xsi].Sxy = ([xsi].Sxy/[xsi].nObs)^2
    
    matrix [xsi].topex, 0, [xsi].topex
    fSlv8 [xsi].Sy = ([xsi].y2/[xsi].nObs-[xsi].bb[xax*8]/[xsi].nObs)^2

    ;DbgLine  
    ;DbgFloat [xsi].Sy
    ;DbgFloat [xsi].Sxy
    
    fSlv8 totss = [xsi].Sy/[xsi].Sxy
    ;DbgFloat totss
    
    if 0
    ForLp i, 0, [xsi].topey
        ForLp j, 0, [xsi].topex
            matrix j, i, [xsi].topex
            DbgFloat [xsi].aa[eax*8]
        Next j
        DbgLine
    Next i
    DbgLine2
    endif

MethodEnd

Method Polinomial.cffPolinomial, uses xsi, dir:POINTER
    local j:dword
    
    SetObject xsi
    
    ForLp j, 0, [xsi].topey, eax
        matrix [xsi].topex, j, [xsi].topex
        fld    [xsi].aa[xax*8]
        mov    xcx , dir
        mov    eax , j
        fstp   real8 ptr [xcx+xax*8]
;        DbgFloat real8 ptr [ecx+eax*8]
    Next j    
    
MethodEnd

Method Polinomial.cffPolinomialShow, uses xsi, tela:POINTER
    local j:dword
    local buffer[32]:CHR
    local fregTLS()
    
    SetObject xsi

    ;m2m j, [xsi].pName
    ;TextcdOA j    
    invope xsi, StrCat, tela, [xsi].pName
;    Text_crm tela, tb$    

    ForLp j, 0, [xsi].topey, eax
        matrix [xsi].topex, j, [xsi].topex
        fld   [xsi].aa[xax*8]
        invoke St0ToStr, addr buffer, 12, 4, f_SCI
        fstp st(0)
;        Text_crm tela, buffer, tb$
    Next j
;    Text_crm tela, cr$    

if 0
    freal8$ [xsi].Sxy, formato2
    Text_crm tela, buffer, tb$

    freal8$ [xsi].Sy, formato2
    Text_crm tela, buffer, tb$

    fSlv8 NewR8(cof) = [xsi].Sxy/[xsi].Sy*[xsi].nObs

    freal8$ cof, formato2
    Text_crm tela, buffer, tb$

    Text_crm tela, cr$    
    Text_crm tela, cr$    
endif
    
MethodEnd

Method Polinomial.estimation, uses xsi, _valx : REAL8
    local j : dword
    
    SetObject xsi
    Fldz     
    ForLp j, 0, [xsi].topey, eax
        matrix [xsi].topex, j, [xsi].topex
        fSlv8 = [xsi].aa[xax*8] * _valx^j
        fadd
    Next j    
    
MethodEnd

Method Polinomial.derivate, uses xsi, _valx : REAL8
    local j : dword
    
    SetObject xsi
    Fldz     
    ForLp j, 1, [xsi].topey, eax
        matrix [xsi].topex, j, [xsi].topex
        fSlv8 = [xsi].aa[xax*8] * _valx^(j-1) * j
        fadd
    Next j    
    
MethodEnd
