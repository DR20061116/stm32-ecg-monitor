package com.example.ecg;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import android.R.layout;
import android.app.ListActivity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.ListView;
import android.widget.SimpleAdapter;

public class setlist extends ListActivity{
	
	
	@Override
	public void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		SimpleAdapter adapter = new SimpleAdapter(this,getData(),R.layout.setlist,
				new String[]{"Context","img"},
				new int[]{R.id.IPcontentId,R.id.img});
		setListAdapter(adapter);
	}
	
	private List<Map<String, Object>> getData() {
		List<Map<String, Object>> list = new ArrayList<Map<String, Object>>();

		Map<String, Object> map = new HashMap<String, Object>();
		map.put("Context", "网络IP和端口");
		map.put("img", R.drawable.socket);
		list.add(map);
		
		map = new HashMap<String, Object>();
		map.put("Context", "联系人");
		map.put("img", R.drawable.contact);
		list.add(map);
		
		map = new HashMap<String, Object>();
		map.put("Context", "短信内容");
		map.put("img", R.drawable.context);
		list.add(map);
		
		return list;
	}

    //单击某个按键后
	@Override
	protected void onListItemClick(ListView l, View v, int position, long id) {
		super.onListItemClick(l, v, position, id);
		if(position==0)jumpToIPActivity();
		if(position==1)jumpToPeopleActivity();
		if(position==2)jumpToMessageContextActivity();	
	}
	
	void jumpToIPActivity(){
		Intent intent=new Intent();
		intent.setClass(this,IPActivity.class);
		startActivity(intent);
	}
	
	void jumpToMessageContextActivity(){
		Intent intent=new Intent();
		intent.setClass(this,MessageContextActivity.class);
		startActivity(intent);
	}
	
	
	void jumpToPeopleActivity(){
		Intent intent=new Intent();
		intent.setClass(this,PeopleActivity.class);
		startActivity(intent);
	}
	

	
	

}
