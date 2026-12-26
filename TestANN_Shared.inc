; ==================================================================================================
; Title:      TestANN_Shared.inc
; Author:     Héctor S. Enrique
; Version:    C.1.1
; Purpose:    Basic ObjAsm Application
; Notes:      Version C.1.0, January 2027
;               - First release.
; ==================================================================================================


;General information
APP_TITLE                     textequ   <TestANN>
ABOUT_TEXT                    textequ   <TestANN>
COPYRIGHT                     textequ   <Héctor S. Enrique   January 2027> 
VER_FILEVERSION               equ       1,0,0,0
VER_FILEVERSION_STR           textequ   <1.0>
VER_PRODUCTVERSION            equ       1,0,0,0
VER_PRODUCTVERSION_STR        equ       <1.0>

;Build information - updated automatically -
BUILD_NUMBER                  equ       1214
BUILD_DATE_STR                textequ   <26/12/2026>
BUILD_BITNESS                 equ       32
BUILD_MODE                    equ       RLS

;Menu IDs
IDM_EXIT                      equ       1000
IDM_HELPA                     equ       1001
IDM_HELPD                     equ       1002
IDM_ABOUT                     equ       1999

IDC_TEXT_ABOUT                equ       100

BUILD_BIN_FORMAT              equ       EXE
BUILD_BIN_SUFFIX_STR          textequ   <>
