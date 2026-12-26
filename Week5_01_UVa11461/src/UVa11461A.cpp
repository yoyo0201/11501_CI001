#include <iostream>
using namespace std;

int main(){
  int a,b,i,is,c;
  while(cin>>a>>b){
    c=0;
  	if(a==b&&b==0)
      break;
    for(i=1;i<=320;i++){
      is=i*i;
      if(is>=a&&is<=b)
        c=c+1;
    }
    cout<<c<<endl;
  }
  return 0;
}