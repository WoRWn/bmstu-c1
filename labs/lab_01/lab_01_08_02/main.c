#include <stdio.h>
#include <stdbool.h>

bool is_valid(int, int);
unsigned int cyclic_shift(unsigned int, int);
void print_binary_num(unsigned int);

int main(void)
{
    unsigned int a;
    int n;
    printf("Input: ");
    int input_check = scanf("%u %d", &a, &n);
    int exit_code;
    if (! is_valid(input_check, n))
    {
        printf("Error: input error.");
        exit_code = 1;
    }
    else
    {
        exit_code = 0;
        unsigned int shifted_a = cyclic_shift(a, n);
        printf("Result: ");
        print_binary_num(shifted_a);
    }
    return exit_code;
}


bool is_valid(int check, int n)
{
    return (check == 2 && n >= 0);
}

 
unsigned int cyclic_shift(unsigned int a, int n)
{
    unsigned int result = (a << n) | (a >> (32 - n));
    return result;
}


void print_binary_num(unsigned int a)
{
    for (int i = 31; i >= 0; i--)
    {
        unsigned int result = (a >> i) & 1;
        printf("%u", result);
    }
    printf("\n");
}
