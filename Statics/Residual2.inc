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

ifndef varisR
    varisR equ 1+1
endif

Object Residual, , Polinomial
	DefineVariable sumaO, real8, varisR dup (0.0)
	DefineVariable sumaC, real8, varisR dup (0.0)
	DefineVariable sumaOC, real8, varisR dup (0.0)
	DefineVariable sumaO2, real8, varisR dup (0.0)
	DefineVariable sumaC2, real8, varisR dup (0.0)
	DefineVariable So, real8, varisR dup (0.0)
	DefineVariable Sc, real8, varisR dup (0.0)
	DefineVariable so, real8, varisR dup (0.0)
	DefineVariable sc, real8, varisR dup (0.0) 

	DefineVariable comparados, dword, varisR dup (0)
	DefineVariable R2, real8, varisR dup (0.0) 
	DefineVariable R2Adj, real8, varisR dup (0.0) 

	DefineVariable mediaO, real8, varisR dup (0.0)
	DefineVariable mediaC, real8, varisR dup (0.0)

    VirtualMethod R2Inicia, XWORD
    VirtualMethod R2Deposita, XWORD, REAL8, REAL8
    VirtualMethod R2Final, XWORD
    VirtualMethod calcR2Adj, XWORD, XWORD
    VirtualMethod LoadR2, XWORD
    
ObjectEnd

if IMPLEMENT

Method Residual.R2Inicia, uses xsi, orden:xword
    SetObject xsi
    mov xax, orden
    fSlv8 [xsi].sumaO[xax*8] = 0
    fSlv8 [xsi].sumaC[xax*8] = 0
    fSlv8 [xsi].sumaOC[xax*8] = 0
    fSlv8 [xsi].sumaO2[xax*8] = 0
    fSlv8 [xsi].sumaC2[xax*8] = 0
    fSlv8 [xsi].comparados[xax*4] = 0
MethodEnd

Method Residual.R2Deposita, uses xsi, orden:xword, observada:real8, calculada:real8
    SetObject xsi
    mov xax, orden
		
    fSlv8 [xsi].sumaO[xax*8] = [xsi].sumaO[xax*8] + (observada-calculada)
    fSlv8 [xsi].sumaC[xax*8] = [xsi].sumaC[xax*8] + calculada
    fSlv8 [xsi].sumaO2[xax*8] = [xsi].sumaO2[xax*8] + (observada-calculada)^2
    fSlv8 [xsi].sumaC2[xax*8] = [xsi].sumaC2[xax*8] + calculada^2
    fSlv8 [xsi].sumaOC[xax*8] = [xsi].sumaOC[xax*8] + (observada-calculada)*calculada;
    fSlv [xsi].comparados[xax*4] = [xsi].comparados[xax*4]+1;
MethodEnd

Method Residual.R2Final,uses xsi, orden:xword
    SetObject xsi
    mov xax, orden
    fSlv8 [xsi].mediaO[xax*8] = [xsi].sumaO[xax*8]/[xsi].comparados[xax*4]
    fSlv8 [xsi].mediaC[xax*8] = [xsi].sumaC[xax*8]/[xsi].comparados[xax*4]

    fSlv8 [xsi].So[xax*8] = [xsi].sumaO2[xax*8] - [xsi].sumaO[xax*8]^2/[xsi].comparados[xax*4]
    fSlv8 [xsi].Sc[xax*8] = [xsi].sumaC2[xax*8] - [xsi].sumaC[xax*8]^2/[xsi].comparados[xax*4]
    fSlv8 [xsi].so[xax*8] = ([xsi].So[xax*8]/[xsi].comparados[xax*4])^0.5
    fSlv8 [xsi].sc[xax*8] = ([xsi].Sc[xax*8]/[xsi].comparados[xax*4])^0.5
    fSlv8 [xsi].R2[xax*8] = 1 - [xsi].So[xax*8]/[xsi].Sc[xax*8]
MethodEnd
Method Residual.LoadR2, uses xsi, orden:xword
    
    SetObject xsi
    mov xax, orden
    fld [xsi].R2[xax*8]
MethodEnd

Method Residual.calcR2Adj, uses xsi, orden:xword,tela:xword
    local buffer[48]:CHR
    local fregTLS()
    
    SetObject xsi
    mov xax, orden
    ;fSlv8 [xsi].R2Adj[xax*8] = [xsi].R2[xax*8]*([xsi].comparados[xax*4]/([xsi].comparados[xax*4]+[xsi].nParam));
    fSlv8 [xsi].R2Adj[xax*8] = 1-(1-[xsi].R2[xax*8])*(([xsi].comparados[xax*4]-1)/([xsi].comparados[xax*4]-[xsi].nParam)-1);
    if 0    
    .if tela
        _push xax	
        _freal8$ [xsi].R2[xax*8], 8, 4, 0
        Text_crm tela, buffer, tb$
        _pop xax
        _freal8$ [xsi].R2Adj[xax*8], 8, 4, 0
        Text_crm tela, buffer, tb$
    
        Text_crm tela, cr$	
    .else
    endif	
        fld [xsi].R2Adj[xax*8]
    ;.endif

    ;System.out.println("R2    = "+R2[orden]);
;	System.out.println("R2Adj = "+R2Adj[orden]);
MethodEnd

endif