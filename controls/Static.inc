; ==================================================================================================
; Title:   STATIC.inc
; Author:  G. Friedrich
; Version: 1.0.0
; Purpose: ObjAsm32 support for STATIC objects based on common controls Version 5.81.
; Notes:   Version 1.0.0, December 2003
;            -	 First release.
;		- modified from ComboBox, HSE, October 2015
; ==================================================================================================

;StaticID equ 2502

DEF_STATIC struc
  xCtlID      XWORD     ?         ;Contol ID
  dStyle      DWORD     ?         ;Style
  dExStyle    DWORD     ?         ;Extended style
  pTitle      PSTRING   ?         ;-> Window title
  union
    rect        RECT      {}
    struct
      sdPosX    SDWORD    ?         ;X position
      sdPosY    SDWORD    ?         ;Y position
      dWidth    DWORD     ?         ;Width
      dHeight   DWORD     ?         ;Height
    ends
  ends
DEF_STATIC ends
PDEF_STATIC typedef ptr DEF_STATIC

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Object:  STATIC
; Purpose: Implement a thin wrapper around the STATIC GDI object.

Object STATIC, StaticID, WinControl                 ;Class "STATIC"
  RedefineMethod    Done
  RedefineMethod    Init,         POINTER, HWND, PDEF_STATIC
  RedefineMethod    WndProc,      DWORD, WPARAM, LPARAM
ObjectEnd


; ==================================================================================================

if IMPLEMENT

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    STATIC.Done
; Purpose:   Finalize the STATIC object.
; Arguments: None.
; Return:    Nothing.

Method STATIC.Done, uses xsi
    SetObject xsi
    Unsubclass STATIC                           ;Uses xsi
    ACall xsi.Done
MethodEnd

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    STATIC.Init
; Purpose:   Initialize the STATIC object.
; Arguments: Arg1: -> Owner object.
;            Arg2: Parent window HANDLE.
;            Arg3: -> DEF_STATIC initialization structure.
; Return:    Nothing.

Method STATIC.Init, uses xsi @if64bits(r12), pOwner:POINTER, hParent:HWND, pDefStruc:PDEF_STATIC
    SetObject xsi
    mov _ecx, pDefStruc
    assume _ecx:PDEF_STATIC
    mov __eax, [_ecx].dStyle
    or __eax, WS_CHILD or WS_VISIBLE ;or WS_CLIPSIBLINGS
    invoke CreateWindowEx, [_ecx].dExStyle, $OfsCStr("STATIC"), [_ecx].pTitle, __eax, \
                           [_ecx].sdPosX, [_ecx].sdPosY, [_ecx].dWidth, [_ecx].dHeight, \
                           hParent, [_ecx].xCtlID, hInstance, 0
    assume _ecx:NOTHING
    ACall xsi.Init, pOwner, xax
    Subclass STATIC                             ;Uses xsi
MethodEnd

; ——————————————————————————————————————————————————————————————————————————————————————————————————
; Method:    STATIC.WndProc
; Purpose:   Processing of window messages. Before invoking it, the window must be subclassed.
; Arguments: Arg1: Message identifier.
;            Arg2: First message parameter.
;            Arg3: Second message parameter.
; Return:    xax = This value is the result of the message processing and depends on the message ID.
; Note:      Window HANDLE is passed in pSelf (hidden argument).

Method STATIC.WndProc,, uMsg:DWORD, wParam:WPARAM, lParam:LPARAM
    GetSubclassingInst STATIC, pSelf
    OCall xax::STATIC.Dispatch, pSelf, uMsg, wParam, lParam
MethodEnd

endif