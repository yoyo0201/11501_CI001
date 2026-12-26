#include <iostream>
using namespace std;

int main(){
  int tc,n,i,j,max=0,min=1000,temp,a;
  cin>>tc;
  for(i=1;i<=tc;i++){
    max=0;
    min=1000;
  	cin>>n;
    for(j=1;j<=n;j++){
      cin>>temp;
      if(temp>=max)
        max=temp;
      if(temp<=min)
        min=temp;
    }
    a=max-min;
    a=a*2;
    cout<<a<<endl;
  }
  
  return 0;
}