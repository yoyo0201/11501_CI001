#include <iostream>
using namespace std;

int main(){
  int a,b,c,i;
  cin>>a;
  for(i=0;i<a;i++){
  	cin>>b>>c;
    if(b>c)
      cout<<">";
    else if(b==c)
      cout<<"=";
    else
      cout<<"<";
  }  
  
  return 0; 
}