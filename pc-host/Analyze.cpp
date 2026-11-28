#include "Analyze.h"
#include "StdAfx.h"
#define  MaxHeartValue 480
int heartRate(float*buffer,int N)
{
	float ftime;
	int Flag=0;
	int StartIndex=0,EndIndex=0;
	for (int i=0;i<N;i++)
	{
		switch(Flag)
		{
		case 0:if (buffer[i]>MaxHeartValue)
			   {
				   Flag=1;
				   StartIndex=i;
			   }break;
		case 1:
			if (buffer[i]<MaxHeartValue)
			{
				Flag=2;
			}break;
		case 2:
			if (buffer[i]>MaxHeartValue)
			{
				EndIndex=i;

				if ((EndIndex-StartIndex)==0)
				{
					ftime=0;
				}
				else
				{
					if (abs(ftime-(float)60*FS/((EndIndex-StartIndex)))<50||ftime==0)
					{
						float time_temp=0;
						time_temp=FS*60/((EndIndex-StartIndex));
/*						ftime=time_temp;*/
						if ((time_temp>=40&&time_temp<=100))
						{
							ftime=time_temp;
						}
						else
						{
							//不改变ftime的值
						}
					}
				}
				ftime=(int)(ftime);
				Flag=0;
			}break;
		}
	}
	return (int)ftime;
}