#include <stdio.h>
#include <stdlib.h>
typedef struct Node{int x;struct Node *llink,*rlink;}Node;
Node head;
void init(void){head.llink=head.rlink=&head;}
Node *find(int x){for(Node *p=head.rlink;p!=&head;p=p->rlink)if(p->x==x)return p;return NULL;}
void dinsert(Node *node,Node *newnode){if(!node||!newnode)return;
 newnode->rlink=node->rlink;newnode->llink=node;node->rlink->llink=newnode;node->rlink=newnode;}
void ddelete(Node *node,Node *deleted){if(!deleted||deleted==&head){puts("Cannot delete head or missing node");return;}
 if(node!=deleted->llink)return;deleted->llink->rlink=deleted->rlink;deleted->rlink->llink=deleted->llink;free(deleted);}
Node *make(int x){Node *p=malloc(sizeof *p);p->x=x;return p;}
void display(void){printf("Forward: ");for(Node *p=head.rlink;p!=&head;p=p->rlink)printf("%d ",p->x);
 printf("\nBackward: ");for(Node *p=head.llink;p!=&head;p=p->llink)printf("%d ",p->x);puts("");}
int verify(void){Node *p=&head;do{if(p!=p->llink->rlink||p!=p->rlink->llink)return 0;p=p->rlink;}while(p!=&head);return 1;}
int main(void){int c,x,k;init();while(1){puts("1.Append 2.Insert after 3.Delete 4.Display 5.Verify 0.Exit");
 if(scanf("%d",&c)!=1||!c)break;
 if(c==1){scanf("%d",&x);dinsert(head.llink,make(x));}
 if(c==2){scanf("%d%d",&k,&x);Node *p=find(k);if(p)dinsert(p,make(x));}
 if(c==3){scanf("%d",&x);Node *p=find(x);ddelete(p?p->llink:NULL,p);}
 if(c==4)display();if(c==5)puts(verify()?"Valid":"Invalid");}
 while(head.rlink!=&head)ddelete(&head,head.rlink);return 0;}
