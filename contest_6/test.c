#include <stdio.h>

int main(void)
{
    union {
        unsigned num;
        char c[4];
    } un;

    FILE *file = fopen("input.bin", "rb");

    while (fread(&(un.c), 1, 3, file) == 3) {
        un.c[3] = un.c[2];
        un.c[2] = un.c[1];
        un.c[1] = 0U;
        char c;
        c = un.c[0]; un.c[0] = un.c[3]; un.c[3] = c;
        c = un.c[1]; un.c[1] = un.c[2]; un.c[2] = c;
        printf("%u ", un.num);
    }

    fclose(file);

    return 0;
}