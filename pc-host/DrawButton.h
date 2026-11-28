#if !defined(AFX_DRAWBUTTON_H__EDB1264E_399E_4DC6_AEA5_CA559345774E__INCLUDED_)
#define AFX_DRAWBUTTON_H__EDB1264E_399E_4DC6_AEA5_CA559345774E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DrawButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDrawButton window

class CDrawButton : public CButton
{
// Construction
public:
	CDrawButton();
	CFont m_font;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDrawButton)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDrawButton();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDrawButton)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DRAWBUTTON_H__EDB1264E_399E_4DC6_AEA5_CA559345774E__INCLUDED_)
