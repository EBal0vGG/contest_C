#include <stdio.h>
#include <string.h>

int main(void)
{

    const char *s = "Jhd";
    while (*s)
    {
        printf("%s\n", *s);
        s++;
    }
    printf("%s\n", *s);

    return 0;
}