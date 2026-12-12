# Maximum Product Subarray — Explanation

## Approach: Dynamic Programming with Max/Min Tracking

The key insight is that a **negative number can flip the sign** of a product. A very small (negative) product multiplied by another negative number can become the largest positive product. Therefore, at each position, we must track **both** the maximum and minimum product ending at that position.

### Algorithm

For each element `nums[i]`, we compute:

- `max_ending` = maximum product of a subarray ending at index `i`
- `min_ending` = minimum product of a subarray ending at index `i`

For each new number `num = nums[i]`, there are three possibilities:
1. Start a new subarray at `i`: product = `num`
2. Extend the previous maximum subarray: product = `num * prev_max`
3. Extend the previous minimum subarray: product = `num * prev_min` (useful when `num` is negative)

Then:
- `max_ending = max(num, num * prev_max, num * prev_min)`
- `min_ending = min(num, num * prev_max, num * prev_min)`

We track `max_so_far` as the maximum `max_ending` seen across all positions.

### Why Track Both Max and Min?

Consider `nums = [2, 3, -2, 4]`:
- At index 2 (`-2`), the previous min is `6` (from `2*3`). Multiplying `-2 * 6 = -12` gives the new min.
- If we later hit another negative, that `-12` could become a large positive.

Without tracking the minimum, we would miss cases where two negatives multiply to a positive.

### Complexity

- **Time**: O(n) — single pass through the array
- **Space**: O(1) — only a few integer variables

### Example Walkthrough

For `nums = [2, 3, -2, 4]`:

| i | nums[i] | max_ending | min_ending | max_so_far |
|---|---------|------------|------------|------------|
| 0 | 2 | 2 | 2 | 2 |
| 1 | 3 | max(3, 6, 6) = 6 | min(3, 6, 6) = 3 | 6 |
| 2 | -2 | max(-2, -12, -6) = -2 | min(-2, -12, -6) = -12 | 6 |
| 3 | 4 | max(4, -8, -48) = 4 | min(4, -8, -48) = -48 | 6 |

**Result: 6** (subarray `[2, 3]`)
