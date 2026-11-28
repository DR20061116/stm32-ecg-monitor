package com.example.ecg;

import android.app.Activity;
import android.content.SharedPreferences;
import android.content.SharedPreferences.Editor;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.view.View;
import android.view.View.OnClickListener;
import android.widget.Button;
import android.widget.EditText;
import android.widget.Toast;

public class ClientInfActivity extends Activity{
	private Button saveButton=null;
	private EditText nameEditText,sexEditText,ageEditText;
	String name,sex,age;
 
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_clientinf);
		nameEditText=(EditText)findViewById(R.id.editTextname);
		sexEditText=(EditText)findViewById(R.id.editTextsex);
		ageEditText=(EditText)findViewById(R.id.editTextage);
		saveButton=(Button)findViewById(R.id.saveClientButtonID);
		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
		name=mysp.getString("name","陈小明");
		sex=mysp.getString("sex","男");
		age=mysp.getString("age","18");
		nameEditText.setText(name);
		sexEditText.setText(sex);
		ageEditText.setText(age);
		saveButton.setOnClickListener(new saveButtonOnClickListener());
		nameEditText.addTextChangedListener(new TextWatcher() {

			@Override
			public void afterTextChanged(Editable s) {
				//获取SharedPreferences对象
				SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
				//创建编辑，将数据保存至SharedPreferences:
				Editor editor = mysp.edit();
				editor.putString("name", s.toString());
				//存入数据
				editor.commit();
			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				
			}

			@Override
			public void onTextChanged(CharSequence s, int start, int before,
					int count) {
			}
			
		});
		
		sexEditText.addTextChangedListener(new TextWatcher() {

			@Override
			public void afterTextChanged(Editable s) {
				//获取SharedPreferences对象
				SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
				//创建编辑，将数据保存至SharedPreferences:
				Editor editor = mysp.edit();
				editor.putString("sex", s.toString());
				//存入数据
				editor.commit();
			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				
			}

			@Override
			public void onTextChanged(CharSequence s, int start, int before,
					int count) {
			}
			
		});
		
		ageEditText.addTextChangedListener(new TextWatcher() {

			@Override
			public void afterTextChanged(Editable s) {
				//获取SharedPreferences对象
				SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
				//创建编辑，将数据保存至SharedPreferences:
				Editor editor = mysp.edit();
				editor.putString("age", s.toString());
				//存入数据
				editor.commit();
			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				
			}

			@Override
			public void onTextChanged(CharSequence s, int start, int before,
					int count) {
			}
			
		});
		
		
	}
	
	public class saveButtonOnClickListener implements OnClickListener{

		@Override
		public void onClick(View arg0) {
			 Toast.makeText(ClientInfActivity .this, "保存个人信息成功", Toast.LENGTH_SHORT).show();
			 finish();
		}
		
	}
	
            
}
