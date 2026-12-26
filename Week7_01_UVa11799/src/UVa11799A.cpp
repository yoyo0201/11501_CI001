#include <iostream>
using namespace std;

int main(){
  int tc,n,i,a=0,b,j;
  cin>>tc;
  for(i=1;i<=tc;i++){
    a=0;
  	cin>>n;
    for(j=1;j<=n;j++){
      b=a;
      cin>>a;
      if(b>a)
        a=b;
    }
    cout<<"Case "<<i<<": "<<a<<endl;
  }
  
  return 0;
}