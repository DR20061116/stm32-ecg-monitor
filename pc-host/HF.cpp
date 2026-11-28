// HF.cpp : implementation file
//

#include "stdafx.h"
#include "HServ.h"
#include "HF.h"
#include "math.h"
#include "fft.h"


#include "axis.h"
#include "axes.h"
#include "scroll.h"
#include "series.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHF dialog


CHF::CHF(CWnd* pParent /*=NULL*/)
	: CDialog(CHF::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHF)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CHF::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHF)
	DDX_Control(pDX, IDC_TCHART_FFT, m_chart_fft);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHF, CDialog)
	//{{AFX_MSG_MAP(CHF)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHF message handlers

BOOL CHF::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::Create(IDD, pParentWnd);
}

BOOL CHF::OnInitDialog() 
{
	CDialog::OnInitDialog();
		
	// TODO: Add extra initialization here
	char temp[10];
	for(unsigned int i = 0;i<m_chart_fft.GetSeriesCount();i++) 
	{
		((CSeries)m_chart_fft.Series(i)).Clear();
	}

	for(i=0;i<FFT_NUM/2;i++)
	{
		sprintf(temp,"%d",i*FS/FFT_NUM);
		m_chart_fft.Series(0).AddXY(i, Hf[i],temp, RGB(255,0,255));
		
	}	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHF::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here

	CRect  rect;  
	GetClientRect(&rect);  
	CDC  dcMem;  
	dcMem.CreateCompatibleDC(&dc);  
	CBitmap  bmpBackground;  
	bmpBackground.LoadBitmap(IDB_BITMAP_CHILD); 
	//IDB_BITMAP是你自己的图对应的ID
	BITMAP  bitmap;  
	bmpBackground.GetBitmap(&bitmap);  
	CBitmap  *pbmpOld=dcMem.SelectObject(&bmpBackground); dc.StretchBlt(0,0,rect.Width(),rect.Height(),&dcMem,0,0,  
	bitmap.bmWidth,bitmap.bmHeight,SRCCOPY);  
	
	// Do not call CDialog::OnPaint() for painting messages
}
