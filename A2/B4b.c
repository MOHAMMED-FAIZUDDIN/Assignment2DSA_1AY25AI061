#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Node{char x;struct Node *next;}Node;
Node *stack=NULL,*front=NULL,*rear=NULL;
Node *make(char c){Node *p=malloc(sizeof *p);p->x=c;p->next=NULL;return p;}
void push(char c){Node *p=make(c);p->next=stack;stack=p;}
void enqueue(char c){Node *p=make(c);if(rear)rear->next=p;else front=p;rear=p;}
char pop(void){Node *p=stack;char c=p->x;stack=p->next;free(p);return c;}
char dequeue(void){Node *p=front;char c=p->x;front=p->next;if(!front)rear=NULL;free(p);return c;}
int main(void){char word[100];int ok=1;printf("Enter word: ");if(scanf("%99s",word)!=1)return 1;
 for(int i=0;word[i];i++){push(word[i]);enqueue(word[i]);}
 while(stack&&front){char a=pop(),b=dequeue();if(a!=b)ok=0;}
 puts(ok?"Palindrome":"Not palindrome");return 0;}
