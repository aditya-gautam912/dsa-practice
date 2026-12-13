# Find Minimum in Rotated Sorted Array — Explanation

## Approach: Binary Search

A rotated sorted array consists of two sorted subarrays separated by a **pivot point** — the smallest element. Our goal is to find this pivot using binary search in `O(log n)` time.

### Key Insight

Compare the middle element with the **rightmost** element of the current search range:

- If `nums[mid] > nums[right]`, the rotation pivot lies **to the right** of `mid` (in the right half), because the array values dropped somewhere after `mid`.
- Otherwise (`nums[mid] <= nums[right]`), the pivot is at `mid` or **to the left** of `mid` (including `mid`), because the right portion is already in ascending order.

By repeatedly narrowing the search range based on this comparison, `low` and `high` converge to the pivot index.

### Algorithm

1. Initialize `low = 0`, `high = n - 1`.
2. While `low < high`:
   - Compute `mid = low + (high - low) / 2`.
   - If `nums[mid] > nums[high]`, set `low = mid + 1` (pivot is in the right half).
   - Else, set `high = mid` (pivot is at `mid` or in the left half).
3. When `low == high`, `nums[low]` is the minimum element.

### Why Compare with `nums[high]`?

Comparing `nums[mid]` with `nums[high]` reliably tells us which half is sorted:
- If `nums[mid] > nums[high]`, the right half contains the rotation drop, so the minimum is to the right.
- If `nums[mid] <= nums[high]`, the right half is sorted ascending, so the minimum cannot be to the right of `mid`; it must be at `mid` or to the left.

This avoids ambiguity and guarantees `O(log n)` time.

### Complexity

- **Time**: O(log n) — binary search halves the search space each iteration.
- **Space**: O(1) — only a few integer variables are used.

### Example Walkthrough

For `nums = [4, 5, 6, 7, 0, 1, 2]`:

| Iteration | low | high | mid | nums[mid] | nums[high] | Comparison | Action |
|-----------|-----|------|-----|-----------|------------|------------|--------|
| 1 | 0 | 6 | 3 | 7 | 2 | 7 > 2 | low = 4 |
| 2 | 4 | 6 | 5 | 1 | 2 | 1 <= 2 | high = 5 |
| 3 | 4 | 5 | 4 | 0 | 1 | 0 <= 1 | high = 4 |
| 4 | 4 | 4 | — | — | — | low == high | Stop |

**Result: `nums[4] = 0`**
