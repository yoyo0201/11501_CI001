#include <iostream>
using namespace std;

int main(){
  int a,b,c,d;
  while(cin>>a>>b){
    if(a==b&&b==-1)
      break;
    if(a>b)
      c=a-b;
    else
      c=b-a;
    if(a>b){
      b=b+100;
      d=b-a;
    }
    else{
      a=a+100;
      d=a-b;
    }
    if(c>d)
      cout<<d<<endl;
    else
      cout<<c<<endl;
 
  }
  
  return 0;
}