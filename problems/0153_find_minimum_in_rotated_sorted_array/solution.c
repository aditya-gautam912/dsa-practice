/*
 * Find Minimum in Rotated Sorted Array (LeetCode #153, Medium)
 *
 * Binary search. A rotated sorted array consists of two sorted subarrays.
 * The minimum element is the pivot point where the rotation occurs.
 * Compare mid with right (or left) to decide which half contains the pivot:
 *   - If nums[mid] > nums[right], the pivot is in the right half.
 *   - Otherwise, the pivot is in the left half (including mid).
 * Narrow the search range until low == high, which points to the minimum.
 */

#include <stdio.h>

int findMin(int *nums, int numsSize)
{
    int low = 0;
    int high = numsSize - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        /* If mid element is greater than the rightmost element,
           the pivot (minimum) lies to the right of mid. */
        if (nums[mid] > nums[high])
        {
            low = mid + 1;
        }
        else
        {
            /* Otherwise, the pivot is at mid or to the left of mid. */
            high = mid;
        }
    }

    return nums[low];
}

static void print_array(int *nums, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d", nums[i]);
        if (i + 1 < size)
            printf(", ");
    }
    printf("]");
}

int main(void)
{
    /* Example 1 */
    int nums1[] = {3, 4, 5, 1, 2};
    int r1 = findMin(nums1, 5);
    printf("Input: ");
    print_array(nums1, 5);
    printf(" -> Output: %d | Expected: 1 | %s\n", r1, r1 == 1 ? "PASS" : "FAIL");

    /* Example 2 */
    int nums2[] = {4, 5, 6, 7, 0, 1, 2};
    int r2 = findMin(nums2, 7);
    printf("Input: ");
    print_array(nums2, 7);
    printf(" -> Output: %d | Expected: 0 | %s\n", r2, r2 == 0 ? "PASS" : "FAIL");

    /* Example 3 */
    int nums3[] = {11, 13, 15, 17};
    int r3 = findMin(nums3, 4);
    printf("Input: ");
    print_array(nums3, 4);
    printf(" -> Output: %d | Expected: 11 | %s\n", r3, r3 == 11 ? "PASS" : "FAIL");

    /* Additional test: single element */
    int nums4[] = {5};
    int r4 = findMin(nums4, 1);
    printf("Input: ");
    print_array(nums4, 1);
    printf(" -> Output: %d | Expected: 5 | %s\n", r4, r4 == 5 ? "PASS" : "FAIL");

    return 0;
}
