#include <stdio.h>
#include <stdlib.h>
typedef struct Node Node;
struct Node{int tag;union{int next;struct{int row,col,val;}e;}u;Node *right,*down;};
Node *hdnode[100],*rt[100],*dn[100];int rows,cols,total;
Node *make(int tag){Node *p=calloc(1,sizeof *p);if(!p)exit(1);p->tag=tag;total++;return p;}
void build(int terms){int m=rows>cols?rows:cols;
 for(int i=0;i<m;i++){Node *p=hdnode[i]=make(0);p->right=p->down=p;rt[i]=dn[i]=p;}
 for(int i=0;i<terms;i++){int r,c,v;scanf("%d%d%d",&r,&c,&v);
 if(r<0||r>=rows||c<0||c>=cols||!v)exit(1);
 Node *p=make(1);p->u.e.row=r;p->u.e.col=c;p->u.e.val=v;
 p->right=hdnode[r];rt[r]->right=p;rt[r]=p;
 p->down=hdnode[c];dn[c]->down=p;dn[c]=p;}}
void display(void){for(int r=0;r<rows;r++){Node *p=hdnode[r]->right;
 for(int c=0;c<cols;c++){int v=0;if(p!=hdnode[r]&&p->u.e.col==c){v=p->u.e.val;p=p->right;}printf("%d ",v);}puts("");}}
void sums(void){for(int c=0;c<cols;c++){int sum=0;for(Node *p=hdnode[c]->down;p!=hdnode[c];p=p->down)sum+=p->u.e.val;
 printf("Column %d sum: %d\n",c,sum);}}
void clear(void){int m=rows>cols?rows:cols;for(int r=0;r<rows;r++){
 Node *p=hdnode[r]->right;while(p!=hdnode[r]){Node *q=p;p=p->right;free(q);}}
 for(int i=0;i<m;i++)free(hdnode[i]);}
int main(void){int t;printf("Rows cols terms: ");if(scanf("%d%d%d",&rows,&cols,&t)!=3||rows<1||cols<1||rows>100||cols>100||t<0)return 1;
 Node *header=make(0);header->u.next=rows>cols?rows:cols;build(t);display();sums();
 printf("Nodes: %d Expected: %d\n",total,header->u.next+t+1);clear();free(header);return 0;}
