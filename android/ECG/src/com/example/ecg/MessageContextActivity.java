package com.example.ecg;

import android.app.Activity;
import android.content.SharedPreferences;
import android.content.SharedPreferences.Editor;
import android.os.Bundle;
import android.view.View;
import android.view.View.OnClickListener;
import android.widget.Button;
import android.widget.EditText;

public class MessageContextActivity extends Activity{
	String messageContext=null;
	private Button savaButton=null;
	private EditText message=null;
	
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_message);
		savaButton=(Button)findViewById(R.id.save);
		message=(EditText)findViewById(R.id.editTextofmessage);
		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
		messageContext=mysp.getString("messageContext","身体发生异常，请各位亲人注意");
		message.setText(messageContext);
		savaButton.setOnClickListener(new savaButtonOnClickeListener());
	}
	
	public class savaButtonOnClickeListener implements OnClickListener{
		public void onClick(View v) {
			String messageCon=message.getText().toString();
			//获取SharedPreferences对象
			SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
			//创建编辑，将数据保存至SharedPreferences:
			Editor editor = mysp.edit();
			editor.putString("messageContext", messageCon);
			//存入数据
			editor.commit();
			finish();
		}
		
	}
	
	
            
}
