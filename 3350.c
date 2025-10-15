/*
Given an array nums of n integers, your task is to find the maximum value of k
for which there exist two adjacent subarrays of length k each, such that both subarrays are strictly increasing.
Specifically, check if there are two subarrays of length k starting at indices a and b (a < b), where:

Both subarrays nums[a..a + k - 1] and nums[b..b + k - 1] are strictly increasing.
The subarrays must be adjacent, meaning b = a + k.
Return the maximum possible value of k.

A subarray is a contiguous non-empty sequence of elements within an array.
*/

int maxIncreasingSubarrays(int* nums, int numsSize)
{
    // array f: length substrings at i
    int f[numsSize];
    f[0] = 1;
    for (int i = 1; i < numsSize; ++i)
        if (nums[i - 1] < nums[i])
            f[i] = f[i - 1] + 1; // it continues
        else
            f[i] = 1; // start of new substring with length of 1

    // array g: lenght of substring at i from n -> 0
    int g[numsSize];
    g[numsSize - 1] = 1;
    for (int i = numsSize - 2; i >= 0; --i)
        if (nums[i + 1] > nums[i])
            g[i] = g[i + 1] + 1;
        else
            g[i] = 1;

    int max = 0;
    for (int i = 1; i < numsSize; ++i)
    {
        // find min(f[i - 1], g[i]), as we search for adjacted substrings
        int min = f[i - 1] < g[i] ? f[i - 1] : g[i];

        if (max < min)
            max = min;
    }

    // result is max min:
    return max;
}
