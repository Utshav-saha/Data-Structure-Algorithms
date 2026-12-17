# 217. Contains Duplicate - Easy

# Using Sorting
class Solution1(object):
    def containsDuplicate(self, nums):
        """
        :type nums: List[int]
        :rtype: bool
        """

        nums.sort()
        for i in range(1, len(nums)):
            if nums[i] == nums[i-1]:
                return True
        
        return False


# Using HashSet
class Solution1(object):
    def containsDuplicate(self, nums):
        """
        :type nums: List[int]
        :rtype: bool
        """

        seen = set()

        for num in nums:
            if num in seen:
                return True

            seen.add(num)

        return False    

        