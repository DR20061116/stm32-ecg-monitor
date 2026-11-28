#include "stdafx.h"
#include "fft.h"
#include "math.h"

int bitrev(int b,int N)
{
	int rev=0;
	int B=GetNextBit(N);
	for (int i=0;i<B;i++)
	{
		if ((b&(1<<i))!=0)
		{
			rev|=1<<(B-i-1);
		}
	}
	return rev;
}

int GetNextBit(int N)
{
	int B=0;
	while(N>pow(2,B))
	{
		B++;
	}
	return B;
}


void DataRev(Complex *S,int N)
{
	int B=GetNextBit(N);
	Complex Temp[1024];
	for (int i=0;i<N;i++)
	{
		Temp[i]=S[i];
	}
	for (i=0;i<N;i++)
	{
		S[i]=Temp[bitrev(i,N)];
	}
}

void fft(Complex *XF,int N)
{
	DataRev(XF,N);
	int k,i,p,q,M;
	Complex A,B,V,W;//A=G(k)   B=Wnk*H(k)  V=Wk  W算子
	M=2;
	while(M<=N)
	{
		//W旋转因子,W=e^(-2*PI*j)/M
		W.Re=cos(2*PI/M);
		W.Im=sin(-2*PI/M);

		V.Re=1.0;
		V.Im=0;
		for (k=0;k<M/2;k++)
		{
			for (i=0;i<N;i+=M)
			{
				p=k+i;
				q=p+M/2;
				A=XF[p];
				B=cmul(XF[q],V);
				XF[p]=cadd(A,B);
				XF[q]=csub(A,B);
			}
			V=cmul(W,V);
		}
		M=M*2;
	}
}


Complex cadd(Complex A,Complex B)//A+B
{
	Complex result;
	result.Re=A.Re+B.Re;
	result.Im=A.Im+B.Im;
	return result;
}
Complex csub(Complex A,Complex B)//A-B
{
	Complex result;
	result.Re=A.Re-B.Re;
	result.Im=A.Im-B.Im;
	return result;
}
Complex cmul(Complex A,Complex B)//A*B
{
	Complex result;
	result.Re=A.Re*B.Re-A.Im*B.Im;
	result.Im=A.Im*B.Re+A.Re*B.Im;
	return result;

}