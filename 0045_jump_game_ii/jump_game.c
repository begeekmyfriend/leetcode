#include <stdio.h>
#include <stdlib.h>


static inline int max(int a, int b)
{
    return a > b ? a : b;
}

static int jump(int* nums, int numsSize)
{
    int lo, hi = 0;
    int steps = 0;
    int fartest = 0;
    /* When we need to get steps, we shall make a search range of [lo, hi].
     * And in each [lo, hi] range there is only one best solution as greedy
     * algorithm so we can make steps++. When we finish searching the [lo, hi]
     * range as indicator lo touches hi, we can move the indicator hi to the
     * farest position as the next search range. Therefor the count of steps is
     * equal to the number of search ranges. Last but not least, set condition
     * lo < size - 1 to avoid overflow. */
    for (i = 0; i < numsSize - 1; i++) {
        fartest = max(i + nums[i], fartest);
        if (lo == hi) {
            hi = fartest;
            steps++;
        }
    }

    return steps;
}

int main(int argc, char **argv)
{
    int i, count = argc - 1;
    int *nums = malloc(count * sizeof(int));
    for (i = 0; i < count; i++) {
        nums[i] = atoi(argv[i + 1]);
    }
    printf("%d\n", jump(nums, count));
    return 0;
}
