#include <iostream>
#include <string>
using namespace std;

int main(){
  string line;
  int i,count=0;
  while(getline(cin,line)){
  	for(i=0;i<length.line();i++){
    	if(line[i]==' ')
      		count++;
  	}
  	cout<<count<<endl;
  }
  
  
  return 0;
}