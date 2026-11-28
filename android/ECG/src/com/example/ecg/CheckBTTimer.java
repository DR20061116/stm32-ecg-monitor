package com.example.ecg;

import java.io.IOException;
import java.io.OutputStream;
import java.util.TimerTask;

import android.bluetooth.BluetoothSocket;
import android.content.Context;
import android.content.Intent;

public class CheckBTTimer extends TimerTask{
	BluetoothSocket clienSocket = null;
	Context context;
	
	public CheckBTTimer(BluetoothSocket clienSocket,Context context){
		this.clienSocket=clienSocket;
		this.context=context;
	}

	@Override
	public void run() {
		int flagDuanKai=0;
		OutputStream out=null;
		try {
			out=clienSocket.getOutputStream();
			out.write('1');
		} catch (IOException e1) {
			flagDuanKai=1;
			Intent intent = new Intent();
			intent.setAction(Intent.ACTION_EDIT);
			intent.putExtra("flagDuanKai", flagDuanKai);
			context.sendBroadcast(intent);
		}catch(NullPointerException e){
			System.out.println("CheckBTTimer¥¶ø’÷∏’Î“Ï≥£");
		}			   			
	}


}
