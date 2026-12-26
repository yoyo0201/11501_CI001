#include <iostream>
using namespace std;
main(){
  long long a,i,sum=0,b;
  while(cin>>a){
    if(a==0)
      break;
    while(a>=10){
    	a=(a/10)+(a%10); 
    }
     
  	cout<<a<<endl;
  }
  
  
 return 0; 
}