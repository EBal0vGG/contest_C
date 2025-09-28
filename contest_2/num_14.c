#include <stdio.h>

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    if (ret != 1 || N < 1 || N > 1000)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    }
    int permutation[N], nums[N], sum = 0;
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &permutation[i]);
        sum += permutation[i];
        nums[i] = N - i;
    }
    if (sum > N)
    {
        printf("%d\n", -1);
        return 0;
    }
    int fst_non_zero = 0;
    for (int i = 0; i < N; i++)
    {
        for (; nums[fst_non_zero] == 0; fst_non_zero++);
        int ind = fst_non_zero;
        while (permutation[i])
        {
            ind++;
            if (nums[ind])
            {
                permutation[i]--;
            }
        }
        printf("%d ", nums[ind]);
        nums[ind] = 0;
    }
    return 0;
}