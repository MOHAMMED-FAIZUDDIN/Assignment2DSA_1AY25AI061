#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
typedef struct {int *a,n,cap;} Stack;
void init(Stack *s){s->n=0;s->cap=4;s->a=malloc(4*sizeof(int));}
void push(Stack *s,int x){
 if(s->n==s->cap){int c=s->cap*2;int *p=realloc(s->a,c*sizeof(int));
 if(!p) exit(1);printf("stack grew from %d to %d\n",s->cap,c);s->a=p;s->cap=c;}
 s->a[s->n++]=x;
}
int pop(Stack *s){return s->a[--s->n];}
void show(Stack *s,int chars){printf(" stack: ");for(int i=0;i<s->n;i++) if(chars) printf("%c ",s->a[i]);else printf("%d ",s->a[i]);puts("");}
int isp(int c){return c=='('?0:c=='+'||c=='-'?2:4;}
int icp(int c){return c=='('?5:isp(c);}
int main(void){
 char in[256],post[256];int bal=0,k=0;Stack s,t;init(&s);init(&t);
 if(!fgets(in,sizeof in,stdin))return 0;
 for(int i=0;in[i];i++){if(in[i]=='(')bal++;if(in[i]==')'&&--bal<0)break;}
 if(bal){puts("Unbalanced parentheses");goto done;}
 for(int i=0;in[i];i++){
 int c=in[i];if(isspace(c))continue;
 if(isdigit(c))post[k++]=c;
 else if(c==')'){while(s.n&&s.a[s.n-1]!='(')post[k++]=pop(&s);if(s.n)pop(&s);}
 else if(strchr("(+-*/%",c)){while(s.n&&isp(s.a[s.n-1])>=icp(c))post[k++]=pop(&s);push(&s,c);}
 else {puts("Invalid token");goto done;}
 printf("%c",c);show(&s,1);
 }
 while(s.n)post[k++]=pop(&s);post[k]=0;printf("Postfix: %s\n",post);
 for(int i=0;post[i];i++){
 int c=post[i];if(isdigit(c))push(&t,c-'0');else{
 if(t.n<2){puts("Invalid expression");goto done;}int b=pop(&t),a=pop(&t),v=0;
 if((c=='/'||c=='%')&&b==0){puts("Division by zero");goto done;}
 switch(c){case '+':v=a+b;break;case '-':v=a-b;break;case '*':v=a*b;break;case '/':v=a/b;break;case '%':v=a%b;break;}push(&t,v);}
 printf("%c",c);show(&t,0);
 }
 if(t.n==1)printf("Result: %d\n",pop(&t));else puts("Invalid expression");
 done: free(s.a);free(t.a);return 0;
}
