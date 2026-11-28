#ifndef DATA_STRUCT_H_
#define  DATA_STRUCT_H_

typedef struct Node
{
	int data;
	struct Node *next;
}QNode;

typedef struct Queue
{
	QNode* front;
	QNode* rear;
}LQueue;


LQueue *  Init_LQueue();
void In_LQueue(LQueue *q , int x);
int Empty_LQueue( LQueue *q);
int Out_LQueue(LQueue *q , int *x);

#endif 
