package com.example.ecg;

import java.io.DataOutputStream;
import java.io.IOException;
import java.net.Socket;
import java.net.UnknownHostException;

public class SendThread extends Thread{
	byte b[];
	Socket socket=null;
	public  SendThread(byte b[],Socket socket){
		this.b=b;
		this.socket=socket;
	}

	@Override
	public void run() {

		//传送数据
		try {		   
			DataOutputStream out = new DataOutputStream(socket.getOutputStream());
			out.write(b);			
			out.flush();				  
		} catch (UnknownHostException e) {
			System.out.println("发送有异常");
		} catch (IOException e) {
			System.out.println("发送有异常");
		}


	}


}
