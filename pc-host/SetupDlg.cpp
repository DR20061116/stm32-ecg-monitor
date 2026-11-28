// SetupDlg.cpp : implementation file
//

#include "stdafx.h"
#include "HServ.h"
#include "SetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSetupDlg dialog
extern USERS users;
extern UserInf CurrentUser;

CSetupDlg::CSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSetupDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSetupDlg)
	m_port = _T("");
	m_Online = 0;
	//}}AFX_DATA_INIT
}


void CSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSetupDlg)
	DDX_Control(pDX, IDC_COMBO_USER, m_users);
	DDX_Control(pDX, IDC_COMBO1, m_ipList);
	DDX_Text(pDX, IDC_EDIT2, m_port);
	DDX_Text(pDX, IDC_EDIT1, m_Online);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSetupDlg, CDialog)
	//{{AFX_MSG_MAP(CSetupDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSetupDlg message handlers

int Port=2014;
BOOL CSetupDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();


	char SPort[10];
	sprintf(SPort,"%d",Port);
	m_port=SPort;

	CString  ip; 
	char hostname[128]; 
	gethostname(hostname,128);
	struct hostent *pHost = gethostbyname(hostname); 
	for (int i = 0; pHost != NULL && pHost->h_addr_list[i] != NULL;i++)
	{ 
				m_ipList.AddString(inet_ntoa(*(struct in_addr *)pHost->h_addr_list[i]));
	} 
	for(i=0;i<MAXCLIENT;i++)
	{
		if (users.user[i].KnowFlag==1)
		{
			m_users.InsertString(-1,users.user[i].name);
		}
	
	}
	m_users.SetCurSel(0);
	m_ipList.SetCurSel(2);
	m_Online=users.ClientNum;


	UpdateData(FALSE);
// TODO: Add extra initialization here

return TRUE;  // return TRUE unless you set the focus to a control
// EXCEPTION: OCX Property Pages should return FALSE
}

void CSetupDlg::OnOK() 
{
	// TODO: Add extra validation here
	CurrentUser=users.user[m_users.GetCurSel()];
	UpdateData(TRUE);

	Port=atoi((LPCTSTR)m_port);

	CDialog::OnOK();
}
