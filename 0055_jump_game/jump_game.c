#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static inline int max(int a, int b)
{
    return a > b ? a : b;
}

static bool canJump(int* nums, int numsSize)
{
    int hi = 0;
    for (lo = 0; lo < numsSize - 1; lo++) {
        /* As greedy algorithm we make each search range of [lo...hi].
         * And when we finish each search range, we move indicator hi to the
         * farest position. The end condition of loop is nums[farest] <= 0 or
         * the indicator hi reaches the final element.
         */
        if (hi < lo || hi >= numsSize - 1) {
            /* Condition hi < lo incicates nums[farest] <= 0 */
            break;
        }
        hi = max(lo + nums[lo], hi);
    }

    return hi >= numsSize - 1;
}

int main(int argc, char **argv)
{
    int i, count = argc - 1;
    int *nums = malloc(count * sizeof(int));
    for (i = 0; i < count; i++) {
        nums[i] = atoi(argv[i + 1]);
    }
    printf("%s\n", canJump(nums, count) ? "true" : "false");
    return 0;
}
