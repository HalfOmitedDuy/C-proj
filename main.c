#include <stdio.h> 
int main() { 
    char name[30]; 
    float f; 
    printf("Your name: "); 
    scanf("%29s", name); 
    printf("Temperature in Fahrenheit: "); 
    scanf("%f", &f); 
    float c = (f - 32) * 5 / 9; 
    printf("Hi %s, %.1f F is %.1f C\n", name, f, c); 
    return 0; 
} 