; ==================================================================================================
; Title:   TestANNRef.inc
; Author:  Héctor S. Enrique
; Version: 1.0.0
; Purpose: Test Tensor's Artificial Neural Networks
; History: Version 1.0.0, March 2027
; ==================================================================================================

Object TestANNRef,, Primer
	
	DefineVariable tratamiento, dword, 0
	
	VirtualMethod Calc, REAL8

    ;regpointer textequ <xsi>

	DefineR8 r_inicio, 165.0
	DefineR8 r_final, 1000.0

	DefineR8 r_X1
	DefineR8 r_X2
	DefineR8 r_X3
	
	DefineR8 r_dX1
	DefineR8 r_dX2
	DefineR8 r_dX3

	DefineR8 r_dX2X1
	DefineR8 r_X123
	DefineR8 r_dX123
		
ObjectEnd

Method TestANNRef.Calc,uses xsi, dxx: REAL8
    local rxx : REAL8
	local fSlvTLS()
	
	SetObject xsi
	
	finit
	
	.if [xsi].tratamiento == 0
 	   fSlv8 rxx = (-32.5 + 1.05 *dxx - 3.58e-4*dxx*dxx)/1.13

        polinomica Q2, r_X1, rxx,  3.688, 0.67 , -3.4e-4
		polinomica W2, r_X2, rxx, -2.418, 0.235, -1.3e-4 	
     	polinomica E2, r_X3, rxx, -0.61 , 0.037,  5.4e-4	

       	fSlv8 r_dX1 = 0.67  - 3.4e-4 
       	fSlv8 r_dX2 = 0.235 - 1.3e-4 
       	fSlv8 r_dX3 = 0.037 + 5.4e-4 

	.elseif [xsi].tratamiento == 1

		polinomica Q2, r_X1, dxx, 24.99, 0.6012,-0.000194		
     	polinomica W2, r_X2, dxx, 5.881, 0.2479, -5.847e-005	
		polinomica E2, r_X3, dxx, -3.909, 0.2115, 3.985e-005

       	fSlv8 r_dX1 = 0.6012 - 0.000194*2*dxx 
       	fSlv8 r_dX2 = 0.2479 - 5.847e-005*2*dxx 
       	fSlv8 r_dX3 = 0.2115 + 3.985e-005*2*dxx 

	.elseif [xsi].tratamiento == 2

		polinomica Q2, r_X1, dxx, 24.15, 0.3392, -0.0001123		
     	polinomica W2, r_X2, dxx, 5.889, 0.09141, -2.382e-005	
		polinomica E2, r_X3, dxx, 1.258, 0.06844, -2.051e-007	

       	fSlv8 r_dX1 = 0.3392 -0.0001123*2*dxx 
       	fSlv8 r_dX2 = 0.09141 - 2.382e-005*2*dxx 
       	fSlv8 r_dX3 = 0.06844 - 2.051e-007*2*dxx 

	.elseif [xsi].tratamiento == 3

		polinomica Q2, r_X1, dxx, 26.37, 0.3188, -4.225e-005	
     	polinomica W2, r_X2, dxx, 7.333, 0.05722, -4.691e-006
		polinomica E2, r_X3, dxx, 1.773, 0.02085, 2.456e-005
	
       	fSlv8 r_dX1 = 0.3188 -4.225e-005*2*dxx 
       	fSlv8 r_dX2 = 0.05722 -4.691e-006*2*dxx 
       	fSlv8 r_dX3 = 0.02085 + 2.456e-005*2*dxx 

	.endif

	fSlv8 r_dX2X1 = r_dX2/r_dX1
	;DbgFloat r_dX2X1	
	fSlv8 r_X123 = r_X1 + r_X2 + r_X3
	fSlv8 r_dX123 = r_dX1 + r_dX2 + r_dX3

MethodEnd
