#include <stdio.h>
#include "../include/lab2.h"
#include "../include/add.h"

int meow(float x, float eps)
{
   float s;   // сумма ряда
   float a;   // очередной элемент ряда
   float c;   // числитель очередного элемента ряда
   float b;   // знаменатель очередного элемента ряда
   int i;     // номер очередного элемента ряда
   int sign;  // знак очередного элемента ряда

   s=0;
   sign=1;
   i=0;
   c=x;
   b=1;
   a=c/b;

  for(i=0; a>eps; i++)
{
   s=s+a*sign;
   sign=-sign;
   c=c*x*x;
   b=b*(b+1)*(b+2);
   a=c/b;
   if (a<=eps) {break;};
   i=i+1;
 }
 return  s;
 }

void lab2()
{
   float s; // сумма ряда
   float a; // очередной элемент ряда
   float c; // числитель очередного элемента ряда
   float b; // знаменатель очередного элемента ряда
   float x; // входной параметр ряда
   float eps; // пороговое значение
   int i; // номер очередного элемента ряда
   int sign; // знак очередного элемента ряда

   printf("eps=");
   scanf("%f", &eps);
   printf("x=");
   scanf("%f", &x);

   s=0;
   sign=1;
   i=0;
   c=x;
   b=1;
   a=c/b;

   while(a>eps)
{
   s=s+a*sign;
   sign=-sign;
   c=c*x*x;
   b=b*(b+1)*(b+2);
   a=c/b;
   i=i+1;
 }

   printf("n=%d, s=%.2f\n", i, s);
}

void lab2_add()
{
   float x; // входной параметр ряда
   float eps; // пороговое значение

   printf("eps=");
   scanf("%f", &eps);
   printf("x=");
   scanf("%f", &x);
   meow(x, eps);
   printf("n=%d, s=%.2f\n");

return 0;
}
