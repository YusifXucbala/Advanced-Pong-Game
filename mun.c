#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct StackInt {
  int Top;
  int capacity;
  int *Data;
} Soperand;

void InitializeStack(struct StackInt *S, int capacity) {
  S->Top= -1; //Empty
  S->capacity= capacity;
  S->Data= (int *)malloc(sizeof(int)*capacity);
}

void pushInt(struct StackInt *S, int Val) {
  if(S->Top>=S->capacity) { // 
    printf("Stack is full, cannot push: %d\n", Val);
    return;
  }
  S->Top = S->Top + 1;
  S->Data[S->Top]= Val;
}

int popInt(struct StackInt *S) {
  if(S->Top <= -1) {
    printf("Stack is empty, cannot pop() Top: %d\n", S->Top);
    return -1;
  }
  S->Top = S->Top - 1;
  return S->Data[S->Top+1];
}

int EvaluatePostfix(char *postfix) {
  InitializeStack(&Soperand, 10);

  for(int i=0;i<strlen(postfix); i++) {
    if(isdigit( postfix[i] )) {
       pushInt(&Soperand, postfix[i] - '0');
       continue;
    }
    int operand2 = popInt(&Soperand);
    int operand1 = popInt(&Soperand);
  
    if(postfix[i]=='+')
       pushInt(&Soperand, operand1 + operand2);
    if(postfix[i]=='-')
       pushInt(&Soperand, operand1 - operand2);
    if(postfix[i]=='*')
       pushInt(&Soperand, operand1 * operand2);
    if(postfix[i]=='/')
       pushInt(&Soperand, operand1 / operand2);
  }
  return popInt(&Soperand);
}

int main( ) {
  char *postfix1="345*+";
  char *postfix2="345+*";
  char *postfix3="34-";

  printf("The value of %s IS: %d\n", postfix1,EvaluatePostfix(postfix1));
  printf("The value of %s IS: %d\n", postfix2,EvaluatePostfix(postfix2));
  printf("The value of %s IS: %d\n", postfix3,EvaluatePostfix(postfix3));

  return 0;
}