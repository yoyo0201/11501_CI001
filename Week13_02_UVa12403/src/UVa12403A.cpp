#include <iostream>
#include <string>
using namespace std;

int main(){
  int a,total=0;
  string s;
  cin>>a;
  for(int i=0;i<a;i++){
    int add;
    cin>>s;
    if(s=="donate"){
      cin>>add;
      total=total+add;
    }
    else if(s=="report")
      cout<<total<<endl;
  }
  return 0;
}