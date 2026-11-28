//{{AFX_INCLUDES()
#include "tchart.h"
//}}AFX_INCLUDES
#if !defined(AFX_HF_H__99F3C345_215B_4C91_B78A_AA20AA0BF755__INCLUDED_)
#define AFX_HF_H__99F3C345_215B_4C91_B78A_AA20AA0BF755__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HF.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHF dialog

class CHF : public CDialog
{
// Construction
public:
	CHF(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CHF)
	enum { IDD = IDD_DIALOG1 };
	CTChart	m_chart_fft;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHF)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CHF)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HF_H__99F3C345_215B_4C91_B78A_AA20AA0BF755__INCLUDED_)
