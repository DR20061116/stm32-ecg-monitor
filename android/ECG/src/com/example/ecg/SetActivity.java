package com.example.ecg;

import android.app.Activity;
import android.content.SharedPreferences;
import android.content.SharedPreferences.Editor;
import android.os.Bundle;
import android.widget.EditText;

public class SetActivity extends Activity {
	String IPStr;
	int PORTInt;
	public  EditText IP=null;
	public  EditText PORT=null;
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_set);
		IP=(EditText)findViewById(R.id.IPtext);
		PORT=(EditText)findViewById(R.id.Porttext);
		IPStr=IP.getText().toString();
		String PORTStr=PORT.getText().toString();
		PORTInt=Integer.parseInt(PORTStr);
		
		//存入数据
		//获取SharedPreferences对象
		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
		//创建编辑，将数据保存至SharedPreferences:
		Editor editor = mysp.edit();
		editor.putString("IP",IPStr);
		editor.putInt("PORT",PORTInt);
		//存入数据
		editor.commit();
	}	
  		
	
       
}
