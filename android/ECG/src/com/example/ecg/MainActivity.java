/**
 * 总功能：心电图信息发送、接受和显示，提醒信息和位置信息的自动发送
 * 姓名：卢杰威
 * 日期：2014.7.25
 */

/*
 * 功能：主页面
 * */

package com.example.ecg;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.net.Socket;
import java.net.UnknownHostException;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.Set;
import java.util.Timer;
import java.util.TimerTask;

import android.os.Bundle;
import android.os.Handler;
import android.os.Message;
import android.app.Activity;
import android.app.PendingIntent;
import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothSocket;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.SharedPreferences;
import android.content.SharedPreferences.Editor;
import android.graphics.Rect;
import android.view.Menu;
import android.view.MenuItem;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.Window;
import android.view.WindowManager;
import android.widget.AdapterView;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;
import android.widget.AdapterView.OnItemClickListener;

public class MainActivity extends Activity {

	/*----------------------变量的声明----------------------------*/
	private SurfaceView surfaceView=null;
	private TextView HeartRate=null;
	private PaintThread paintThread;
	private BTAcceptThread btAcceptThread;
	private SendThread sendThread;
	public SurfaceHolder holder;
	private BluetoothAdapter bluetoothAdapter = null;
	private TextView connectBTname,connectIP1; 	
	DataReceiver dataReceiver;
	DataReceiver1 dataReceiver1;
	private  CheckBTTimer taskOfCheckBTTimer = null;
	Socket socket = null;
	String IPStr=null;
	int PortInt;
	int[] dataInt;//新进来数据的数组
	int[] dataCount;//存储要推的数据 
	int[] dataCount1;
	int x_width=0;
	int y_height=0;
	byte[] dataBytesAll;
	int flagBeginSend=0;//开始发送的标志
	int flagLinkSocket=0;
	int flagDrawB1=1;
	int flagOne=1;
	int flagDuanKai=0;//蓝牙设否断开的标志位
	int flagConBT=0;//蓝牙是否已经连接的标志位
	int flag12=0;
	PendingIntent pi;
	int flagmessage=1;
	int flagDataInt=0;//传送一次数据的标志
	//屏幕参数
	int Viewheight=0;
	int Viewwidth=0;
	LinearLayout LinearLayoutMain;
	//创建定时器
	Timer timer = new Timer();  
	private  MyTimerTask task = null; 
	//创建定时器
	Timer timerOfCheckBT = new Timer();  
	//把要画的数组定义成一个ArrayList
	ArrayList list;
	final int count=10;//每次画图推的数目
	final int time=50;//time随着时间增大而增大则比较好
	int flagBeginToPaint=0;
	//SurfaceView的高度和宽度
	int SurfaceViewwidth=0;
	int SurfaceViewheight=0;
	//得到转发给江丰数组的数目
	int countAll=0;
	//蓝牙部分的定义
	private PopMenu popMenu;
	private Context context;
	private PopMenuExtra popMenuExtra;
	//创建一个BluetoothSocket
	BluetoothSocket clienSocket = null;	
	//得到BluetoothAdapter对象(本地蓝牙设备)
	BluetoothAdapter adapter;
	//得到所有已经配对的蓝牙适配器对象（远程蓝牙设备）
	Set<BluetoothDevice> devices;
	//蓝牙的名字
	String BTname=null;
	BufferedReader in = null;
	int flagPopOneTime=1;
	View v;
	//重要变量
	int counterAllPre=0;
	int counterAll=0;
	int indexTemp=0;
	/*------------------------------onCreate---------------------------------------*/ 

	public void toast(String content){
		Toast.makeText(this, content, Toast.LENGTH_SHORT).show();
	}
	public void System(String content){
		System.out.println(content);
	}
	public void myspSave(String name,int flag){
		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
		Editor editor = mysp.edit();
		editor.putInt(name,flag);
		editor.commit();
	}
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON); //设置成常亮      
		setContentView(R.layout.activity_main);
		//找到各个控件的id
		surfaceView= (SurfaceView)findViewById(R.id.SurfaceViewId);
		LinearLayoutMain=(LinearLayout)findViewById(R.id.LinearLayoutMain);
		//得到holder，为holder添加回调结构SurfaceHolder.Callback
		holder=surfaceView.getHolder();
		holder.addCallback(new MyCallBack());
		//初始化		
		surfaceView=new SurfaceView(MainActivity.this);
		bluetoothAdapter = BluetoothAdapter.getDefaultAdapter();
		connectBTname = (TextView)findViewById(R.id.connectSitId);
		connectIP1=(TextView)findViewById(R.id.connectIP1Id);
		HeartRate=(TextView)findViewById(R.id.HeartRate);
		context = MainActivity.this;
		popMenu = new PopMenu(context);
		popMenuExtra = new PopMenuExtra(context);
		v=(View)findViewById(R.id.menu_connectBT);

		dataCount=new int[count];
		list = new ArrayList();//初始化ArrayList
		//发送短信的参数
		pi=PendingIntent.getActivity(this,0,new Intent(this,MainActivity.class),0);

		//一开始就打开蓝牙
		if(openBluetooth()==0)finish();
		adapter = BluetoothAdapter.getDefaultAdapter();
		devices = adapter.getBondedDevices();
		// 菜单项点击监听器
		popMenu.setOnItemClickListener(popmenuItemClickListener);
		popMenuExtra.setOnItemClickListener(popmenuExreaItemClickListener);

	}
	/*------------------------------------------------------------------------------*/	

	protected void onResume(){
		super.onResume();

		if(flagPopOneTime==1){
			popMenuExtra.addItems(new String[] { "关闭蓝牙", "关闭IP","设置", "退出"});	
			popwindowadd();
			flagPopOneTime=0;

		}
		OpenBroadcastReceiver();
		OpenBroadcastReceiver1();
	}

	void popwindowadd(){
		if(devices.size()>0)
		{
			for(Iterator iterator = devices.iterator(); iterator.hasNext();)
			{
				BluetoothDevice bluetoothDevice = (BluetoothDevice)iterator.next();
				//得到远程蓝牙设备的地址
				String btname=bluetoothDevice.getName();
				popMenu.addItem(btname);
			}
		}
	}

	// 弹出菜单监听器
	OnItemClickListener popmenuItemClickListener = new OnItemClickListener() {
		@Override
		public void onItemClick(AdapterView<?> parent, View view, int position,
				long id) {
			if(flagConBT==0){
				new Thread(new connectBTThread(position)).start();
				startPaintTimer();
				popMenu.dismiss();
				flagConBT=1;
			}
		}
	};



	@Override
	public void onWindowFocusChanged(boolean hasFocus) {
		super.onWindowFocusChanged(hasFocus);
		if(hasFocus){ 
			Dimension dimen3 = getAreaThree(this);//区域
			Viewheight=dimen3.mHeight;//View区域的高度
			Viewwidth=dimen3.mWidth;//View区域的宽度
			int Lwidth=LinearLayoutMain.getWidth();//图层宽
			SurfaceViewwidth=Viewwidth-Lwidth;
			SurfaceViewheight=Viewheight;
			if(flagDrawB1==1){
				new PaintThread(indexTemp,holder,dataCount,counterAll,counterAllPre,SurfaceViewwidth,SurfaceViewheight).drawBack1(holder);flagDrawB1=0;
			}
		}
	}

	@Override
	protected void onDestroy() {
		exitOperation();
		super.onDestroy();
	}

	@Override
	protected void onPause() {
		super.onPause();
	}



	/*-------------------------------------菜单列表-----------------------------*/       
	//添加菜单按钮（退出和关于）
	@Override
	public boolean onCreateOptionsMenu(Menu menu) {
		getMenuInflater().inflate(R.menu.main, menu);
		return true;
	}

	@Override
	public boolean onOptionsItemSelected(MenuItem item) {
		switch (item.getItemId()) {
		case R.id.menu_help:
			jmupToAboutActivity();
			break;

		case R.id.menu_connectBT:	
			View v=(View)findViewById(R.id.menu_connectBT);
			popMenu.showAsDropDown(v);
			break;

		case R.id.menu_connectIP:
			new Thread(new sendSocketThread()).start();
			break;

		case R.id.menu_clientInf:
			jumpToClientInfActivity();
			break;

		case R.id.menu_extra:
			View v1=(View)findViewById(R.id.menu_extra);
			popMenuExtra.showAsDropDown(v1);
			break;
		}

		return super.onOptionsItemSelected(item);
	}

	public void closeSocket(){
		try {
			socket.close();
			flagLinkSocket=0;
			connectIP1.setText("未连接PC");
			HeartRate.setText("心率为：？");
			Toast.makeText(MainActivity.this, "网络已断开连接", Toast.LENGTH_SHORT).show(); 
		} catch (IOException e) {
			System("IO流异常313");
		}catch(NullPointerException e){
			System("空指针异常");
		}
	}

	void OperationAfCloBT(){
		try{
			stopCheckBTTimer();
		}catch(NullPointerException e){
			System("stopCheckBTTimer空指针异常");
		}
		try {
			Thread.sleep(100);
		} catch (InterruptedException e) {
			e.printStackTrace();
		}
		try{
			btAcceptThread.setflagCloBT(1);
			btAcceptThread.interrupt();
		}catch(NullPointerException e){
			System("btAcceptThread处空指针异常");
		}
		try {			
			clienSocket.close();
			flagConBT=0;
			stopPaintTimer();
			flagDuanKai=1;
			toast("蓝牙已经关闭");
			connectBTname.setText("未连接蓝牙");
			HeartRate.setText("心率为：？");
			list.clear();
			new PaintThread(indexTemp,holder,dataCount,counterAll,counterAllPre,SurfaceViewwidth,SurfaceViewheight).drawCBack(holder);
		} catch (IOException e) {
			System("蓝牙IO异常");
		}catch(NullPointerException e){
			System("蓝牙空指针异常");
		}
	}

	void exitOperation(){
		OperationAfCloBT();
		unregisterReceiver(dataReceiver1);
		unregisterReceiver(dataReceiver);
		//停止画画的操作
		stopPaintTimer();
		//关掉socket
		try {
			socket.close();
		} catch (IOException e) {
			System.out.println("socket异常");
		}catch (NullPointerException e) {
			System.out.println("socket没开");
		}
		try{
			btAcceptThread.setflagCloBT(1);
			btAcceptThread.interrupt();
		}catch(NullPointerException e){
			System.out.println("关闭时空指针异常");
		}
		finish();
		System.exit(0);
	}


	void jmupToAboutActivity(){
		Intent intent=new Intent();
		intent.setClass(MainActivity.this,AboutActivity.class);
		MainActivity.this.startActivity(intent);
	}

	void jumpToSetActivity(){
		Intent intent=new Intent();
		intent.setClass(MainActivity.this,setlist.class);
		startActivity(intent);
	}

	void jumpToClientInfActivity(){
		Intent intent=new Intent();
		intent.setClass(MainActivity.this,ClientInfActivity.class);
		startActivity(intent);
	}

	// 弹出菜单监听器
	OnItemClickListener popmenuExreaItemClickListener = new OnItemClickListener() {
		@Override
		public void onItemClick(AdapterView<?> parent, View view, int position,
				long id) {
			if(position==0){OperationAfCloBT();popMenuExtra.dismiss();}
			if(position==1){closeSocket();popMenuExtra.dismiss();}
			if(position==2){jumpToSetActivity();popMenuExtra.dismiss();}
			if(position==3){exitOperation();popMenuExtra.dismiss();}

		}

	};



	/*------------------------------------------------------------------------------*/	

	/*------------------------定义MyCallBack函数--------------------------------------*/
	class MyCallBack implements SurfaceHolder.Callback{

		@Override
		public void surfaceChanged(SurfaceHolder holder, int format, int width,
				int height) {
		}

		@Override
		public void surfaceCreated(SurfaceHolder holder) {
		}

		@Override
		public void surfaceDestroyed(SurfaceHolder holder) {

		}

	}
	/*------------------------------------------------------------------------------*/



	/*-------------------------------------判断有没有打开蓝牙--------------------------*/	
	private char openBluetooth()
	{

		//判断BluetoothAdapter对象是否为空，为空则表明本机没有蓝牙设备
		if(bluetoothAdapter != null)
		{
			//调用isEnabled()方法，判断当前蓝牙设备是否可用
			if(!bluetoothAdapter.isEnabled())
			{
				//创建一个Intent对象，对象用于启动一个Activity，提示用户开启蓝牙设备
				Intent intent = new Intent(BluetoothAdapter.ACTION_REQUEST_ENABLE);
				startActivityForResult(intent,1);//1为请求码
			}
			return 1;
		}
		else
		{
			Toast.makeText(MainActivity.this, "蓝牙不可用", Toast.LENGTH_SHORT).show();
			return 0;
		}
	}
	/*---------------------------------------------------------------------------------*/

	/*-----------------------------------广播接受监听线程的信息----------------------------*/

	public class DataReceiver extends BroadcastReceiver{

		@Override
		public void onReceive(Context context, Intent intent) {
			//接受来自RecptionThread的数据pts，pts即为要画的数据
			flagDataInt=0;
			flagDataInt=intent.getIntExtra("flagDataInt",0);//新进来的数组
			flagBeginToPaint=intent.getIntExtra("flagBeginToPaint",0);//用来控制是否开始画
			if(flagDataInt==1){
				//当一有数据进来的时候,就把新进来的数据保存到List里面
				dataInt=intent.getIntArrayExtra("dataInt");//得到新进来的数组
				for(int i=0;i<dataInt.length;i++){
					list.add(dataInt[i]);
				}
				
			}
			flagDuanKai=intent.getIntExtra("flagDuanKai",0);//判断蓝牙是否断开的标志位
			if(flagDuanKai==1){
				System("断开");
				OperationAfCloBT();
			}

		}

	}

	//广播注册

	public void OpenBroadcastReceiver(){

		//生成BroadcastReceiver对象
		dataReceiver = new DataReceiver();
		//生成过滤器IntentFilter对象
		IntentFilter filter = new IntentFilter();
		//为过滤器添加识别标签
		filter.addAction("android.intent.action.EDIT");  
		//接收广播状态
		MainActivity.this.registerReceiver(dataReceiver, filter);

	}

	/*-------------------------------------------------------------------------------------*/	



	/*------------------------------------------------------定时器操作---------------------------------------------------*/
	class MyTimerTask extends TimerTask{
		@Override
		public void run() {
			if(!list.isEmpty()){
				if(flagDuanKai==1){
					if(list.size()>=count)OperationMoreTcount();
					else
					{
					  stopPaintTimer();
					  list.clear();
					  flagDuanKai=0;
					}
						
				}
				
				if(flagBeginToPaint==1&&flagDuanKai==0){
					if(list.size()>=count)OperationMoreTcount();
				}
				
			}

		}
	}


	/**
	 * 注意事项：每次放定时任务前，确保之前任务已从定时器队列中移除
	 * 每次放任务都要新建一个对象，否则出现一下错误：
   ERROR/AndroidRuntime(11761): java.lang.IllegalStateException: TimerTask is scheduled already
      所以同一个定时器任务只能被放置一次
	 */
	//如果list的长度大于count则执行的操作
	void OperationMoreTcount(){

		if(flag12==1)
		{
			dataCount1=new int[512-counterAllPre];
			//取出512个中剩下的
			for(int i=0;i<(512-counterAllPre);i++){
				try{				
					dataCount1[i]=((Integer)list.get(i)).intValue();
				}catch(RuntimeException e){
					System.out.println("运行异常");
					return;
				}
			}
			counterAll+=(512-counterAllPre);
			//画图
			paintThread =new PaintThread(indexTemp,holder,dataCount1,counterAll,counterAllPre,Viewwidth,Viewheight);
			paintThread.start();
			for(int i=0;i<(512-counterAllPre);i++){
				try{
					if(!list.isEmpty())list.remove(0);
				}catch(RuntimeException e){
					System("运行异常");
				}
			}
			indexTemp=0;
			counterAll=0;
			counterAllPre=0;
			flag12=0;
		}
		else{
			//把list的count个数据取出来,dataCount为一个大小为20的数组
			for(int i=0;i<count;i++){
				try{
					dataCount[i]=((Integer)list.get(i)).intValue();
				}catch(RuntimeException e){
					return;
				}
			}
			//统计总数
			counterAll+=dataCount.length;
			paintThread =new PaintThread(indexTemp,holder,dataCount,counterAll,counterAllPre,Viewwidth,Viewheight);
			paintThread.start();
			//取得最后一个元素
			indexTemp=dataCount[(dataCount.length-1)];
			//删除list中的元素
			for(int i=0;i<count;i++){
				try{
					if(!list.isEmpty())list.remove(0);
				}catch(RuntimeException e){
					System("list运行异常");
				}
			}

			if(counterAll==512){
				counterAll=0;
				counterAllPre=0;
				flag12=0;
			}
			else{
				counterAllPre+=dataCount.length;
				if(counterAllPre==512){
					flag12=0;
				}
				else if((counterAllPre+count>512)&&(counterAllPre<512)){
					flag12=1;
				}
			}
		}



	}
	
    

	//开启定时器
	public void startPaintTimer(){
		if (task != null){
			task.cancel();  //将原任务从队列中移除
		}
		task=new MyTimerTask();
		timer = new Timer();
		//周期执行task,从0时开始，每隔100ms进行一次
		try{
			timer.schedule(task, 0,time);
		}catch(NullPointerException e){
			System("startPaintTimer处空指针异常");
		}
	}

	//停止定时器
	private void stopPaintTimer(){  

		if (timer != null) {  
			timer.cancel();  
			timer = null;  
		}  

		if (task != null) {  
			task.cancel();  
			task = null;  
		}      

	}

	/*------------------------------------------------------------------------------------------------------------------*/
	/*------------------新开一个线程用来连接socket------------------------------------------------------------------------------------------*/
	//使用匿名内部类来复写Handler当中的handleMessage方法
	Handler socketHandler = new Handler(){

		@Override
		public void handleMessage(Message msg) {
			if(msg.arg1==1){
				Toast.makeText(MainActivity.this, "网络连接不成功", Toast.LENGTH_SHORT).show();
			}
			if(msg.arg2==1){
				connectIP1.setText("已连接PC");
				Toast.makeText(MainActivity.this, "网络已连接成功", Toast.LENGTH_SHORT).show(); 
				SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
				String name=mysp.getString("name", "陈小明");
				String age=mysp.getString("age","19");
				String sex=mysp.getString("sex","男");
				//一连接成功就把个人信息发送出去
				SocketSendInfThread socketSendInfThread=new SocketSendInfThread(socket,name,age,sex);
				socketSendInfThread.start();
				new Thread(new acceptSocketThread()).start();
			}
		}

	};

	//线程类，该类使用匿名内部类的方式进行声明
	class sendSocketThread implements Runnable{
		@Override
		public void run() {

			//得到一个消息对象，Message类是有Android操作系统提供
			Message msg = socketHandler.obtainMessage();
			SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
			IPStr=mysp.getString("ipaddress","172.18.43.1");
			String PortStr=mysp.getString("port","2014");
			PortInt=Integer.parseInt(PortStr);
			msg.arg1=0;
			msg.arg2=0;
			try {
				socket = new Socket(IPStr,PortInt);
				flagLinkSocket=1;
				msg.arg2=1;
			}catch (NullPointerException e) {
				System.out.println("没有连接网络");
			} 
			catch (UnknownHostException e) {
				System.out.println("socket连接有异常1");

			} catch (IOException e) {
				System.out.println("socket连接有异常2");
				//将msg对象的arg1参数的值设置为i,用arg1和arg2这两个成员变量传递消息，优点是系统性能消耗较少
				msg.arg1=1;

			} 
			//将msg对象加入到消息队列当中
			socketHandler.sendMessage(msg);
		}
	};
	/*------------------------------------------------------------------------------------------------------------------*/








	/*------------------接受线程------------------------------------------------------------------------------------------*/
	//使用匿名内部类来复写Handler当中的handleMessage方法
	Handler updateBarHandler = new Handler(){

		@Override
		public void handleMessage(Message msg) {
			if(msg.arg1==0){
				String heartRate=(String) msg.obj;
				HeartRate.setText("心率为："+heartRate);
			}
			else{
				closeSocket();
			}
			//			//读取电话号码
			//			SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
			//			String phone1Str=mysp.getString("phone1","");
			//			String phone2Str=mysp.getString("phone2","");
			//			String messageContext=mysp.getString("messageContext","身体发生异常，请各位亲人注意");
			//			//启动发送短信的线程(暂时把它关了)
			//			if(flagmessage==2){
			//				System.out.println("发送成功");
			//				SendMessageThread sendMessageThread =new SendMessageThread(phone1Str,phone2Str,pi,messageContext);
			//				sendMessageThread.start();
			//				Toast.makeText(MainActivity.this,"短信发送成功", Toast.LENGTH_SHORT).show();
			//				flagmessage=0;
			//			}

		}

	};

	//线程类，该类使用匿名内部类的方式进行声明
	class acceptSocketThread implements Runnable{
		private boolean run=true;
		@Override
		public void run() {
			try {
				//接收数据使用的是ReadLine，实际测试中直接发送无法接收到数据，后来发现必须在发送数据的末尾加入'\n'换行符才能识别到，目前ReadLine是行读取没有了行标志无法读取到数据
				in = new BufferedReader(new InputStreamReader(socket.getInputStream()));
			} catch (IOException e1) {
				System.out.println("IO流异常");
				run=false;
				return;
			}catch(NullPointerException e){
				System("in空指针异常");
			}
			while(true){		

				String allMessage = null;
				try {

					allMessage= in.readLine();
					System(allMessage);
					byte[] b=allMessage.getBytes();
					if(b[0]==42){
						//截取
						byte[] b1=new byte[b.length-1];
						for(int i=0;i<b1.length;i++){
							b1[i]=b[i+1];
						}
						//转换成String
						String heartRate=new String(b1);
						Message msg = updateBarHandler.obtainMessage();
						msg.arg1=0;
						msg.obj=heartRate;
						updateBarHandler.sendMessage(msg);

					}

				} catch (IOException e) {
					System.out.println("acceptThread有异常");
				}catch(NullPointerException e){
					Message msg = updateBarHandler.obtainMessage();
					msg.arg1=1;
					updateBarHandler.sendMessage(msg);				
					System("acceptThread空指针异常");
					run=false;
				}

			}

		}
	};
	/*------------------------------------------------------------------------------------------------------------------*/

	/*------------------------------------广播传送数据-----------------------------*/
	public class DataReceiver1 extends  BroadcastReceiver{

		@Override
		public void onReceive(Context context, Intent intent){
			flagBeginSend=intent.getIntExtra("flagBeginSend", 0);
			countAll=intent.getIntExtra("countAll", 0);
			if(flagBeginSend==1&&flagLinkSocket==1){
				//秋云发过来的原始数据(即要保存的数据)
				dataBytesAll=new byte[countAll];
				dataBytesAll=intent.getByteArrayExtra("dataBytesAll");
				sendThread=new SendThread(dataBytesAll,socket);
				sendThread.start();
				flagBeginSend=0;//当有新数据进来时才执行，执行一次后马上关闭
			}
		}

	}

	//注册广播

	public void OpenBroadcastReceiver1(){

		//生成BroadcastReceiver对象
		dataReceiver1 = new DataReceiver1();
		//生成过滤器IntentFilter对象
		IntentFilter filter = new IntentFilter();
		//为过滤器添加识别标签
		filter.addAction("android.intent.action.PICK");  
		//接收广播状态
		this.registerReceiver(dataReceiver1, filter);

	}
	/*---------------------------------------------------------------------------*/

	/*----------------------------------------------计算各个参数--------------------*/
	private class Dimension {  
		public int mWidth ;  
		public int mHeight ;  
		public Dimension(){}  
	}  


	private Dimension getAreaThree(Activity activity){  
		Dimension dimen = new Dimension();  
		// 用户绘制区域   
		Rect outRect = new Rect();  
		activity.getWindow().findViewById(Window.ID_ANDROID_CONTENT).getDrawingRect(outRect);  
		dimen.mWidth = outRect.width() ;  
		dimen.mHeight = outRect.height();  
		// end  
		return dimen;  
	}  
	/*---------------------------------------------------------------------------*/

	/*---------------------------------判断蓝牙是否连接的线程------------------------*/
	Handler connectBTHandler = new Handler(){
		@Override
		public void handleMessage(Message msg) {
			if(msg.arg1==1){
				//开启检查蓝牙是否自动断开的定时器
				startCheckBTimer();
				toast("蓝牙已经连接");
				connectBTname.setText("已连接蓝牙:"+BTname);
				btAcceptThread=new BTAcceptThread(clienSocket,context);
				btAcceptThread.start();
			}
		}
	};

	class connectBTThread implements Runnable{
		private int position;

		public connectBTThread(int position){
			this.position=position;
		}

		@Override
		public void run() {
			BluetoothDevice device = null;
			Iterator iterator = devices.iterator();
			//取出选定的蓝牙设备
			for(int i = 0;i <position; i++)
			{
				iterator.next();
			}
			device = (BluetoothDevice)iterator.next();
			BTname=device.getName();
			//得到一个消息对象，Message类是有Android操作系统提供
			Message msg =connectBTHandler.obtainMessage();	
			msg.arg1=0;
			msg.arg2=0;
			Method m;
			try {
				m = device.getClass().getMethod("createRfcommSocket", new Class[] {int.class});
				clienSocket = (BluetoothSocket) m.invoke(device, Integer.valueOf(1));
			} catch (SecurityException e1) {
				System("有异常");
			} catch (NoSuchMethodException e1) {
				System("有异常");
			} catch (IllegalArgumentException e) {
				System("有异常");
			} catch (IllegalAccessException e) {
				System("有异常");
			} catch (InvocationTargetException e) {
				System("有异常");
			} 

			try {
				clienSocket.connect();
				msg.arg1=1;
				//已经连接蓝牙的标志
				flagConBT=1;
				connectBTHandler.sendMessage(msg);
			} catch (IOException e) {
				System("1蓝牙IO连接异常");
				connectBTHandler.sendMessage(msg);
			}catch(NullPointerException e){
				System("1蓝牙空连接有异常");
			}

		}

	}

	/*---------------------------------------------------------------------------*/

	/*-------------------定时器检查蓝牙有没有自动断开--------------------------------*/
	//开启定时器
	public void startCheckBTimer(){
		if (taskOfCheckBTTimer != null){
			taskOfCheckBTTimer.cancel();  //将原任务从队列中移除
		}
		taskOfCheckBTTimer=new CheckBTTimer(clienSocket,context);
		timerOfCheckBT=new Timer();
		try{
			timerOfCheckBT.schedule(taskOfCheckBTTimer, 0,6000); //周期执行task,从0时开始，每隔6000ms进行一次
		}catch(NullPointerException e){
			System("startCheckBTimer处空指针异常");
		}
	}

	//停止定时器
	private void stopCheckBTTimer(){  

		if (timerOfCheckBT != null) {  
			timerOfCheckBT.cancel();  
			timerOfCheckBT = null;  
		}  

		if (taskOfCheckBTTimer != null) {  
			taskOfCheckBTTimer.cancel();  
			taskOfCheckBTTimer = null;  
		}      

	}
	/*---------------------------------------------------------------------------*/
}