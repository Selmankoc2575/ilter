#pragma once
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
// Keep results independent of float printf support on ARM.
struct MathInput {
  const char* p;
  int err=0;
  explicit MathInput(const char*s):p(s){}
  double atom(int depth){
    if(err)return 0;
    bool neg=false;
    while(*p=='+'||*p=='-'){if(*p++=='-')neg=!neg;}
    double v=0;
    if(*p=='('){
      if(depth>=10){err=3;return 0;}
      ++p;v=sum(depth+1);
      if(*p==')')++p;else if(!err)err=1;
    }else{
      char* end;
      v=strtod(p,&end);
      if(p==end){err=1;return 0;}
      p=end;
    }
    return neg?-v:v;
  }
  double product(int d){
    double v=atom(d);
    while(!err&&(*p=='*'||*p=='/')){
      char op=*p++; double b=atom(d);if(err)break;
      if(op=='/'&&b==0){err=2;break;}
      v=op=='*'?v*b:v/b;
    }
    return v;
  }
  double sum(int d){
    double v=product(d);
    while(!err&&(*p=='+'||*p=='-')){
      char op=*p++;double b=product(d);
      v=op=='+'?v+b:v-b;
    }
    return v;
  }
  int answer(char* out){
    double v=sum(0);
    if(err)return err;
    if(*p)return 1;
    if(!isfinite(v)||fabs(v)>=1e12)return 3;
    double a=fabs(v);
    uint64_t n=(uint64_t)a;
    uint32_t f=(uint32_t)((a-double(n))*100000000.0+0.5);
    if(f>=100000000){n++;f=0;}
    if(n>=1000000000000ULL || (!n&&!f&&v!=0&&a>=1e-14))return 3;
    if(v<0&&(f||n))*out++='-';
    char rev[16];int count=0;
    do{rev[count++]=char('0'+n%10);n/=10;}while(n);
    while(count)*out++=rev[--count];
    if(f){
      *out++='.';
      for(uint32_t div=10000000;div && f;div/=10){
        *out++=char('0'+f/div);f%=div;
      }
    }
    *out=0;return 0;
  }
};
