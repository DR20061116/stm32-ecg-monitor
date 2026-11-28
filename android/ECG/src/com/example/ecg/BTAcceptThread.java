package com.example.ecg;

import java.io.IOException;
import java.io.InputStream;
import android.bluetooth.BluetoothSocket;
import android.content.Context;
import android.content.Intent;


public class BTAcceptThread extends Thread{
	/*-------------------------变量声明-----------*/
	int count=0;
	int countAll=0;
	int countPre=0;
	byte[] srtbyte;
	int[] dataInt;
	byte[] dataBytes;
	byte[] dataBytesAll;
	byte[] dataBytesAllPre;
	byte[] dataBytesBegin;
	byte[] dataBytesAnother;
	int counter=0;
	int k=0;//三个元素
	int q=0;//String数组
	int[] highflag;
	int lowflag=0;
	int space=0;
	int h=0;
	int flag4=1;
	int flag5=1;
	public int flag=0;
	int j=0;
	float[] pts;
	int flagBeginSend=0;
	//是否开始接受的标志
	int flagBegin=0;
	//是否接受停止的标志
	int flagStop=0;
	//接受到停止位时的那个数组的长度计算
	int countStop=0;
	//是否进行数据操作
	int flagAllOperation=0;
	//输入流
	InputStream inputStream = null;
	//关闭蓝牙的标志
	int  flagCloBT=0;
	//@和$的位置
	int positionOfBegin=0;
	//让flagBegin只进行一次
	int flagBeginOneTime=1;
	//检测@
	int flagCheckBegin=0;
	//开始的时候开另外一个
	int flagBeginAnother=0;
	//另外的长度
	int countAnother=0;
	//标志位，保证只运行一次
	int flagOne=0;
	//用来计算another的操作
	int i1=0;
	//蓝牙设备
	BluetoothSocket clienSocket = null;	
	Context context;

	/*-------------------------成员方法--------------*/
	public BTAcceptThread(BluetoothSocket clienSocket,Context context){
		this.clienSocket=clienSocket;
		this.context=context;
	}

	public void setflagCloBT(int flagCloBT){
		this.flagCloBT=flagCloBT;		
	}


	/*--------------------------------------------*/


	@Override
	public void run() {
		super.run();
		while(!this.isInterrupted()){
			//读取接收到的数据
			readData();

			//首先先判断接受到的数据中是否有@，如果有，则开始,重要问题，接受到的数据可能@不在第一，可能@和$同时出现
			try{
				if(flagBeginOneTime==1){
					for(int i=0;i<dataBytes.length;i++){
						if(dataBytes[i]==64){
							//开始的标志位置1，告诉程序开始接受数据
							flagOne=1;
							//当检测到有@开始符号的时候，就不再检测是否有@，保证这个过程只检测一次
							flagBeginOneTime=0;
							//确定i的位置，方便把后面的数据提取出来
							positionOfBegin=i;

							//并且把@之后的数据放到数组里面
							try
							{
								placeBeginArray();

							}catch(NegativeArraySizeException e){
								System.out.println("dataBytes长度有问题");
							}

						}
					}

				}
			}catch(NullPointerException e){
				System.out.println("空指针异常");
			}catch(ArrayIndexOutOfBoundsException e){
				System.out.println("数组越界");
				return;
			}


			if(flagBegin==1){
				//当开始检测，判断接受到的数据当中是否有$，如果有，则接受停止，把新的总数组进行处理，之后的数据可能也有@(大部分都有)
				for(int i=0;i<dataBytes.length;i++){
					if(dataBytes[i]==36){
						flagStop=1;
						countStop=i+1;
						//检测到停止符号以后，还要检测是否有开始的符号
						flagCheckBegin=1;
						flagBegin=0;
					}
					//检测有没有开始标志位,但为了防止数组越界，要判断是否有
					if(flagCheckBegin==1){
						flagCheckBegin=0;
						if(countStop==dataBytes.length){
							flagBeginOneTime=1;
							flagBeginAnother=0;
						}
						//最多的情况，碰到这种情况时
						if(dataBytes.length>countStop){
							//先把开始的操作关掉
							flagBeginOneTime=0;
							//开始的时候开另外的一个操作
							flagBeginAnother=1;
							//保存之后的数组
							countAnother=dataBytes.length-countStop;
							dataBytesAnother=new byte[countAnother];
							//给之后的数组赋值
							i1=i;
							for(int j=0;j<dataBytesAnother.length;j++){	
								dataBytesAnother[j]=dataBytes[i1+1];
								i1++;
							}

						}
					}
				}

				if(flagStop==0)OperationFlagS0();


				//如果停止符号为1，则执行停止操作
				if(flagStop==1){
					OperationFlagS1();
				}
				//再进行总的操作
				if(flagAllOperation==1){	       					
					if(dataBytesAll[0]==64&&dataBytesAll[countAll-1]==36&&dataBytesAll[countAll-2]==124) 	
						AllOperation();				
				}



			}

			//进行另外的开始操作
			if(flagBeginAnother==1){
				placeBeginAnotehrArray();
				flagBeginAnother=0;
				flagOne=1;
			}
			//使得在开始标志开始之后，不会重复运行
			if(flagOne==1){flagBegin=1;flagOne=0;}


			//把数据清0
			clearOfData();
		}
	}
	/*---------------------------一开始把另外的数组放进去---------------------------------------*/
	void placeBeginAnotehrArray(){
		countAll+=countAnother;
		dataBytesAll=new byte[countAll];	
		try{
			System.arraycopy(dataBytesAnother,0,dataBytesAll,countPre,dataBytesAnother.length);//把开始的数组放到总数组里面
		}catch(ArrayIndexOutOfBoundsException e){
			System.out.println("数组越界1");
		}
		countPre+=countAnother;//计算前一次数组的总长度
		//每执行完一次之后，都要保存先前的总数组
		dataBytesAllPre=new byte[countAll];
		dataBytesAllPre=dataBytesAll;
		countAnother=0;
	}

	/*----------------------------------------------------------------------------------------*/


	/*---------------------------把@之后的数据放进数组里面---------------------------------------*/
	void placeBeginArray(){
		//从@开始把之后的数据放进数组里面
		int BeginNum=count-positionOfBegin;
		//新开一个数组，并把数据存入里面
		dataBytesBegin=new byte[BeginNum];
		for(int i=0;i<BeginNum;i++){
			dataBytesBegin[i]=dataBytes[i+positionOfBegin];
		}

		countAll+=BeginNum;
		dataBytesAll=new byte[countAll];
		try{
			System.arraycopy(dataBytesBegin,0,dataBytesAll,countPre,dataBytesBegin.length);//把开始的数组放到总数组里面
		}catch(ArrayIndexOutOfBoundsException e){
			System.out.println("数组越界2");
		}
		countPre+=BeginNum;//计算前一次数组的总长度
		//每执行完一次之后，都要保存先前的总数组
		dataBytesAllPre=new byte[countAll];
		dataBytesAllPre=dataBytesAll;
	}

	/*----------------------------------------------------------------------------------------*/
	/*-----------------------------------flagstop=1时的操作----------------------------------*/
	void OperationFlagS1(){
		flagBegin=0;//关闭开始标志位
		countAll+=countStop;
		dataBytesAll=new byte[countAll];	
		try{
			System.arraycopy(dataBytesAllPre,0,dataBytesAll,0,dataBytesAllPre.length);
			System.arraycopy(dataBytes,0,dataBytesAll,countPre,countStop);//把新读到的数组再放到总数组里面
		}catch(ArrayIndexOutOfBoundsException e){
			System.out.println("数组越界3");
		}
		flagAllOperation=1;
		countStop=0;
	}

	/*--------------------------------------------------------------------------------------*/

	/*-----------------------------------flagstop=0时的操作----------------------------------*/
	void OperationFlagS0(){
		countAll+=count;  //计算最终数组的个数			
		dataBytesAll=new byte[countAll];
		//每次放进新的数据之前要把前面的数据也放进去,再把新的数据放进去，注意System.arraycopy这个函数当src或者dest为null时的异常
		try{
			System.arraycopy(dataBytesAllPre,0,dataBytesAll,0,dataBytesAllPre.length);
			System.arraycopy(dataBytes,0,dataBytesAll,countPre,dataBytes.length);//把新读到的数组再放到总数组里面
		}catch(ArrayIndexOutOfBoundsException e){
			System.out.println("数组越界4");
		}

		countPre+=count;//计算前一次数组的总长度

		//每执行完一次之后，都要保存先前的总数组
		dataBytesAllPre=new byte[countAll];
		dataBytesAllPre=dataBytesAll;
	}

	/*--------------------------------------------------------------------------------------*/

	/*------------------------------------------------总操作(AllOperation)------------------*/
	void AllOperation(){
		SendDataOfSENDBEGIN();//转发给江丰
		calculateCounter();	
		//找到对应的|的位置
		findHighFlagLocation();
		//数据转换
		ByteToInt();//得到新进来的数组


		//发送广播,送出监听的数据
		SendBroadCastOfData();

		//标志位清0
		flagAllOperation=0;
		flagBegin=0;
		flagStop=0;
		countAll=0;
		count=0;
		countPre=0;
		counter=0;
	}

	/*--------------------------------------------------------------------------------------*/

	/*---------------------------------------阻塞和读取数据-----------------------------------*/
	void readData(){
		try {
			if(flagCloBT==1)return;
			inputStream = clienSocket.getInputStream();
		} catch (IOException e) {
			System.out.println("IO流异常");
		}
		try {
			if( flagCloBT==1)return;
			else
				count=inputStream.available();
		} catch (IOException e) {
			System.out.println("IO流异常");
		}		

		while(count==0){try {
			if( flagCloBT==1)return;
			else
				count=inputStream.available();
		} catch (IOException e) {
			System.out.println("IO流异常");
		}}
		dataBytes=new byte[count];  //将新进的数据组合成一个数组(美元符的ASCILL码为36,@为64)

		try {
			inputStream.read(dataBytes);
		} catch (IOException e) {
			System.out.println("IO流异常");
		} 

	}

	/*---------------------------------------------------------------------------*/
	/*-----------------------------数据清零---------------------------------------*/
	void clearOfData(){
		counter=0;//停止位清0
		k=0;
		q=0;
		lowflag=0;
		space=0;
		h=0;
		flag=0;
		flag4=1;
		flag5=1;
		count=0; 
	}
	/*---------------------------------------------------------------------------*/


	/*-----------------------------发送接受到的数据---------------------------------------*/

	void SendBroadCastOfData(){
		int flagDataInt=1;
		int flagBeginToPaint=1;
		Intent intent = new Intent();
		intent.setAction(Intent.ACTION_EDIT);
		intent.putExtra("flagDataInt",flagDataInt);
		intent.putExtra("dataInt",dataInt);//每次取到的新数据
		intent.putExtra("flagBeginToPaint",flagBeginToPaint);
		context.sendBroadcast(intent);
		flagDataInt=0;
	}


	/*---------------------------------------------------------------------------*/

	/*-------------------------一有数据进来就启动发送线程的广播-------------------------*/

	void SendDataOfSENDBEGIN(){
		flagBeginSend=1;
		Intent intent = new Intent();
		intent.setAction(Intent.ACTION_PICK);
		intent.putExtra("countAll", countAll);
		intent.putExtra("flagBeginSend",flagBeginSend);
		intent.putExtra("dataBytesAll", dataBytesAll);
		context.sendBroadcast(intent);
		flagBeginSend=0;
	}

	/*---------------------------------------------------------------------------*/

	/*-------------------计算一共有多少个数据----------------------------------------*/
	void calculateCounter(){
		for(int i=0;i<dataBytesAll.length;i++){ 
			if(dataBytesAll[i]==124){
				counter++;
			}
		}
	}   
	/*---------------------------------------------------------------------------*/	

	/*-----------------找到对应的|的位置，将其放在一个数组中--------------------------*/
	void findHighFlagLocation(){
		highflag=new int[counter];
		for(int i=1;i<dataBytesAll.length;i++){
			if(dataBytesAll[i]==124){
				highflag[h]=i;
				h++;
			}
		}
	}

	/*---------------------------------------------------------------------------*/	

	/*------将几个Byte类型的数据合成一个int类型的数据，组成一个Int数组------------------*/	

	//最后得到的新进的数据保存在dataInt中，即提取到的数据保存在dataInt数组中

	void ByteToInt(){
		String[] res=new String[counter];//字符串数组，存放Int数据
		dataInt=new int[counter];
		h=0; 
		//将byte数组中的元素提取出来组成整型数组(@的大小为64),从第二个元素开始,记得最后一个元素的处理
		for(int i=1;i<dataBytesAll.length-1;i++){ 	 
			if(dataBytesAll[i]!=124){              		 	
				if(flag4==1){lowflag=i;flag4=0;}
				space=highflag[h]-lowflag;
				if(flag5==1){srtbyte=new byte[space];flag5=0;}
				srtbyte[k]=dataBytesAll[i];
				k++;
				if(k==space)k=0;
			}

			if(dataBytesAll[i]==124){
				res[q]=new String(srtbyte);

				try{
					dataInt[q]=Integer.parseInt(res[q],10);//转化
				}catch(NumberFormatException e){
					if(q==0)dataInt[q]=0;
					else
						dataInt[q]=dataInt[q-1];
					System.out.println("发送的数据有错误，请重发"+res[q]);
				}
				q++;
				flag4=1;
				h++;
				flag5=1;
			}


		}
	}


	/*---------------------------------------------------------------------------*/	


}



