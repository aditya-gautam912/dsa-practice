/*
 * Max Points on a Line (LeetCode #149, Medium)
 *
 * For each point i, compute the slope from i to every other point j.
 * Points sharing the same slope with i lie on the same line through i.
 * Use a reduced fraction (dy/dx) as the slope key so vertical lines
 * (dx == 0) and duplicate points are handled correctly. Sort the slope
 * keys and count the longest run of equal slopes; add duplicates back.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    long dy;
    long dx;
} Slope;

static long gcd_long(long a, long b)
{
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;
    while (b)
    {
        long t = a % b;
        a = b;
        b = t;
    }
    return a == 0 ? 1 : a;
}

static int slope_cmp(const void *a, const void *b)
{
    const Slope *sa = (const Slope *)a;
    const Slope *sb = (const Slope *)b;
    if (sa->dy != sb->dy)
        return sa->dy < sb->dy ? -1 : 1;
    if (sa->dx != sb->dx)
        return sa->dx < sb->dx ? -1 : 1;
    return 0;
}

static Slope make_slope(long dy, long dx)
{
    if (dx == 0)
    {
        /* vertical line: normalize to (1, 0) */
        return (Slope){1, 0};
    }
    if (dy == 0)
    {
        return (Slope){0, 1};
    }

    long g = gcd_long(dy, dx);
    dy /= g;
    dx /= g;

    /* normalize sign so dx > 0 */
    if (dx < 0)
    {
        dy = -dy;
        dx = -dx;
    }
    return (Slope){dy, dx};
}

int maxPoints(int **points, int pointsSize, int *pointsColSize)
{
    (void)pointsColSize;

    if (pointsSize <= 2)
        return pointsSize;

    int maxPts = 0;

    for (int i = 0; i < pointsSize; i++)
    {
        int duplicates = 1; /* count point i itself */
        int vertical = 0;
        int slopeCount = 0;
        Slope *slopes = (Slope *)malloc((size_t)(pointsSize - 1) * sizeof(Slope));

        for (int j = 0; j < pointsSize; j++)
        {
            if (i == j)
                continue;

            long dx = (long)points[j][0] - (long)points[i][0];
            long dy = (long)points[j][1] - (long)points[i][1];

            if (dx == 0 && dy == 0)
            {
                duplicates++;
            }
            else if (dx == 0)
            {
                vertical++;
            }
            else
            {
                slopes[slopeCount++] = make_slope(dy, dx);
            }
        }

        qsort(slopes, (size_t)slopeCount, sizeof(Slope), slope_cmp);

        int bestSlopeRun = vertical;
        int run = 1;
        for (int k = 1; k < slopeCount; k++)
        {
            if (slope_cmp(&slopes[k - 1], &slopes[k]) == 0)
            {
                run++;
            }
            else
            {
                if (run > bestSlopeRun)
                    bestSlopeRun = run;
                run = 1;
            }
        }
        if (slopeCount > 0 && run > bestSlopeRun)
            bestSlopeRun = run;

        int total = bestSlopeRun + duplicates;
        if (total > maxPts)
            maxPts = total;

        free(slopes);
    }

    return maxPts;
}

static void print_points(int **pts, int n)
{
    printf("[");
    for (int i = 0; i < n; i++)
    {
        printf("[%d,%d]", pts[i][0], pts[i][1]);
        if (i + 1 < n)
            printf(",");
    }
    printf("]");
}

int main(void)
{
    /* Example 1 */
    int p1_data[3][2] = {{1, 1}, {2, 2}, {3, 3}};
    int *p1[3] = {p1_data[0], p1_data[1], p1_data[2]};
    int c1 = maxPoints(p1, 3, NULL);
    printf("Example 1: ");
    print_points(p1, 3);
    printf(" -> %d (expected 3)\n", c1);

    /* Example 2 */
    int p2_data[6][2] = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
    int *p2[6] = {p2_data[0], p2_data[1], p2_data[2], p2_data[3], p2_data[4],
                  p2_data[5]};
    int c2 = maxPoints(p2, 6, NULL);
    printf("Example 2: ");
    print_points(p2, 6);
    printf(" -> %d (expected 4)\n", c2);

    return 0;
}
