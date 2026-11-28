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

public class PeopleActivity extends Activity{
	String name1Str, name2Str,phone1Str,phone2Str;
	private EditText name1,name2,phone1,phone2;
	private Button savaButton,addButton;
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_people);
		//找到对应的id
		name1=(EditText)findViewById(R.id.name01);
		name2=(EditText)findViewById(R.id.name02);
		phone1=(EditText)findViewById(R.id.phone01);
		phone2=(EditText)findViewById(R.id.phone02);
		savaButton=(Button)findViewById(R.id.saveButton011);
		addButton=(Button)findViewById(R.id.addButton);
		//读取数据
		SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
		name1Str=mysp.getString("name1","邹秋云");
		name2Str=mysp.getString("name2", "熊江丰");
		phone1Str=mysp.getString("phone1","13750481342");
		phone2Str=mysp.getString("phone2","13592888145");
		//设置内容
		name1.setText(name1Str);
		name2.setText(name2Str);
		phone1.setText(phone1Str);
		phone2.setText(phone2Str);
		//对Button设置监听器
		savaButton.setOnClickListener(new saveButtonOnClickeListenr());
		//对EditText设置监听器
		name1.addTextChangedListener(new TextWatcher() {

			@Override
			public void onTextChanged(CharSequence s, int start, int before, int count) {
				// TODO Auto-generated method stub

			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				// TODO Auto-generated method stub

			}

			@Override
			public void afterTextChanged(Editable s) {
				// TODO Auto-generated method stub
				name1Str=s.toString();
			}
		});


		name2.addTextChangedListener(new TextWatcher() {

			@Override
			public void onTextChanged(CharSequence s, int start, int before, int count) {
				// TODO Auto-generated method stub

			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				// TODO Auto-generated method stub

			}

			@Override
			public void afterTextChanged(Editable s) {
				name2Str=s.toString();

			}
		});

		phone1.addTextChangedListener(new TextWatcher() {

			@Override
			public void onTextChanged(CharSequence s, int start, int before, int count) {
				// TODO Auto-generated method stub

			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				// TODO Auto-generated method stub

			}

			@Override
			public void afterTextChanged(Editable s) {
				// TODO Auto-generated method stub
				phone1Str=s.toString();
			}
		});


		phone2.addTextChangedListener(new TextWatcher() {

			@Override
			public void onTextChanged(CharSequence s, int start, int before, int count) {
				// TODO Auto-generated method stub

			}

			@Override
			public void beforeTextChanged(CharSequence s, int start, int count,
					int after) {
				// TODO Auto-generated method stub

			}

			@Override
			public void afterTextChanged(Editable s) {
				// TODO Auto-generated method stub
				phone2Str=s.toString();
			}
		});

	}






	public class saveButtonOnClickeListenr implements OnClickListener{

		@Override
		public void onClick(View v) {
			// TODO Auto-generated method stub
			SharedPreferences mysp = getSharedPreferences("SP", MODE_PRIVATE);
       		//创建编辑，将数据保存至SharedPreferences:
       		Editor editor = mysp.edit();
       		editor.putString("name1", name1Str);
       		editor.putString("name2", name2Str);
       		editor.putString("phone1",phone1Str);
       		editor.putString("phone2", phone2Str);
       		//存入数据
       		editor.commit();
       		finish();
		}

	}

}
