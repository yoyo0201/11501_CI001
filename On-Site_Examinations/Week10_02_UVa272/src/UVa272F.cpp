#include <iostream>
#include <string>
using namespace std;

int main(){
  string line;
  int count=0;
  while(getline(cin,line)){
    for(int i=0;i<=line.length();i++){
      char c;
      c=line[i];
      if(c=='"'&&count==0){
        c='`';
        cout<<c;
        count++;
      }
      if(c=='"'&&count==1){
        c=39;
        cout<<c;
        count--;
      }
      cout<<c;
    }
    cout<<endl;
  }
  return 0;
}