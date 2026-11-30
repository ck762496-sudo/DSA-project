 #include <stdio.h>
 #define max 10
 int cq [max];
 int front = -1;
 int rear=-1;
 void insert (int val)
 {
 	if (( rear+1)% max== front )
 	printf(" overflow");
 	else if(front==-1)
 	{ 
 	 front = rear=0;
 	 cq [rear] = val;
	 }
	 else 
	 {
	 	rear=(rear+1)% max;
	 	cq [rear]= val;
	 }
 return 1;
 
