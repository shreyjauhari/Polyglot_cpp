#include<iostream>
#include<cstdlib>
using namespace std;
#include<iostream>

using namespace std;

int main(){

cout<<"hello world"<<endl;

system("python temp_py_1.py");

int n;

cout<<"enter a number: ";
cin>>n;
cout<<endl;

for(int i=0;i<n;i++){
cout<<i*2<<endl;
}

system("python temp_py_2.py");

return 0;
}
