class Solution(object):
    def threeSum(self, nums):
        """
        :type nums: List[int]
        :rtype: List[List[int]]
        """

        result = []
        nums.sort()

        for i, a in enumerate(nums):
            if a > 0:
                break

            if i>0 and a == nums[i-1]:
                continue

            left = i+1
            right = len(nums) - 1

            while left < right


