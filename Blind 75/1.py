# 1. Two Sum - Easy

class Solution(object):
    def twoSum(self, nums, target):
        """
        :type nums: List[int]
        :type target: int
        :rtype: List[int]
        """
        sorted_idx = sorted([(num, i) for i, num in enumerate(nums)])
        
        left = 0
        right = len(sorted_idx) - 1

        while left < right:
            current = sorted_idx[left][0] + sorted_idx[right][0]
            
            if current == target:
                return [sorted_idx[left][1], sorted_idx[right][1]]
            
            elif current < target:
                left = left + 1

            else:
                right = right - 1


# Using Hash Set
class Solution2(object):
    def twoSum(self, nums, target):
        """
        :type nums: List[int]
        :type target: int
        :rtype: List[int]
        """
        seen = dict()

        for i, num in enumerate(nums):
            partner = target - num

            if partner in seen:
                return[seen[partner], i]

            seen[num] = i

        return []
