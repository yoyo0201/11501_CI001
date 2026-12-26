#include <iostream>
#include <bitset>
using namespace std;
int main(){
  int a,b,t,n;
  while(cin>>a){
    if(a==0)
      break;
    t=a;
    n=0
    while(t>=1){
      t=t/2;
      n++;
    }
    bitset<n> a{a}
    
  }
  
  return 0;
}