package com.example.ecg;

import java.io.DataOutputStream;
import java.io.IOException;
import java.net.Socket;
import java.net.UnknownHostException;

import android.content.SharedPreferences;

public class SocketSendInfThread extends Thread{
	Socket socket=null;
	String name,age,sex;
	int flagname=0;
	byte[] bname1;



	public SocketSendInfThread(Socket socket,String name,String age,String sex){
		this.socket=socket;
		this.name=name;
		this.age=age;
		this.sex=sex;
	}


	@Override
	public void run() {
		super.run();
		//传送数据
		try {	
			DataOutputStream out = new DataOutputStream(socket.getOutputStream());
			byte[] bage=age.getBytes();
			if(bage.length==2)age=' '+age;
			if(bage.length==1)age=' '+' '+age;
			byte[] bname=name.getBytes();
			if(bname.length==6)name=' '+' '+' '+name;
			if(bname.length==3)name=' '+' '+' '+' '+' '+' '+name;
			String inf='<'+name+age+sex;
			byte[] b1=inf.getBytes();
			out.write(b1);	        
			out.flush();				  

		} catch (UnknownHostException e) {
			System.out.println("发送有异常");
		} catch (IOException e) {
			System.out.println("发送有异常");
		}
	}


}
