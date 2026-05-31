#include <stdio.h>
#include <math.h>
#define PI 3.141592653589793
#include "../include/lab1.h"
#include "../include/add.h"

float sqr(float arg) {
    return arg*arg;
}

void lab1()
{
   float R;
   float A;
   float S;
   float S1;
   float S2;

   printf("R=");
   scanf("%f",&R);
   printf("A=");
   scanf("%f",&A);

   S1=PI*R*R;
   S2=A*A;
   S=S1-S2;

printf("S=%.2f\n", S);
}

void lab1_add()
{
   float R;
   float A;
   float S;
   float S1;
   float S2;

   printf("R=");
   scanf("%f",&R);
   printf("A=");
   scanf("%f",&A);

   S1=PI*sqr((float) R);
   S2=sqr((float) A);
   S=S1-S2;

printf("S=%.2f\n", S);
}
