// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__2674C1D2_0FA0_4B02_83FE_45666ECD7045__INCLUDED_)
#define AFX_STDAFX_H__2674C1D2_0FA0_4B02_83FE_45666ECD7045__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT
#include "MATH.H"
#include "windows.h"
#include "winsock.h"
#include "DataStruct.h"



#define  eps 10e-20
#define MAXSIZE 1024
#define FFT_NUM 1024
#define FS      250
extern float Hf[MAXSIZE];
extern float Data[MAXSIZE];
extern int Port;
typedef struct
{
	CString age;		//年龄
	CString name;		//姓名
	CString gender;		//性别
	SOCKET user_socket;	//用户与服务器套接字
	BOOL flag;			//已连接标志位
	BOOL KnowFlag;		//连接并且发送姓名信息
}UserInf;
#define  MAXCLIENT 10
typedef struct 
{
	UserInf user[MAXCLIENT];
	int ClientNum;
}USERS;
#define WM_CONNECT WM_USER+1
#include <afxsock.h>		// MFC socket extensions

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__2674C1D2_0FA0_4B02_83FE_45666ECD7045__INCLUDED_)
