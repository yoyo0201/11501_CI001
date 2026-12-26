#include <iostream>
using namespace std;
main(){
  int a,i,sum=0;
  while(true){
    sum=0;
    cin>>a;
    if(a==0)
      break;
    while(a>=10){
      sum+=a%10;
      
     
    }
  	cout<<sum<<endl;
  }
  
  
 return 0; 
}