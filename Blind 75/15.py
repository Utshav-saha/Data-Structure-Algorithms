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

            while left < right:

                b,c = nums[left], nums[right]

                current = a+b+c

                if current < 0:
                    left +=1

                elif current > 0:
                    right -= 1

                else:
                    result.append([a,b,c])

                    left += 1
                    right -= 1

                    while left < right and nums[left] == nums[left-1]:
                        left += 1

        return result


