#include <iostream>
using namespace std;

int main(){
  int a,b,i,j,n;
  while(true){
    cin>>a>>b;
    if(a==b&&b==0)
      break;
    n=0;
    for(i=a;i<=b;i++){
      for(j=1;j<b;j++){
        if(j*j==i){
          n=n+1;
        }
        else if(j*j>b)
          break;
      }
    }  
    cout<<n<<endl;
  }  
  return 0;
}