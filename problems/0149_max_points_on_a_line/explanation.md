# Max Points on a Line — Explanation

## Approach: Slope Grouping per Point

For every point `i`, treat it as the anchor. Every other point `j` defines a line through `i` characterized by the slope `(yj - yi) / (xj - xi)`. Points that share the same slope with `i` lie on the same straight line through `i`. The answer for anchor `i` is:

`1 (the anchor itself) + duplicates + max number of other points sharing one slope`

We do this for every anchor and take the maximum.

### Key details

- **Slope as a reduced fraction:** Represent slope as the pair `(dy, dx)` reduced by `gcd(|dy|, |dx|)`, with sign normalized so `dx > 0`. This avoids floating-point inaccuracies.
- **Vertical lines:** `dx == 0` — normalize to the key `(1, 0)` and count separately.
- **Duplicate points:** `dx == 0 && dy == 0` — count them as duplicates since they lie on every line through the anchor.

### Algorithm

1. If `points.length <= 2`, return `points.length`.
2. For each anchor `i`:
   - Initialize `duplicates = 1` (the anchor itself) and `vertical = 0`.
   - For every other point `j`, compute `dx = xj - xi`, `dy = yj - yi`:
     - If both zero → increment `duplicates`.
     - If `dx == 0` → increment `vertical`.
     - Otherwise → store the reduced slope `(dy, dx)`.
   - Sort all stored slopes and find the longest run of identical slopes.
   - `candidate = max(longest run, vertical) + duplicates`.
   - Update global maximum.
3. Return the global maximum.

### Complexity

- **Time:** O(n² log n) — for each of the `n` anchors we sort up to `n-1` slopes.
- **Space:** O(n) — temporary slope array per anchor.
