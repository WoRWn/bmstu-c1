#include "my_string.h"
#include "testing.h"
#include <stdio.h>
#define OK_EXIT_CODE 0

int main(void)
{
    int failed_strpbrk = 0;
    int failed_strspn = 0;
    int failed_strcspn = 0;
    int failed_strchr = 0;
    int failed_strrchr = 0;
    test_functions(&failed_strpbrk, &failed_strspn, &failed_strcspn, &failed_strchr, &failed_strrchr);
    print_results(&failed_strpbrk, &failed_strspn, &failed_strcspn, &failed_strchr, &failed_strrchr);
    return OK_EXIT_CODE;
}
