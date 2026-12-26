#include <iostream>
using namespace std;

int main(){
  int n;
  cin>>n;
  while(n--){
    long long a,b;
    cin>>a;
    a=a*567;
    a=a/9;
    a=a+7492;
    a=a*235;
    a=a/47;
    a=a-498;
    if(a<0)
      a=a*-1;
    a=a%100;
    b=a/10;
    cout<<b<<endl;
    
  }
  return 0;  
}