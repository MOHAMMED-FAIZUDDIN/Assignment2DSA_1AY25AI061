#include <stdio.h>
#include <stdlib.h>
typedef struct {int id;char name[40];} Job;
Job *q;int cap=4,front=0,count=0;
void add(Job j){
 if(count==cap){Job *p=malloc(2*cap*sizeof(Job));if(!p)exit(1);
 for(int i=0;i<count;i++)p[i]=q[(front+i)%cap];
 free(q);q=p;cap*=2;front=0;}
 q[(front+count)%cap]=j;count++;
}
void process(void){if(!count){puts("Empty");return;}
 printf("Processed %d %s\n",q[front].id,q[front].name);front=(front+1)%cap;count--;}
void display(void){for(int i=0;i<count;i++){Job j=q[(front+i)%cap];printf("%d:%s ",j.id,j.name);}puts("");}
void status(void){printf("Front=%d Rear=%d Capacity=%d\n",count?front:-1,count?(front+count-1)%cap:-1,cap);}
int main(void){int ch;Job j;q=malloc(cap*sizeof(Job));if(!q)return 1;
 while(1){puts("1.Add 2.Process 3.Display 4.Status 0.Exit");if(scanf("%d",&ch)!=1||!ch)break;
 switch(ch){case 1:printf("ID and name: ");if(scanf("%d%39s",&j.id,j.name)==2)add(j);break;
 case 2:process();break;case 3:display();break;case 4:status();break;default:puts("Invalid");}}
 free(q);return 0;
}
