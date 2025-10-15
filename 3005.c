/*
  Return the total frequencies of elements in nums such that those elements all have the maximum frequency.
  The frequency of an element is the number of occurrences of that element in the array.
*/

int maxFrequencyElements(int* nums, int numsSize)
{
    size_t freq[101] = { 0 };
    size_t max = 0;
    size_t result = 0;

    for (int i = 0; i < numsSize; ++i)
        if (max < ++freq[nums[i]])
            max = freq[nums[i]];

    for (int i = 1; i <= 100; ++i)
        if (freq[i] == max)
            result += max;

    return result;
}
