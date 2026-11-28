// DrawButton.cpp : implementation file
//

#include "stdafx.h"
#include "HServ.h"
#include "DrawButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDrawButton

CDrawButton::CDrawButton()
{
}

CDrawButton::~CDrawButton()
{
}


BEGIN_MESSAGE_MAP(CDrawButton, CButton)
	//{{AFX_MSG_MAP(CDrawButton)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDrawButton message handlers

// void CDrawButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
// {
// 	// TODO: Add your code to draw the specified item
// 	CDC dc; 
// 	CRect rect=lpDrawItemStruct->rcItem;//得到按键区域 
// 	CString sCaption; 
// 	dc.Attach(lpDrawItemStruct->hDC); //得到设备环境CDC 
// 	VERIFY(lpDrawItemStruct->CtlType==ODT_BUTTON); 
// 	GetWindowText(sCaption);//得到按键的标题 
// 	dc.SetBkMode(TRANSPARENT);//透明显示 
// /*	CFont* m_pOldFont=dc.SelectObject(m_font); */
// 	dc.DrawText(sCaption,&rect,DT_CENTER|DT_VCENTER|DT_SINGLELINE); 
// 	dc.SelectObject(m_pOldFont); 
// 
// 	
// }
