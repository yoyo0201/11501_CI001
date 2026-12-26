#include <iostream>
using namespace std;
int main(){
  int n,a,b,i,g,l,p;
  cin>>n;
  for(i=0;i<n;i++){
  	cin>>g>>l;
    p=l%g;
    if(p==0)
      cout<<g<<" "<<l<<endl;
    else
      cout<<"-1"<<endl;
  }
  return 0;
}