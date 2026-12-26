#include <iostream>
using namespace std;
int main(){
  int a,i,n,t,c,d,f=0;
  while(cin>>a){
  	if(a<0)
      break;
    n=0;
    t=a;
    while(t>=1){
      c=t%3;
      if(c==2)
        t--;
      t=t/3;
      n=n+1;
      if(t==1)
        break;
    }
    int b[n];
    for(i=n-1;i>=0;i--){
      c=a%3;
      b[i]=a%3;
      if(c==2)
        a=a-1;
      a=a/3;
    }
    for(i=0;i<=n-1;i++){
      if(b[0]==0&&i==0)
        f++;
      else
      cout<<b[i];
    }
    cout<<endl;
  }
  
  return 0;  
}