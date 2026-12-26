#include <iostream>
using namespace std;

int main(){
  int a,b,c,d,first,second,e;
  while(cin>>a>>b>>c>>d){
  	if(a==b&&b==c&&c==d&&d==0)
      break;
    first=a*60+b;
    second=c*60+d;
    e=second-first;
    if(e<0)
      e=e+1440;
    cout<<e<<endl;
  }
	 
  return 0;
}