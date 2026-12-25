#include <stdio.h>
#include <stdlib.h>
typedef struct Node{int x;struct Node *next;}Node;
Node *head=NULL;
Node *make(int x){Node *p=malloc(sizeof *p);p->x=x;p->next=NULL;return p;}
Node *find(int x){Node *p=head;while(p&&p->x!=x)p=p->next;return p;}
void front(int x){Node *p=make(x);p->next=head;head=p;}
void end(int x){Node **p=&head;while(*p)p=&(*p)->next;*p=make(x);}
void after(int k,int x){Node *p=find(k);if(!p)return;Node *q=make(x);q->next=p->next;p->next=q;}
void del(int x){Node **p=&head;while(*p&&(*p)->x!=x)p=&(*p)->next;
 if(*p){Node *q=*p;*p=q->next;free(q);}}
void display(void){for(Node *p=head;p;p=p->next)printf("%d ",p->x);puts("");}
int length(void){int n=0;for(Node *p=head;p;p=p->next)n++;return n;}
void reverse(void){Node *lead=NULL,*middle=head,*trail;
 while(middle){trail=middle->next;middle->next=lead;lead=middle;middle=trail;}head=lead;}
void concat(void){int n,x;printf("Second chain size: ");scanf("%d",&n);
 Node *second=NULL,**p=&second;while(n-->0){scanf("%d",&x);*p=make(x);p=&(*p)->next;}
 Node **q=&head;while(*q)q=&(*q)->next;*q=second;}
int main(void){int c,x,k;while(1){puts("1.Front 2.End 3.After 4.Delete 5.Search 6.Display 7.Length 8.Reverse 9.Concat 0.Exit");
 if(scanf("%d",&c)!=1||!c)break;
 switch(c){case 1:scanf("%d",&x);front(x);break;case 2:scanf("%d",&x);end(x);break;
 case 3:scanf("%d%d",&k,&x);after(k,x);break;case 4:scanf("%d",&x);del(x);break;
 case 5:scanf("%d",&x);puts(find(x)?"Found":"Not found");break;
 case 6:display();break;case 7:printf("%d\n",length());break;case 8:reverse();break;case 9:concat();break;}}
 while(head){Node *p=head;head=head->next;free(p);}return 0;}
