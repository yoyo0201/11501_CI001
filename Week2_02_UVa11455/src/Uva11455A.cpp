#include <iostream>
using namespace std;

int main(){
  int a,b,c,d,e,sum,i;
  cin>>a;
  for(i=0;i<a;i++){
  	cin>>b>>c>>d>>e;
    if(b>c&&b>d&&b>e)
      sum=c+d+e;
    if(c>b&&c>d&&c>e)
      sum=b+d+e;
    if(d>b&&d>c&&d>e)
      sum=b+c+e;
    if(e>b&&e>c&&e>d)
      sum=b+c+d;
    if(b==c&&c==d&&d==e)
      cout<<"square"<<endl;
    else if(b==c&&d==e)
      cout<<"rectangle"<<endl;
    else if(b==d&&c==e)
      cout<<"rectangle"<<endl;
    else if(b==e&&c==d)
      cout<<"rectangle"<<endl;
    else if(sum>b&&sum>c&&sum>d&&sum>e)
      cout<<"quadrangle"<<endl;
    else
      cout<<"banana"<<endl;
    
    
  }
}