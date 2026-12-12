/*
 * Maximum Product Subarray (LeetCode #152, Medium)
 *
 * Dynamic programming. At each position, a negative number can flip the
 * sign, so we must track both the maximum and minimum product ending at
 * the current position. The new maximum is the max of:
 *   - nums[i]                 (start a new subarray here)
 *   - nums[i] * prev_max      (extend the previous max subarray)
 *   - nums[i] * prev_min      (extend the previous min subarray, useful
 *                             when nums[i] is negative)
 * Similarly for the new minimum. Track the global maximum seen so far.
 */

#include <stdio.h>
#include <stdlib.h>

static int max_int(int a, int b)
{
    return a > b ? a : b;
}

static int min_int(int a, int b)
{
    return a < b ? a : b;
}

int maxProduct(int *nums, int numsSize)
{
    int max_ending = nums[0];
    int min_ending = nums[0];
    int max_so_far = nums[0];

    for (int i = 1; i < numsSize; i++)
    {
        int num = nums[i];

        /* Use previous values before they are overwritten */
        int prev_max = max_ending;
        int prev_min = min_ending;

        max_ending = max_int(num, max_int(num * prev_max, num * prev_min));
        min_ending = min_int(num, min_int(num * prev_max, num * prev_min));

        if (max_ending > max_so_far)
            max_so_far = max_ending;
    }

    return max_so_far;
}

static void print_array(int *nums, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d", nums[i]);
        if (i + 1 < size)
            printf(",");
    }
    printf("]");
}

int main(void)
{
    /* Example 1 */
    int nums1[] = {2, 3, -2, 4};
    int r1 = maxProduct(nums1, 4);
    printf("Input: ");
    print_array(nums1, 4);
    printf(" -> Output: %d | Expected: 6 | %s\n", r1, r1 == 6 ? "PASS" : "FAIL");

    /* Example 2 */
    int nums2[] = {-2, 0, -1};
    int r2 = maxProduct(nums2, 3);
    printf("Input: ");
    print_array(nums2, 3);
    printf(" -> Output: %d | Expected: 0 | %s\n", r2, r2 == 0 ? "PASS" : "FAIL");

    /* Additional test: single element */
    int nums3[] = {-2};
    int r3 = maxProduct(nums3, 1);
    printf("Input: ");
    print_array(nums3, 1);
    printf(" -> Output: %d | Expected: -2 | %s\n", r3, r3 == -2 ? "PASS" : "FAIL");

    return 0;
}
