#include <iostream>
#include <string>

using namespace std;

template<class T>
class Stack {
private:
  int Top;
  int capacity;
  T *Data;
public:
  Stack(int capacity=10) {
    Top= -1; //Empty
    this->capacity= capacity;
    Data= new T[capacity];
  }
  void push(T Val) {
    if(Top >= capacity) { 
      cout<<"Stack is full, cannot push: " <<Val<<endl;
      return;
    }
    Top = Top + 1;
    Data[Top]= Val;
  }
  int pop( ) {
    if(Top <= -1) {
      cout<<"Stack is empty, cannot pop() Top: "<<Top<<endl;
      return -1;
    }
    Top = Top - 1;
    return Data[Top+1];
  }
};

int EvaluatePostfix(string postfix) {
  Stack<int> Soperand(10);

  for(int i=0;i<postfix.length(); i++) {
    if(isdigit( postfix[i] )) {
       Soperand.push( postfix[i] - '0');
       continue;
    }
    int operand2 = Soperand.pop();
    int operand1 = Soperand.pop();
  
    if(postfix[i]=='+')
       Soperand.push(operand1+operand2);
    if(postfix[i]=='-')
       Soperand.push(operand1-operand2);
    if(postfix[i]=='*')
       Soperand.push(operand1*operand2);
    if(postfix[i]=='/')
       Soperand.push(operand1/operand2);
  }
  return Soperand.pop();
}

int main( ) {
  string postfix1="345*+";
  string postfix2="345+*";
  string postfix3="34-";

  cout<<"The value of: "<<postfix1<<" IS:"<<EvaluatePostfix(postfix1)<<endl;
  cout<<"The value of: "<<postfix2<<" IS:"<<EvaluatePostfix(postfix2)<<endl;
  cout<<"The value of: "<<postfix3<<" IS:"<<EvaluatePostfix(postfix3)<<endl;
  return 0;
}