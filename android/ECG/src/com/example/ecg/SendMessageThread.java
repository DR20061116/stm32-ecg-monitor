package com.example.ecg;

import android.app.PendingIntent;
import android.telephony.PhoneNumberUtils;
import android.telephony.SmsManager;

public class SendMessageThread extends Thread{
	String phone1,phone2;
	PendingIntent pi;
	String smsStr,messageContext;
	
	public SendMessageThread(String phone1,String phone2,PendingIntent pi,String messageContext){
		this.phone1=phone1;
		this.phone2=phone2;
		this.pi=pi;
		this.messageContext=messageContext;
		
	}
	
	@Override
	public void run() {
		super.run();
		//判断号码字符串是否合法
		if(PhoneNumberUtils.isGlobalPhoneNumber(phone1)){
			//合法则发送数据
			sendSMS(phone1,messageContext);
		}
		
		if(PhoneNumberUtils.isGlobalPhoneNumber(phone2)){
			//合法则发送数据
			sendSMS(phone2,messageContext);
		}
       
	}
	
	//自己开发的直接发送短信的方法
		private void sendSMS(String telNo,String smsStr){
			SmsManager sms=SmsManager.getDefault();
			sms.sendTextMessage(telNo, null,smsStr,pi,null);	
		}

}
