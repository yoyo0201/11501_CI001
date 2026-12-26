#include <iostream>
using namespace std;

int main(){
  int a,i;
  cin>>a;
  for(i=1;i<=a;i++){
    int b;
    cin>>b;
    int age[b];
    for(int j=0;j<b;j++){
      cin>>age[j];
    }
    int c=b/2;
    cout<<"Case "<<i<<": "<<age[c]<<endl;
  }
  return 0; 
}