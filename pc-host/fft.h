#ifndef _FFT_H_
#define  _FFT_H_

#define PI 3.14159
#include "stdafx.h"

typedef struct tagComplex
{
	float Re;
	float Im;
}Complex;



int  bitrev(int r,int N);
int GetNextBit(int N);
void DataRev(Complex *S,int N);

void fft(Complex *A,int N);


Complex cadd(Complex A,Complex B);//A+B
Complex csub(Complex A,Complex B);//A-B
Complex cmul(Complex A,Complex B);//A/B


#endif