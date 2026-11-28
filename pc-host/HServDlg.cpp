// HServDlg.cpp : implementation file
//
#include "stdafx.h"
#include "HServ.h"
#include "HServDlg.h"
#include "axis.h"
#include "axes.h"
#include "scroll.h"
#include "series.h"
#include "string.h"
#include <afxtempl.h>//CList类需要的头文件
#include "SetupDlg.h"

#include "fft.h"
#include "Filter.h"
#include "math.h"
#include "HF.h"
#include "Analyze.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

//====显示框格式
//==模式一：用户已连接，接收显示数据，显示姓名，性别，心率信息
//==模式二：读取文件，显示心率，用户姓名，性别，姓名
//==模式三：未读取文件和用户连接
float Hf[MAXSIZE];//频谱数据
float Data[MAXSIZE];//时域数据
int FileBuffer[1024];//从文件中一次读取1024个数据
#define MIN_DISTANCE 25
CList<int,int> reclist;
USERS users;
UserInf CurrentUser;

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	
	// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA
	
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	
	// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
//{{AFX_MSG_MAP(CAboutDlg)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHServDlg dialog

CHServDlg::CHServDlg(CWnd* pParent /*=NULL*/)
: CDialog(CHServDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHServDlg)
	m_FilePath = _T("");
	m_FileName = _T("");
	m_debug = 0;
	m_health = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	flag_open=-1;flag_save=-1;flag_fft=-1;flag_exit=-1;flag_pause=-1;
	flag_stop=1;
}

void CHServDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHServDlg)
	DDX_Control(pDX, IDOK, m_setup);
	DDX_Control(pDX, IDC_BUT_INF, m_inf);
	DDX_Control(pDX, IDC_BUT_PATH, m_open);
	DDX_Control(pDX, IDC_BUT_FILE, m_file);
	DDX_Control(pDX, IDC_BUT_FFT, m_fft);
	DDX_Control(pDX, IDC_BUT_PAUSE, m_pause);
	DDX_Control(pDX, IDC_BUT_SAVE, m_save);
	DDX_Control(pDX, IDC_TCHART1, m_chart);
	DDX_Text(pDX, IDC_EDIT_PATH, m_FilePath);
	DDX_Text(pDX, IDC_EDIT2, m_FileName);
	DDX_Text(pDX, IDC_EDIT_HEALTH, m_health);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHServDlg, CDialog)
//{{AFX_MSG_MAP(CHServDlg)
ON_WM_SYSCOMMAND()
ON_WM_PAINT()
ON_WM_QUERYDRAGICON()
ON_WM_TIMER()
ON_MESSAGE(WM_CONNECT,OnConnect)
ON_WM_SIZE()
ON_BN_CLICKED(IDC_BUT_FILE, OnButFile)
ON_BN_CLICKED(IDC_BUT_PATH, OnButPath)
ON_BN_CLICKED(IDC_BUT_SAVE, OnButSave)
ON_BN_CLICKED(IDC_BUT_FFT, OnButFft)
ON_WM_CTLCOLOR()
ON_WM_LBUTTONDBLCLK()
ON_WM_CLOSE()
ON_BN_CLICKED(IDC_BUT_PAUSE, OnButPause)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHServDlg message handlers

BOOL CHServDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	// Add "About..." menu item to system menu.
	
	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);
	
	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}
	
	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	CRect rect;      
	GetClientRect(&rect);     //取客户区大小    
	old.x=rect.right-rect.left;  
	old.y=rect.bottom-rect.top;  
	//===================================================================================================
	
	HBITMAP hBitmap;
	
	m_save.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_SAVE),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_save.SetBitmap(hBitmap);
	
	m_fft.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_FFT),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_fft.SetBitmap(hBitmap);
	
	m_file.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_OPEN),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_file.SetBitmap(hBitmap);
	
	m_inf.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_INF),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_inf.SetBitmap(hBitmap);
	
	m_setup.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_SET),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_setup.SetBitmap(hBitmap);
	
	m_pause.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_START),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_pause.SetBitmap(hBitmap);
	
	
	//==================================================================================================
	/*	pSysMenu = GetSystemMenu(FALSE);*/
	//     if (pSysMenu != NULL)
	//     {
	// 		 pSysMenu->RemoveMenu(1,MF_BYPOSITION);
	// /*        pSysMenu->EnableMenuItem(SC_CLOSE, TRUE);*/
	//     }
	
	initsocket();
	ReadFromFileFlag=0;
	ReadFromInternetFlag=0;
	//m_chart.Series(0).FillSampleValues(50);
	memset(Data,MAXSIZE,sizeof(UINT));
	for(unsigned int i=0;i<MAXSIZE;i++)
	{
		Data[i]=0;
		m_chart.Series(0).AddXY(i, NULL,NULL, RGB(0,0,0));
	}	
	
	for (i=0;i<MAXCLIENT;i++)
	{
		users.user[i].age="";
		users.user[i].flag=0;
		users.user[i].gender="";
		users.user[i].KnowFlag=0;
		users.user[i].name="";
		users.user[i].user_socket=0;
	}
	
	//====================DEBUG===========================================
	//开始时，赋一个50HZ，看看陷波器的效果
	// 	for(i=0; i<MAXSIZE; i++)
	// 	{
	// 		Data[i]=1000*sin(2*PI*50*i/FS);
	// 	}
	//=====================================================================
	SetTimer(1,50,NULL);
	SetTimer(2,100,NULL);
	SetTimer(3,5000,NULL);
	SetTimer(4,1000,NULL);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CHServDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}
// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CHServDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting
		
		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);
		
		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;
		
		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC  dc(this);  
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
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CHServDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CHServDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	#define  MAXSHIFT 5
	static int FileIndex=0;
	static int CurrentIndex=0;
	long i=0,j=0;
	static int DrawFirstFlag=1;
	switch(nIDEvent)
	{
	case 1:	
		{
			if (ReadFromFileFlag==1&&ReadFromInternetFlag==0)
			{
				for(i=MAXSHIFT+1;i>0;i--)
				{
				
					Data[FileIndex]=FileBuffer[FileIndex];
					FileIndex++;
					if (FileIndex==MAXSIZE)
					{
						FileIndex=0;
						ReadFromFileFlag=0;
						break;
					}
				}
				CurrentIndex=FileIndex;
			}
			if (ReadFromInternetFlag==1&&ReadFromFileFlag==0)
			{
				for(i=MAXSHIFT+1;i>0;i--)
				{
					if (!reclist.IsEmpty())
					{
						Data[CurrentIndex]=reclist.RemoveHead();	
						CurrentIndex++;
					}
					else
					{
						Data[CurrentIndex]=0;
						CurrentIndex++;
					}
				}
			}
				
				//==============画之前，先清理掉屏幕上的所有点===================
				for(j = 0;j<m_chart.GetSeriesCount();j++) 
				{
					((CSeries)m_chart.Series(j)).Clear();
				}
				
				
				for(j=0; j<MAXSIZE; j++)
				{
					if (j<CurrentIndex||((j>CurrentIndex+50)&&DrawFirstFlag==0))
					{
						m_chart.Series(0).AddXY(j, Data[j],NULL, RGB(255,0,0));
					}
					else
					{
						m_chart.Series(0).AddXY(j, Data[j],NULL, RGB(0,0,0));
					}	
				}
				if (CurrentIndex>=1023)
				{
					CurrentIndex=0;
					DrawFirstFlag=0;
					for(unsigned int i=0;i<MAXSIZE;i++)
					{
						if (j<CurrentIndex||j>CurrentIndex+50)
						{
							m_chart.Series(0).AddXY(j, Data[j],NULL, RGB(255,0,0));
						}
						else
						{
							m_chart.Series(0).AddXY(j, Data[j],NULL, RGB(0,0,0));
						}	
					}	
					
				}
				
				//======================心率计算部分======================================
				char temp[100];
				if (ReadFromInternetFlag||ReadFromFileFlag)
				{
					if (CurrentUser.KnowFlag==1)
					{
						m_health="姓名:"+CurrentUser.name+"\r\n性别:"+CurrentUser.gender+"\r\n年龄:"+CurrentUser.age;
						if (m_HeartRate>=50&&m_HeartRate<=120)
						{
							sprintf(temp,"\r\n心率:%d,正常",m_HeartRate);
							m_health+=temp;
						}
						else
						{
							sprintf(temp,"\r\n心率:%d,异常",m_HeartRate);
							m_health+=temp;
						}
						UpdateData(FALSE);	
					}
				}
			}break;
			
	case 2:
		{
			CheckFocus(&m_save,&flag_save,IDB_BITMAP_SAVE,IDB_BITMAP_SAVE1);
			CheckFocus(&m_setup,&flag_exit,IDB_BITMAP_SET,IDB_BITMAP_SET1);
			CheckFocus(&m_file,&flag_open,IDB_BITMAP_OPEN,IDB_BITMAP_OPEN1);
			CheckFocus(&m_fft,&flag_fft,IDB_BITMAP_FFT,IDB_BITMAP_FFT1);
			if (flag_stop==0)
			{
				CheckFocus(&m_pause,&flag_pause,IDB_BITMAP_PAUSE,IDB_BITMAP_PAUSE1);
			}
			else
			{
				CheckFocus(&m_pause,&flag_pause,IDB_BITMAP_START,IDB_BITMAP_START1);
			}
		}
		break;
	case 3:
		{
			char m_heart[10];
			sprintf(m_heart,"*%d\n",m_HeartRate);
			SendMessageToSelfphone(CurrentUser.user_socket,m_heart);
			for (int index=0;index<MAXCLIENT;index++)
			{
				if (users.user[index].KnowFlag!=0)
				{
					int flag=send(users.user[index].user_socket,"00",2,0);
					if (flag==SOCKET_ERROR)
					{
						users.ClientNum--;
						closesocket(users.user[index].user_socket);
						users.user[index].user_socket=0;
						users.user[index].KnowFlag=0;
						users.user[index].age="";
						users.user[index].flag=0;
						users.user[index].gender="";
						if (CurrentUser.name==users.user[index].name)
						{
							char temp_arry[10];
							CurrentUser=users.user[index];
							CurrentUser.name="";
							sprintf(temp_arry,"用户:%s\r\n已断开连接",users.user[index].name.GetBuffer(6));	
							m_health=temp_arry;
							UpdateData(FALSE);
						}
						users.user[index].name="";
					}
				}
			}
			
		}break;
	case 4:
		{
			if (ReadFromInternetFlag||ReadFromFileFlag)
			{
				freshHeartRate();
			}
		}break;
	}
	CDialog::OnTimer(nIDEvent);
}
void CHServDlg::initsocket()
{
	// 	//===获取主机IP
	// 	char hostname[50];
	// 	int Result;
	// 	Result=gethostname(hostname,50);
	// 	if (Result!=0)
	// 	{
	// 		MessageBox("主机查找错误",MB_OK);
	// 		return FALSE;
	// 	}
	// 	HOSTENT *host;
	// 	CString str_temp;
	// 	host = gethostbyname((LPCTSTR)hostname);	
	WSADATA wsa;
	::WSAStartup(MAKEWORD(2,0),&wsa);
	m_socket=socket(AF_INET,SOCK_STREAM,0);
	::WSAAsyncSelect(m_socket,this->m_hWnd,WM_CONNECT,FD_ACCEPT|FD_READ|FD_CLOSE);
	SOCKADDR_IN addr;
	addr.sin_addr.S_un.S_addr=htonl(INADDR_ANY);
	addr.sin_family=AF_INET;
	addr.sin_port=htons(Port);
	bind(m_socket,(SOCKADDR*)&addr,sizeof(sockaddr));
	listen(m_socket,MAXCLIENT);
}
void CHServDlg::OnConnect(WPARAM wParam,LPARAM lParam)
{
	
	switch(lParam)
	{
	case FD_ACCEPT:
		{
			SOCKADDR addr ;
			int len;
			len=sizeof(SOCKADDR) ;
			m_TempSock=accept(m_socket,(SOCKADDR*)&addr,&len);
			/*MessageBox("用户已连接",MB_OK);*/
			char testmessage[100]="hello,how are you?";
			for (int i=0;i<MAXCLIENT;i++)
			{
				if (users.user[i].flag==0)
				{
					users.user[i].flag=1;
					break;
				}
			}
			SendMessageToSelfphone(m_TempSock,testmessage);
			ReadFromInternetFlag=1;
			flag_stop=0;
		}break;
	case FD_READ:
		{
			unsigned int count=0;
			char buffer[1400];
			char fd_read_flag=0;
			//加入新用户
			for (int i=0;i<MAXCLIENT;i++)
			{
				if (users.user[i].flag==1&&users.user[i].KnowFlag==0)//已连接但没有姓名信息
				{
					/*					MessageBox("新用户加入");*/
					count=recv(m_TempSock,buffer,1300,0);
					buffer[count]='\0';
					GetDataFromString(buffer,strlen(buffer));
					fd_read_flag=1;
				}
			}
			if (fd_read_flag==0)
			{
				count=recv(CurrentUser.user_socket,buffer,1300,0);
				if (count!=-1)
				{
					/*					MessageBox("当前用户");*/
					buffer[count]='\0';
					GetDataFromString(buffer,strlen(buffer));
				}
				else//接收不需要的数据，防止接收阻塞
				{
					
					for (int i=0;i<MAXCLIENT;i++)
					{
						if (recv(users.user[i].user_socket,buffer,1300,0)!=-1)
						{
							break;
						}
					}
				}
			}
		}break;
	}
}


void ANSItoUTF8(CString &strAnsi)
{
	//获取转换为宽字节后需要的缓冲区大小，创建宽字节缓冲区，936为简体中文GB2312代码页
	UINT nLen = MultiByteToWideChar(936,NULL,strAnsi,-1,NULL,NULL);
	WCHAR *wszBuffer = new WCHAR[nLen+1];
	nLen = MultiByteToWideChar(936,NULL,strAnsi,-1,wszBuffer,nLen);
	wszBuffer[nLen] = 0;
	//获取转为UTF8多字节后需要的缓冲区大小，创建多字节缓冲区
	nLen = WideCharToMultiByte(CP_UTF8,NULL,wszBuffer,-1,NULL,NULL,NULL,NULL);
	CHAR *szBuffer = new CHAR[nLen+1];
	nLen = WideCharToMultiByte(CP_UTF8,NULL,wszBuffer,-1,szBuffer,nLen,NULL,NULL);
	szBuffer[nLen] = 0;
	
	strAnsi = szBuffer;
	//内存清理
	delete []wszBuffer;
	delete []szBuffer;
}


//=====将接收的到的UTF8转换到 CP_ACP ANSI=============================
CString UTF8ToGB(const char* str) 
{ 
	CString result; 
	WCHAR *strSrc; 
	TCHAR *szRes; 
	
	//获得临时变量的大小 
	int i = MultiByteToWideChar(CP_UTF8, 0, str, -1, NULL, 0); 
	strSrc = new WCHAR[i+1]; 
	MultiByteToWideChar(CP_UTF8, 0, str, -1, strSrc, i); 
	
	//获得临时变量的大小 
	i = WideCharToMultiByte(CP_ACP, 0, strSrc, -1, NULL, 0, NULL, NULL); 
	szRes = new TCHAR[i+1]; 
	WideCharToMultiByte(CP_ACP, 0, strSrc, -1, szRes, i, NULL, NULL); 
	
	result = szRes; 
	delete []strSrc; 
	delete []szRes; 
	
	return result; 
}
//===============================================================================
void CHServDlg::GetDataFromString(char* buffer,int BufferSize)
{
	char temp[8];
	unsigned int i=1,count=0;
	//接收心电数据
	/*	MessageBox(buffer);*/
	if(buffer[0]=='@')
	{
		while((buffer[i]!='$')&&(i<BufferSize))
		{
			if(buffer[i]!='|')
			{
				register char chartemp;
				chartemp=buffer[i];
				if ((chartemp>='0')&&(chartemp<='9')||(chartemp=='-'))
				{
					temp[count]=buffer[i];
					count++;
				}
			}
			else
			{
				temp[count]='\0';
				if (count==5)
				{
					reclist.AddTail((int)atoi(temp));
				}
				count=0;
			}
			i++;
		}
	}
	//接收用户信息
	else
	{	
		CString str; 
		str=UTF8ToGB(buffer);
		if (str.Mid(0,1)=='<')
		{
			/*			MessageBox(str.GetBuffer(str.GetLength()));*/
			UserInf u_temp;	
			u_temp.name=str.Mid(1,6);
			u_temp.age=str.Mid(7,3);
			u_temp.gender=str.Mid(10,2);
			u_temp.KnowFlag=1;
			u_temp.user_socket=m_TempSock;
			u_temp.flag=1;
			for (int a=0;a<MAXCLIENT;a++)
			{
				if (users.user[a].name==u_temp.name)
				{
					MessageBox("不要重复连接");
					return;
				}
			}
			
			if (CurrentUser.KnowFlag==0)
			{
				CurrentUser=u_temp;
			}
			for (int j=0;j<MAXCLIENT;j++)
			{
				if (users.user[j].flag==1&&users.user[j].KnowFlag==0)//已连接但没有姓名信息
				{
					users.user[j]=u_temp;
					break;
				}
			}
			users.ClientNum++;
		}
		
	}
}
void CHServDlg::OnOK() 
{
	CSetupDlg dlg;
	dlg.DoModal();
}

void CHServDlg::OnSize(UINT nType, int cx, int cy) 
{
	static BOOL flag=0;
	// TODO: Add your message handler code here  
	   if (nType==SIZE_RESTORED||nType==SIZE_MAXIMIZED)  
	   {  
		   CHServDlg::ReSize();  
		   if (flag==1)
		   {
			   BitmapChange();
		   }
		   flag=1;
	   } 
	   
	   CDialog::OnSize(nType, cx, cy);
	   
}

void CHServDlg::ReSize()  
{  
	float fsp[2];  
	POINT Newp;					//获取现在对话框的大小  
	CRect recta;      
	GetClientRect(&recta);     //取客户区大小    
	Newp.x=recta.right-recta.left;  
	Newp.y=recta.bottom-recta.top;  
	fsp[0]=(float)Newp.x/old.x;  
	fsp[1]=(float)Newp.y/old.y;  
	CRect Rect;  
	int woc;  
	CPoint OldTLPoint,TLPoint; //左上角  
	CPoint OldBRPoint,BRPoint; //右下角  
	HWND  hwndChild=::GetWindow(m_hWnd,GW_CHILD);  //列出所有控件    
	while(hwndChild)      
	{      
		woc=::GetDlgCtrlID(hwndChild);//取得ID  
		GetDlgItem(woc)->GetWindowRect(Rect);    
		ScreenToClient(Rect);    
		OldTLPoint = Rect.TopLeft();    
		TLPoint.x = long(OldTLPoint.x*fsp[0]);    
		TLPoint.y = long(OldTLPoint.y*fsp[1]);    
		OldBRPoint = Rect.BottomRight();    
		BRPoint.x = long(OldBRPoint.x *fsp[0]);    
		BRPoint.y = long(OldBRPoint.y *fsp[1]);    
		Rect.SetRect(TLPoint,BRPoint);    
		GetDlgItem(woc)->MoveWindow(Rect,TRUE);  
		hwndChild=::GetWindow(hwndChild, GW_HWNDNEXT);      
	}  
	old=Newp;  
}  


void CHServDlg::OnButFile() 
{
	// TODO: Add your control notification handler code here
	
	CString strFile = _T("");
	
    CFileDialog    dlgFile(TRUE, NULL, NULL, OFN_HIDEREADONLY, _T("文本文件 (*.txt)|*.txt|All Files (*.*)|*.*||"), NULL);
	
    if (dlgFile.DoModal())
    {
        strFile = dlgFile.GetPathName();
    }
	
	m_FileName=strFile;
	UpdateData(FALSE);
	
	//=====读取文件=====================================================
	DWORD nBytesToRead; // number of bytes to read
	
	char intempstring[101];
	CString InBuffer;
	nBytesToRead=100;
	HANDLE fhandle=CreateFile(m_FileName,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
	if (INVALID_HANDLE_VALUE==fhandle)
	{
		return ;
	}
	GHFile=fhandle;
	DWORD nBytesRead=0; // number of bytes read
	BOOL bResult;
	do 
	{
		bResult = ReadFile(GHFile, intempstring,nBytesToRead, &nBytesRead, NULL); 
		intempstring[100]='\0';
		InBuffer+=intempstring;
	} while (!(bResult&&(nBytesRead==0)));
	
	GetDataFromFile((char*)(LPCTSTR)InBuffer,InBuffer.GetLength());//从文件中读到数据
	m_health="文件已成功载入，点击START观看";
	UpdateData(FALSE);
}

BOOL CHServDlg::OnButPath() 
{
	// TODO: Add your control notification handler code here
	char szPath[MAX_PATH];     //存放选择的目录路径 
    CString str;
	
    ZeroMemory(szPath, sizeof(szPath));   
	
    BROWSEINFO bi;   
    bi.hwndOwner = m_hWnd;   
    bi.pidlRoot = NULL;   
    bi.pszDisplayName = szPath;   
    bi.lpszTitle = "请选择需要保存的目录：";   
    bi.ulFlags = 0;   
    bi.lpfn = NULL;   
    bi.lParam = 0;   
    bi.iImage = 0;   
    //弹出选择目录对话框
    LPITEMIDLIST lp = SHBrowseForFolder(&bi);   
	
    if(lp && SHGetPathFromIDList(lp, szPath))   
    {
        m_FilePath=szPath;
		UpdateData(FALSE); 
		return 1;
    }
    else   
    {
		AfxMessageBox("无效的目录，请重新选择");
		return 0;
	}
}

//==========从文件中读取数据====
void CHServDlg::GetDataFromFile(char* buffer,int N)
{
	unsigned long j=0;
	char temp_arr[15],count=0;
	float f_temp=0;
	for (long i=0;i<MAXSIZE;i++)
	{
		if (i>=N/5)
		{
			break;
		}
		while (buffer[j]!=10)
		{
			if (j==0)
			{
				CString temp(buffer);
				CurrentUser.name=temp.Mid(0,6);		//姓名6个字节
				CurrentUser.age=temp.Mid(6,3);		//年龄 3个字节
				CurrentUser.gender=temp.Mid(9,2);	//性别 2个字节
				CurrentUser.KnowFlag=1;
				j=6+2+3+1;
			}
			if (j>=strlen(buffer))
			{
				break;
			}
			temp_arr[count]=buffer[j];
			count++;
			j++;
		}
		j+=1;
		temp_arr[count]='\0';
		f_temp=1000*atof(temp_arr);
		FileBuffer[i]=f_temp;
		count=0;
	}
}

void CHServDlg::OnButSave() 
{
	// TODO: Add your control notification handler code here
	if (OnButPath()==0)
	{
		return ;
	}
	DWORD oNumber;
	char tempArr[20];
	char buff[8*MAXSIZE]="";
	float f_temp=0;
	
	sprintf(tempArr,"%s%s%s\r\n",CurrentUser.name.GetBuffer(6),CurrentUser.age.GetBuffer(3),CurrentUser.gender.GetBuffer(2));
	strcat(buff,tempArr);
	for (int i=0;i<MAXSIZE;i++)
	{
		f_temp=(float)(Data[i])/1000;
		sprintf(tempArr,"%.3f\n",f_temp);
		strcat(buff,tempArr);
	}
	/* 	MessageBox(buff);*/
	
	if (m_FilePath==NULL)
	{
		MessageBox("目录不能为空");
		return ;
	}
	HANDLE hFile=CreateFile(m_FilePath+_T("\\heart.txt"),GENERIC_WRITE,FILE_SHARE_WRITE,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
	
	
	bool flag=WriteFile(hFile,buff,MAXSIZE*8,&oNumber,NULL);
	if (flag)
	{
		MessageBox("文件已保存",MB_OK);
	}
	FlushFileBuffers(hFile);
	CloseHandle(hFile);
}
void CHServDlg::OnButFft() 
{
	Complex CData[1024];
	for (int i=0;i<FFT_NUM;i++)
	{
		if (i>=MAXSIZE)
		{
			CData[i].Re=0;
			CData[i].Im=0;
		}
		else
		{
			CData[i].Re=Data[i];
			CData[i].Im=0;
		}
	}
	fft(&CData[0],FFT_NUM);
	for (i=0;i<FFT_NUM/2;i++)
	{
		Hf[i]=(float)sqrt((double)CData[i].Re*CData[i].Re+(double)CData[i].Im*CData[i].Im);	
		Hf[i]=Hf[i]/(FFT_NUM/2);
		
		if (i==0)
		{
			Hf[i]=Hf[i]/2;
		}
	}

	CHF dlg;
	dlg.DoModal();
}

BOOL CAboutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

HBRUSH CHServDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	//==========================================================
	//++++++++++++++++改变控件的背景，颜色++++++++++++++++++++++
	//===========================================================
	
	pDC->SetBkColor(RGB(0,0,255));
	pDC->SetTextColor(RGB(255,255,0));
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

void CHServDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	static unsigned char flag=0;
	if (flag==0)
	{
		SendMessage(WM_SYSCOMMAND, SC_MAXIMIZE, 0);
	}
	else if(flag==1)
	{
		SendMessage(WM_SYSCOMMAND, SC_RESTORE, 0);
	}
	else
	{
		SendMessage(WM_SYSCOMMAND, SC_MINIMIZE, 0);
		
	}
	flag++;
	flag=flag%3;
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CHServDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	closesocket(m_socket);
	CloseHandle(GHFile);
	KillTimer(1);
	KillTimer(2);
	KillTimer(3);
	KillTimer(4);
	exit(0);
	CDialog::OnClose();
}

void CHServDlg::OnButPause() 
{
	// TODO: Add your control notification handler code here
	flag_stop=!flag_stop;
	if (flag_stop==1)
	{
		ReadFromFileFlag=0;
		ReadFromInternetFlag=0;
	}
	else
	{
		if (users.ClientNum>=1)
		{
			ReadFromInternetFlag=1;
			GHFile=NULL;
		}
		else
		{
			if (GHFile!=NULL)
			{
				ReadFromFileFlag=1;

			}
		}
	}
}

//========改变按钮位图======================
//==========================================
void CHServDlg::BitmapChange()
{
	HBITMAP hBitmap;
	CRect rect;  
	CPoint pt;
	m_inf.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_INF),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_inf.SetBitmap(hBitmap);
	
	//=========================================SAVE按钮=====================
	m_save.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_SAVE),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_save.SetBitmap(hBitmap);
	//===========FFT按钮===================================================
	m_fft.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_FFT),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_fft.SetBitmap(hBitmap);
	//======================OPEN按钮========================================
	m_file.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_OPEN),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_file.SetBitmap(hBitmap);
	
	//==================================暂停按钮===========================
	m_pause.GetWindowRect(&rect);
	if (flag_stop==1)
	{
		hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_START),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	}
	else
	{
		hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_PAUSE),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	}
	m_pause.SetBitmap(hBitmap);
	//=======================================设置按钮=======================
	m_setup.GetWindowRect(&rect);
	hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP_SET),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
	m_setup.SetBitmap(hBitmap);
}


void CHServDlg::SendMessageToSelfphone(SOCKET ClientSock,char *s)
{
	send(ClientSock,s,strlen(s)/sizeof(char),0);
}


void CHServDlg::CheckFocus(CButton* cb,char* flag,WORD ID_BITMAP0,WORD ID_BITMAP1)
{
	CRect rect;  
	CPoint pt;
	HBITMAP hBitmap;
	cb->GetWindowRect(&rect);
	GetCursorPos(&pt);
	if (abs(pt.x-rect.CenterPoint().x)<MIN_DISTANCE&&abs(pt.y-rect.CenterPoint().y)<MIN_DISTANCE)//鼠标在按键上
	{
		if (*flag==-1)//鼠标之前是不在按钮的标志位
		{
			*flag=1;
			cb->GetWindowRect(&rect);
			hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(ID_BITMAP1),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
			cb->SetBitmap(hBitmap);
		}
		if (*cb==m_pause)
		{
			cb->GetWindowRect(&rect);
			hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(ID_BITMAP1),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
			cb->SetBitmap(hBitmap);
		}
	}
	else if(*flag==1)//不在按钮上，但之前是在按钮上
	{
		cb->GetWindowRect(&rect);
		hBitmap=HBITMAP(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(ID_BITMAP0),IMAGE_BITMAP,rect.Width(),rect.Height(),LR_DEFAULTCOLOR));
		cb->SetBitmap(hBitmap);
		*flag=-1;
	}
}


void CHServDlg::freshHeartRate()
{
	Complex CData[1024];
	for (int i=0;i<FFT_NUM;i++)
	{
		if (i>=MAXSIZE)
		{
			CData[i].Re=0;
			CData[i].Im=0;
		}
		else
		{
			CData[i].Re=Data[i];
			CData[i].Im=0;
		}
	}
	fft(&CData[0],FFT_NUM);
	
	float max=0;//获取主要频率
	int index=0;
	
	for (i=0;i<FFT_NUM/2;i++)
	{
		Hf[i]=(float)sqrt((double)CData[i].Re*CData[i].Re+(double)CData[i].Im*CData[i].Im);	
		Hf[i]=Hf[i]/(FFT_NUM/2);
		
		if (i==0)
		{
			Hf[i]=Hf[i]/2;
		}
		
		if (Hf[i]>=max&&i>3)
		{
			max=Hf[i];
			index=i;
		}
	}
	max=(float)(index)*FS/(float)FFT_NUM;	
	m_HeartRate=max*60;
	if (m_HeartRate>7000)
	{
		m_HeartRate=0;
	}
}
