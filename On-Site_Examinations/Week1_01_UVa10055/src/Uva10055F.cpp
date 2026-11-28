#include <iostream>
using namespace std;
int main(){
	int a,b,c,i;
  	for(i=0;i<=3;i++){
  	cin>>a>>b;
  	if(a>b){
      c=a-b;
      cout<<c<<"/n";}
  	else{
      c=b-a;
      cout<<c<<"/n";}
    }
}