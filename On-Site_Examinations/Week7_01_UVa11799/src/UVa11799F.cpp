#include <iostream>
using namespace std;

int main(){
  int tc,n,i,a=0,b;
  cin>>tc;
  for(i=1;i<=tc;i++){
    a=0;
  	cin>>n;
    for(i=1;i<=n;i++){
      b=a;
      cin>>a;
      if(b>a)
        a=b;
    }
    cout<<"Case "<<tc<<": "<<a<<endl;
  }
  
  return 0;
}