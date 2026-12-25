#include <stdio.h>
#define M 12
int mem[M],boundary[M],top[M],n;
void init(void){for(int i=0;i<n;i++){boundary[i]=i*M/n;top[i]=boundary[i]-1;}}
void show(void){printf("boundary: ");for(int i=0;i<n;i++)printf("%d ",boundary[i]);
 printf("\ntop: ");for(int i=0;i<n;i++)printf("%d ",top[i]);
 printf("\nmemory: ");for(int j=0;j<M;j++){int used=0;for(int i=0;i<n;i++)if(j>=boundary[i]&&j<=top[i])used=1;
 if(used)printf("%d ",mem[j]);else printf("_ ");}puts("");}
int stack_full(int i){
 int j=i;while(j<n-1&&top[j]+1==boundary[j+1])j++;
 if((j==n-1&&top[j]<M-1)||(j<n-1&&top[j]+1<boundary[j+1])){
 for(int k=j;k>i;k--){for(int p=top[k];p>=boundary[k];p--)mem[p+1]=mem[p];top[k]++;boundary[k]++;}return 0;}
 j=i;while(j>0&&boundary[j]==top[j-1]+1)j--;
 if((j==0&&boundary[j]>0)||(j>0&&boundary[j]>top[j-1]+1)){
 for(int k=j;k<=i;k++){for(int p=boundary[k];p<=top[k];p++)mem[p-1]=mem[p];top[k]--;boundary[k]--;}return 1;}
 puts("Memory full");return -1;
}
void add(int i,int x){int end=i==n-1?M:boundary[i+1];
 if(top[i]+1==end){int r=stack_full(i);if(r<0)return;}
 mem[++top[i]]=x;
}
void del(int i){if(top[i]<boundary[i])puts("Empty");else printf("Deleted %d\n",mem[top[i]--]);}
int main(void){int ch,i,x;printf("Number of stacks: ");if(scanf("%d",&n)!=1||n<1||n>M)return 1;init();
 while(1){puts("1.Add 2.Delete 0.Exit");if(scanf("%d",&ch)!=1||!ch)break;
 if(scanf("%d",&i)!=1)break;if(i<0||i>=n){puts("Invalid stack");continue;}
 if(ch==1){scanf("%d",&x);add(i,x);}else if(ch==2)del(i);show();}return 0;}
