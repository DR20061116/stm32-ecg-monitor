package com.example.ecg;

import android.app.Activity;
import android.content.SharedPreferences;
import android.content.SharedPreferences.Editor;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.widget.EditText;
import android.widget.ImageView;

public class IPActivity extends Activity{
	private ImageView ipimageView=null;
	private ImageView portimageView=null;
	private EditText ipEditView=null;
	private EditText portEditView=null;
	String ip=null;
	String port=null;
	
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.setip);
		//获取id
		ipimageView=(ImageView)findViewById(R.id.setimg);
		portimageView=(ImageView)findViewById(R.id.setimg1);
		ipEditView=(EditText)findViewById(R.id.editText1);
		portEditView=(EditText)findViewById(R.id.editText2);
		//设置imageView
		ipimageView.setImageResource(R.drawable.ip);
		portimageView.setImageResource(R.drawable.port);
		//获取SharedPreferences对象
		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
		ip=mysp.getString("ipaddress","172.18.30.10");
		port=mysp.getString("port","2014");
		//设置EditText的内容
		ipEditView.setText(ip);
		portEditView.setText(port);
		//绑定监听器
		ipEditView.addTextChangedListener(new TextWatcher() {			
			@Override
			public void onTextChanged(CharSequence s, int start, int before, int count) {
				
			}
			
			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				
			}
			
			@Override
			public void afterTextChanged(Editable s) {
				 //获取SharedPreferences对象
           		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
           		//创建编辑，将数据保存至SharedPreferences:
           		Editor editor = mysp.edit();
           		editor.putString("ipaddress", s.toString());
           		//存入数据
           		editor.commit();
			}
		});
		
		portEditView.addTextChangedListener(new TextWatcher() {
			
			@Override
			public void onTextChanged(CharSequence s, int start, int before, int count) {
				
			}
			
			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {

				
			}
			
			@Override
			public void afterTextChanged(Editable s) {
				 //获取SharedPreferences对象
           		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
           		//创建编辑，将数据保存至SharedPreferences:
           		Editor editor = mysp.edit();
           		editor.putString("port", s.toString());
           		//存入数据
           		editor.commit();
				
			}
		});
		
		
		
	}
	
	
	
	
	
	

}
