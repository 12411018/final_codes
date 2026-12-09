#include<iostream> 
using namespace std;

int main(){

   int arr[4]={1,0,1,0};

 for( int i=0;i<4;i++){

    if(arr[i]==1){

        cout<<"+v";
    }
    else{
        cout<<"0v";
    }
 }


 return 0;
}