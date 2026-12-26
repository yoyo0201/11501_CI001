#include <iostream>
using namespace std;

int main(){
  int a;
  cin>>a;
  cout<<"Lumberjacks:"<<endl;
  for(int i=0;i<a;i++){
    int count1=0,count2=0;
    int b[10];
    for(int j=0;j<10;j++){
      cin>>b[j];
    }
    for(int j=0;j<9;j++){
      if(b[j]>b[j+1])
        count1++;
    }
    for(int j=0;j<9;j++){
      if(b[j]<b[j+1])
        count2++;
    }
    if(count1==0||count2==0)
      cout<<"Ordered"<<endl;
    else
      cout<<"Unordered"<<endl;
  }
  return 0; 
}