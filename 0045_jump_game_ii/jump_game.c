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
    /* The greedy algorithm is a specific dynamic programming. When we need
     * to find the least step count, we can assume the least step count of
     * nums[lo...hi] is N and the farest position we can reach is [farest].
     * Therefore and the least N+1 steps we can reach is the slice window
     * of [hi...farest], and so is the farest position. Therefore, we will
     * infer the iteration of the farest position as well as the slice
     * window [lo...hi] be like: [lo...hi] => [hi...farest]. Finally we can
     * resolve the lower and upper bound of slice window from 0 to size-1.
     */
    for (lo = 0; lo < numsSize - 1; lo++) {
        fartest = max(lo + nums[lo], fartest);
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
