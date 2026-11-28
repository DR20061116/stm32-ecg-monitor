; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CSetupDlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "HServ.h"

ClassCount=6
Class1=CHServApp
Class2=CHServDlg
Class3=CAboutDlg

ResourceCount=5
Resource1=IDD_HSERV_DIALOG
Resource2=IDR_MAINFRAME
Resource3=IDD_DIALOG1
Class4=CHF
Class5=CDrawButton
Resource4=IDD_ABOUTBOX
Class6=CSetupDlg
Resource5=IDD_DIALOG_SETUP

[CLS:CHServApp]
Type=0
HeaderFile=HServ.h
ImplementationFile=HServ.cpp
Filter=N
LastObject=CHServApp

[CLS:CHServDlg]
Type=0
HeaderFile=HServDlg.h
ImplementationFile=HServDlg.cpp
Filter=D
BaseClass=CDialog
VirtualFilter=dWC
LastObject=CHServDlg

[CLS:CAboutDlg]
Type=0
HeaderFile=HServDlg.h
ImplementationFile=HServDlg.cpp
Filter=D
LastObject=CAboutDlg
BaseClass=CDialog
VirtualFilter=dWC

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=5
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889
Control5=IDC_STATIC_PORT,static,1342308352

[DLG:IDD_HSERV_DIALOG]
Type=1
Class=CHServDlg
ControlCount=11
Control1=IDC_TCHART1,{B6C10489-FB89-11D4-93C9-006008A7EED4},1342242816
Control2=IDC_EDIT2,edit,1082196096
Control3=IDC_BUT_FILE,button,1342275712
Control4=IDC_EDIT_PATH,edit,1082196096
Control5=IDC_BUT_PATH,button,1073840128
Control6=IDOK,button,1342275713
Control7=IDC_BUT_FFT,button,1342275712
Control8=IDC_BUT_SAVE,button,1342275712
Control9=IDC_EDIT_HEALTH,edit,1350633476
Control10=IDC_BUT_PAUSE,button,1342275712
Control11=IDC_BUT_INF,button,1342242944

[DLG:IDD_DIALOG1]
Type=1
Class=CHF
ControlCount=2
Control1=IDOK,button,1342242817
Control2=IDC_TCHART_FFT,{B6C10489-FB89-11D4-93C9-006008A7EED4},1342242816

[CLS:CHF]
Type=0
HeaderFile=HF.h
ImplementationFile=HF.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=IDOK

[CLS:CDrawButton]
Type=0
HeaderFile=DrawButton.h
ImplementationFile=DrawButton.cpp
BaseClass=CButton
Filter=W
VirtualFilter=BWC
LastObject=CDrawButton

[DLG:IDD_DIALOG_SETUP]
Type=1
Class=CSetupDlg
ControlCount=11
Control1=IDOK,button,1342242817
Control2=IDC_STATIC,static,1342308352
Control3=IDC_STATIC,static,1342308352
Control4=IDC_EDIT2,edit,1350631552
Control5=IDC_COMBO1,combobox,1344340226
Control6=IDC_STATIC,button,1342177287
Control7=IDC_COMBO_USER,combobox,1344340226
Control8=IDC_STATIC,button,1342177287
Control9=IDC_EDIT1,edit,1350631552
Control10=IDC_STATIC,static,1342308352
Control11=IDC_STATIC,static,1342308352

[CLS:CSetupDlg]
Type=0
HeaderFile=SetupDlg.h
ImplementationFile=SetupDlg.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=IDC_EDIT_SPEED

