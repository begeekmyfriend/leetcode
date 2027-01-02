#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static int compare(const void *a, const void *b)
{
    return *(int *) a - *(int *) b;
}

static void dfs(int *nums, int size, bool *used, int *stack,
                int len, int **results, int *count, int *col_size)
{
    int i;

    if (len == size) {
        results[*count] = malloc(len * sizeof(int));
        memcpy(results[*count], stack, len * sizeof(int));
        col_size[*count] = size;
        (*count)++;
        return;
    }

    /* Reverse order is allowed in permutation so at each level it could
     * search from [0] except from the selected[used] ones. Note we should
     * apply used array mark to erase duplicated elements at different levels
     * since the start indicator of loop is always from [0].
     */
    for (i = 0; i < size; i++) {
        /* used marks remaining allowable elements in the next DFS level */
        if (!used[i]) {
            if (i > 0 && !used[i - 1] && nums[i - 1] == nums[i]) {
                /* The !used[i - 1] condition means reverse order of duplicated 
                 * adjacent elements picked at different levels is not allowed
                 * in all the permutations.
                 */
                continue;
            }
            stack[len] = nums[i];
            used[i] = true;
            dfs(nums, size, used, stack, len + 1, results, count, col_size);
            used[i] = false;
        }
    }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *returnColumnSizes array must be malloced, assume caller calls free().
 */
static int **permute(int* nums, int numsSize, int* returnSize, int **returnColumnSize)
{
    qsort(nums, numsSize, sizeof(int), compare);

    int count = 0, cap = 10000;
    int *stack = malloc(numsSize * sizeof(int));
    int **results = malloc(cap * sizeof(int *));
    bool *used = malloc(numsSize * sizeof(bool));
    memset(used, false, numsSize * sizeof(bool));
    *returnSize = 0;
    *returnColumnSize = malloc(cap * sizeof(int));
    dfs(nums, numsSize, used, stack, 0, results, returnSize, *returnColumnSize);
    return results;
}

int main(int argc, char **argv)
{
    if (argc <= 1) {
        fprintf(stderr, "Usage: ./test ...\n");
        exit(-1);
    }

    int i, j, count = argc - 1;
    int *nums = malloc(count * sizeof(int));
    for (i = 0; i < count; i++) {
        nums[i] = atoi(argv[i + 1]);
    }

    int *col_sizes;
    int **lists = permute(nums, argc - 1, &count, &col_sizes);
    for (i = 0; i < count; i++) {
        for (j = 0; j < col_sizes[i]; j++) {
            printf("%d", lists[i][j]);
        }
        putchar('\n');
    }

    return 0;
}
