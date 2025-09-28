#include <stdio.h>

int cnt;

int get_num(char begin)
{
    int num;
    while (begin != ' ')
    {
        begin -= '0';
        num = num * 10 + begin;
        scanf("%c", &begin);
    }
    return num;
}

int PPN()
{
    char smth;
    if (cnt > 0)
    {
        scanf("%c", &smth);
        printf("%c\n", smth);
        switch (smth)
        {
        case '*':
            cnt += 2;
            return PPN() * PPN();
        case '/':
            cnt += 2;
            return PPN() / PPN();
        case ' ':
            return PPN();
        default:
            cnt--;
            return get_num(smth);
        }
    }
    return 1;
}

int main(void)
{
    cnt = 2;
    char a;
    scanf("%c ", &a);
    if (a == '*')
    {
        printf("%d", PPN() * PPN());
    } else
    {
        printf("%d", PPN() / PPN());
    }
    return 0;
}