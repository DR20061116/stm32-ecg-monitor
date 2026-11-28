// HServDlg.h : header file
//
//{{AFX_INCLUDES()
#include "tchart.h"
//}}AFX_INCLUDES

#if !defined(AFX_HSERVDLG_H__797D3C46_9D74_45D1_88A3_A01188F20E64__INCLUDED_)
#define AFX_HSERVDLG_H__797D3C46_9D74_45D1_88A3_A01188F20E64__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CHServDlg dialog
class CHServDlg : public CDialog
{
// Construction
public:
	CHServDlg(CWnd* pParent = NULL);	// standard constructor
	void ReSize();
	POINT old; 
	int m_HeartRate;

/*	CDrawButton But_Save;*/


	BOOL ReadFromFileFlag;
	BOOL ReadFromInternetFlag;
	HANDLE GHFile;
	char flag_open,flag_save,flag_fft,flag_exit,flag_pause;
	char flag_stop;

	void BitmapChange();
	void freshHeartRate();
	
// Dialog Data
	//{{AFX_DATA(CHServDlg)
	enum { IDD = IDD_HSERV_DIALOG };
	CButton	m_setup;
	CButton	m_inf;
	CButton	m_open;
	CButton	m_file;
	CButton	m_fft;
	CButton	m_pause;
	CButton	m_save;
	CTChart	m_chart;
	CString	m_FilePath;
	CString	m_FileName;
	int		m_debug;
	CString	m_health;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHServDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	SOCKET m_socket;
	SOCKET m_TempSock;

	void initsocket();
	void GetDataFromString(char* buff,int BufferSize);
	void GetDataFromFile(char*buffer,int N);
	void SendMessageToSelfphone(SOCKET Client_Sock,char* s);
	void CheckFocus(CButton* cb,char* flag,WORD ID_BITMAP0,WORD ID_BITMAP1);
	// Generated message map functions
	//{{AFX_MSG(CHServDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnConnect(WPARAM wParam,LPARAM lParam);
	virtual void OnOK();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnButFile();
	afx_msg BOOL OnButPath();
	afx_msg void OnButSave();
	afx_msg void OnButFft();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnClose();
	afx_msg void OnButPause();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HSERVDLG_H__797D3C46_9D74_45D1_88A3_A01188F20E64__INCLUDED_)
