; ==================================================================================================
; Title:   TestANN_Main.inc
; Author:  Héctor S. Enrique
; Version: 1.0.0
; Purpose: Test Tensor's Artificial Neural Networks
; History: Version 1.0.0, March 2027
; ==================================================================================================

   
CLSSTYLE equ CS_BYTEALIGNWINDOW or CS_BYTEALIGNCLIENT or CS_VREDRAW or CS_HREDRAW; or CS_DROPSHADOW
   
CStr szTestANN,"TestANN"
   
Object TestANN , TestANNID, SdiApp;      ;Single Document Interface App.
	RedefineMethod Init                 ;Init method refefinition
	RedefineMethod Done   

	StaticMethod   Startup

	VirtualEvent   OnCreate,   WM_CREATE
	VirtualEvent   OnCommand,  WM_COMMAND
	VirtualEvent   OnPaint,    WM_PAINT

	RedefineMethod    OnSize, WPARAM,LPARAM

	StaticMethod   Train

    VirtualMethod  SelectGraphDef	
	DefineVariable cualquiera, dword, 0
	
	DefineVariable TheProblemName, $ObjPtr(TnsrFullProblem), 0
	
;	DefineBUTTONW Run
	
	DefineVariable hilo, dword, 0

	Embed          smplplot, SmplPlot
	Embed          btRun, BUTTONW
	Embed          tx1, STATIC
	Embed          tx2, STATIC

ObjectEnd

if IMPLEMENT

.data

	;DeclareBUTTONW Run, Run, 10005 

	hFile dd 0
	hFilebuffer CHR "m","1",".","t","x","t",00
	;hFilebuffer db "m1.txt",0
    ;fntnm CHR "C","o","n","s","o","l","a","s",00
    ;lgfnt LOGFONT <15,0,0,0,FW_NORMAL,0,0,0,0,0,0,0,0,offset fntnm>
    lgfnt LOGFONT <15,0,0,0,FW_NORMAL,0,0,0,0,0,0,0,0,"Consolas">

    graf0$ db "Density",0
	    ser0_0$ db "time",0
	    ser0_1$ db "trat1",0
	    ser0_2$ db "trat2",0
	    ser0_3$ db "trat3",0
	    ser0_4$ db "trat4",0
	    ser0   POINTER offset ser0_0$,offset ser0_1$,offset ser0_2$,offset ser0_3$,offset ser0_4$
	    sar0_1$ db "trat1",0
	    sar0_2$ db "trat2",0
	    sar0_3$ db "trat3",0
	    sar0_4$ db "trat4",0
	    sar0   POINTER offset sar0_1$,offset sar0_2$,offset sar0_3$,offset sar0_4$
    GraphDef0 SmplGraphDef {0.0,0.0,0.0,1.0,0.1,4,offset graf0$, offset ser0,offset sar0, 0, 0,1,2,3,0,0,NULL}

    GraphDefs POINTER offset GraphDef0

    PROPBTSTYLE equ 0
    
    btRun$          db "Run",0
	IDM_btRUN 	    equ	517
	PropBTRun	    DEF_BUTTON{ IDM_btRUN, PROPBTSTYLE, 0, offset btRun$,{ <0, 0, 0, 0>}}

	IDM_tx1   	    equ	518
	Proptx1	        DEF_STATIC{ IDM_tx1, PROPBTSTYLE+SS_CENTER+SS_SUNKEN, 0, NULL,{ <0, 0, 0, 0>}}
	IDM_tx2 	    equ	519
	Proptx2 	    DEF_STATIC{ IDM_tx2, PROPBTSTYLE+SS_CENTER+SS_SUNKEN, 0, NULL,{ <0, 0, 0, 0>}}

    NetTstr0 db "Deep",0
    NetTstr1 db "Shallow",0
    NetTstr2 db "TwoH",0
    NetTstr POINTER offset NetTstr0, offset NetTstr1, offset NetTstr2

    NetIstr0 db "IniRandom",0
    NetIstr1 db "IniXavier",0
    NetIstr2 db "IniKaiming",0
    NetIstr POINTER offset NetIstr0, offset NetIstr1, offset NetIstr2

    NetFstr0 db "Logistic",0
    NetFstr1 db "Hardswish",0
    NetFstr2 db "Relu",0
    NetFstr3 db "TanH",0
    NetFstr POINTER offset NetFstr0, offset NetFstr1, offset NetFstr2, offset NetFstr3

    sep$    db " - ",0
    szAppTitle db 48 dup (0)       
; ¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤¤
.code
    DoTitle proc
        invoke StrCopy, addr szAppTitle, addr szTestANN
        invoke StrCat, addr szAppTitle, offset sep$
        invoke StrCat, addr szAppTitle, NetTstr[NetType*4]
        invoke StrCat, addr szAppTitle, offset sep$
        invoke StrCat, addr szAppTitle, NetIstr[NetInitiation*4]
        invoke StrCat, addr szAppTitle, offset sep$
        invoke StrCat, addr szAppTitle, NetFstr[NetFunction*4]
        ret
    DoTitle endp
    
Method TestANN.Startup
    local WC:WNDCLASSEX

    mov WC.cbSize, sizeof WNDCLASSEX
    mov WC.style, CLSSTYLE
    mrm WC.lpfnWndProc, $MethodAddr(TestANN.WndProc), xdx
    m2z WC.cbClsExtra
    m2z WC.cbWndExtra
    mrm WC.hInstance, hInstance, xdx
    ;invoke LoadBitmap, hInstance, $OfsCStr("BMP_BACKGROUND")
    ;mov WC.hbrBackground, $invoke(CreatePatternBrush, eax)
    mrm WC.lpszMenuName, $OfsCStr("MENU_APP"),xax
    mrm WC.lpszClassName, offset szTestANN, xax
    mov WC.hIcon, $invoke(LoadIcon, hInstance, offset szIcoName)
    mov WC.hCursor, $invoke(LoadCursor, NULL, IDC_ARROW)
    m2z WC.hIconSm

    invoke RegisterClassEx, addr WC
MethodEnd


; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    TestANN.Init
; Purpose:   Initialize the SDI application object.
; Arguments: None.
; Return:    Nothing.

Method TestANN.Init, uses xsi
    local dWndPosX:DWORD, dWndPosY:DWORD, dWndWidth:DWORD, dWndHeight:DWORD

    DbgText "TestANN.Init"
    
    SetObject xsi
    ACall xsi.Init
    mov dWndWidth, 800                                    ;Default creation width
    mov dWndHeight, 600                                   ;Default creation height
  
    mov dWndPosX, $32($invoke(CenterForm, dWndWidth,  $32($invoke(GetSystemMetrics, SM_CXSCREEN))))
    mov dWndPosY, $32($invoke(CenterForm, dWndHeight, $32($invoke(GetSystemMetrics, SM_CYSCREEN))))
    invoke DoTitle
    invoke CreateWindowEx, WS_EX_LEFT or WS_EX_APPWINDOW, \
                         offset szTestANN, offset szAppTitle, WS_OVERLAPPEDWINDOW, \
                         dWndPosX, dWndPosY, dWndWidth, dWndHeight, NULL, NULL, hInstance, pSelf

    invoke ShowWindow, [xsi].hWnd, SW_SHOWNORMAL          ;Show the window

    invoke UpdateWindow, [xsi].hWnd                       ;Update if necessary
    
    ;mrm   [xsi].TheProblemName, tnsrfull, xax

MethodEnd

Method TestANN.OnCreate, uses xbx xsi, wParam:WPARAM, lParam:LPARAM
	DbgText "TestANN.OnCreate "

	SetObject xsi

	OCall [xsi].btRun::BUTTONW.Init, xsi, [xsi].hWnd, addr PropBTRun
	OCall [xsi].tx1::STATIC.Init, xsi, [xsi].hWnd, addr Proptx1
	OCall [xsi].tx2::STATIC.Init, xsi, [xsi].hWnd, addr Proptx2

    OCall [xsi].smplplot::SmplPlot.Init, xsi, [xsi].hWnd
	
	;mov [xsi].smplplot.moscasS, 0
	OCall xsi.SelectGraphDef
	mov [xsi].smplplot.calculado, TRUE

	;OCall [xsi].smplplot::SmplPlot.Clear

	invoke RedrawWindow, [xsi].smplplot.hWnd, NULL, NULL, \
                   RDW_ERASE or RDW_INVALIDATE or RDW_UPDATENOW or RDW_ALLCHILDREN

    New TnsrFullProblem
    mov   xbx, xax
    mov   [xsi].TheProblemName, xbx
    OCall xbx::TnsrFullProblem.Init, NULL, nInputs, nOutputs
    OCall xbx::TnsrFullProblem.Inicia
    
    lea   xcx, [xsi].smplplot
    DbgHex xcx
    mov   [xbx].$Obj(TnsrFullProblem).smplplot, xcx

if 0
;	OCall [esi].bRun::BUTTONW.Init, esi, [esi].hWnd,  offset PropButtonWRun	
    push xax
;	OCall xax::TnsrFullProblem.Inicia
	pop xax
	mov [xax].$Obj(TnsrFullProblem).ejex, 0
	mov [xax].$Obj(TnsrFullProblem).seven, 1
	mov [xax].$Obj(TnsrFullProblem).cuales, 3
	mov [xax].$Obj(TnsrFullProblem).colors, $RGB(230,230,160)
                 
	;invope esi, CreateThread, NULL, 0, $MethodAddr(TestANN.Train), esi, 0, NULL
	;invoke CloseHandle,eax
	
;	OCall xsi.Train
	;mov [esi].hilo, eax
endif
                   
MethodEnd

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    TestANN.SelectGraphDef
; Purpose:   Copy selected grphic structure to SmplPlot.
; Arguments: None.
; Return:    None.
Method TestANN.SelectGraphDef, uses xsi xdi

    SetObject xbx
   
    mov xcx, 0;[xbx].MuestraA
    lea xax, GraphDefs
    mov xsi, [xax+xcx*POINTER]
   
    lea xdi, [xbx].smplplot.definition
    cld
    mov xcx , sizeof SmplGraphDef                 ; Size
    rep movsb
    
MethodEnd

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    TestANN.OnCommand
; Purpose:   Event procedure for WM_COMMAND message.
; Arguments: Arg1: First message parameter.
;            Arg2: Second message parameter.
; Return:    eax = Zero if handled.

Method TestANN.OnCommand, uses xsi xbx, wParam:WPARAM, lParam:LPARAM
    local cBuffer[MAX_PATH]:CHR, Dlg:$Obj(DialogAbout)
    local cText[1024]:CHR
    
    local mostra :dword

    DbgMessage wParam
    SetObject xsi
    mov xax, wParam

    .if ax == IDM_EXIT
       ;invoke SendMessage, [esi].hWnd, WM_SYSCOMMAND, SC_CLOSE, NULL
       ;xor eax, eax
    .elseif ax == IDM_ABOUT
        New Dlg::DialogAbout
        invoke LoadIcon, hInstance, offset szIcoName
        OCall Dlg::DialogAbout.Init, xsi, [xsi].hWnd, xax, offset szAboutText
        OCall Dlg::DialogAbout.Show
        OCall Dlg::DialogAbout.Done
        xor eax, eax
   
    ;.elseif ax == IDM_bRun
;		invope esi, CreateThread, NULL, 0, $MethodAddr(TestANN.Train), esi, 0, NULL
;	 	invoke CloseHandle,eax
;	 	mov [esi].hilo, eax
    
    .elseif ax == IDM_btRUN
        if 0
            OCall xsi.Train
        else
			invoke CreateThread, NULL, 0, $MethodAddr(TestANN.Train), xsi, 0, NULL
		    invoke CloseHandle, xax
	    endif
    .else
		invoke DefWindowProc, [xsi].hWnd, WM_COMMAND, wParam, lParam
    .endif
MethodEnd

Method TestANN.OnSize, uses xsi, wParam:WPARAM, lParam:LPARAM
    local dHeight:DWORD, dWidth:DWORD, dTop:DWORD
    local CtRect:RECT
    local porcentaje : dword , ancho1 : dword 
    local muestra : dword
    local ancho2: dword
    
    local rect:RECT
    
    .if wParam != SIZE_MINIMIZED
     
      	SetObject xsi
      	
      	invoke GetClientRect, [xsi].hWnd, addr CtRect
      	
      	mov	eax , CtRect.bottom
      	sub	eax , CtRect.top
      	sub	eax , 30
      	mov dHeight, eax
      	
      	mov	eax , CtRect.right
      	sub	eax , CtRect.left
      	sub	eax , 0
      	mov dWidth, eax

		invoke MoveWindow, [xsi].smplplot.hWnd, 0, 0, dWidth, dHeight , TRUE

		add   dHeight, 3
		shr   dWidth, 2
		
        mov   __ecx, dWidth
        sub   __ecx, 10
		invoke MoveWindow, [xsi].tx1.hWnd, 5, dHeight,__ecx , 24 , TRUE
		invoke MoveWindow, [xsi].tx2.hWnd, dWidth, dHeight,dWidth , 24 , TRUE

        mov   __ecx, dWidth
        shl   __ecx,1
		add   __ecx, dWidth
		invoke MoveWindow, [xsi].btRun.hWnd, __ecx, dHeight,dWidth , 24 , TRUE

    .endif
MethodEnd
; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    TestANN.OnPaint
; Purpose:   Event procedure for WM_PAINT message.
; Arguments: Arg1: First message parameter.
;            Arg2: Second message parameter.
; Return:    eax = Zero if handled.

Method TestANN.OnPaint, uses xsi, wParam:WPARAM, lParam:LPARAM
    local PS:PAINTSTRUCT, hDC:HDC, Rct:RECT
    local btn_hi   :DWORD
    local btn_lo   :DWORD
    
    SetObject xsi
    mov hDC, $invoke(BeginPaint, [xsi].hWnd, addr PS)

    invoke GetClientRect, [xsi].hWnd, addr Rct
    ;invoke DrawEdge, hDC, addr Rct, EDGE_SUNKEN, BF_RECT
    ;invoke DrawEdge, hDC, addr Rct, EDGE_ETCHED, BF_ADJUST

    invoke EndPaint, [xsi].hWnd, addr PS
    mov xax, TRUE
MethodEnd
 ;——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    TestANN.Done
; Purpose:   Free resources and closes and destroys all associated things.
; Arguments: None.
; Return:    Nothing.
Method TestANN.Done, uses xsi
	DbgText " TestANN Done"

	SetObject xsi

;    Destroy [xsi].TheProblemName
;	OCall [xsi].smplplot::SmplPlot.Clear

;    mov xax, [esi].IForgetTheName
;	OCall xax::TnsrFullProblem.Done
  
; 	ACall Done
MethodEnd

Method TestANN.Train, uses xsi xdi
	local i : xword, flgral1 : real8
	local lbuffer[32]:CHR 
	local fregTLS()

    DbgText "+TestANN.Train"
	SetObject xsi

	OCall [xsi].TheProblemName::TnsrFullProblem.TrainCharge
    if NetShort eq 1
        TrainingRuns = 1
    else
        TrainingRuns = 10000
    endif    
    
	ForLp i, 0, TrainingRuns
	    lea xdi, lbuffer
	    WriteFr xdi," Tanda = ¦UX5",i
	    invoke SetWindowText, [xsi].tx1.hWnd, addr lbuffer

		OCall [xsi].TheProblemName::TnsrFullProblem.TrainRun
		OCall [xsi].TheProblemName::TnsrFullProblem.Muestra2
        fstp flgral1
	    lea xdi, lbuffer
	    WriteFr xdi," R2 = ¦F87",flgral1
	    invoke SetWindowText, [xsi].tx2.hWnd, addr lbuffer
	    
		invoke RedrawWindow, [xsi].smplplot.hWnd, NULL, NULL, \
                RDW_ERASE or RDW_INVALIDATE or RDW_UPDATENOW or RDW_ALLCHILDREN
    Next i
	OCall [xsi].TheProblemName::TnsrFullProblem.TrainClean
    
;	OCall xax::TnsrFullProblem.Evaluate
    DbgText "-TestANN.Train"

MethodEnd

endif
