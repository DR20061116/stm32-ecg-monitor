#include "StdAfx.h"
#include "DataStruct.h"

LQueue * Init_LQueue()
{	
	QNode *p;
/*	LQueue * q;*/
/*	q=(LQueue *)malloc(sizeof(LQueue)); / *申请头尾指针结点* /*/
	p=(QNode *)malloc(sizeof(QNode)); /*申请链队头结点*/
	p->next=NULL;

	ql.front=p;
	ql.rear=p;

	return (&ql);
}

void In_LQueue(LQueue *q , int x)
{ 
	QNode *p;
	p=(QNode *)malloc(sizeof(QNode)); /*申请新结点*/

	p->data=x; p->next=NULL;
	q->rear->next=p;
	q->rear=p;
}

int Empty_LQueue( LQueue *q)
{ 
	if (q->front==q->rear)
		return 1;
	else return 0;
}

int Out_LQueue(LQueue *q , int *x)
{	
	QNode *p;
	if (Empty_LQueue(q))
	{
		/*AfxMessageBox("队列空");*/
		return 0;
	}
	else
	{ 
		p=q->front->next;
		q->front->next=p->next;
		*x=p->data;
		free(p);
		if (q->front->next==NULL)
		q->rear=q->front;
		return 1;
	}
}
