#include <iostream>
using namespace std;
int main(){
  int a,i,n,t,c,d;
  while(cin>>a){
    d=0;
  	if(a==0)
      break;
    n=0;
    t=a;
    while(t>=1){
      t=t/2;
      n=n+1;
    }
    int b[n];
    for(i=n-1;i>=0;i--){
      c=a%2;
      if(c==1)
        d++;
      b[i]=a%2;
      a=a/2;
    }
    cout<<"The parity of ";
    for(i=0;i<=n-1;i++){
      cout<<b[i];
    }
    cout<<" is "<<d<<" (mod 2)."<<endl;
  }
  return 0;
}