#include <vector>

using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        if (size(nums) == 1) {
            if (nums[0] == target) {
                return 0;
            } else {
                return -1;
            }
        }

        int left = 0;
        int right = size(nums) - 1;

        while ((right - left) > 1) {
            if (nums[(right+left) / 2] == target) {
                return (right+left) / 2;
            }

            if (nums[left] < nums[(right+left) / 2]) {
                if (target >= nums[left] && nums[(right+left) / 2] >= target) {
                    right = (right+left) / 2;
                } else {
                    left = (right+left) / 2;
                }
            } else {
                if (target >= nums[(right+left) / 2] && nums[right] >= target) {
                    left = (right+left) / 2;
                } else {
                    right = (right+left) / 2;
                }
            }
        }

        if (right - left == 1) {
            if (nums[left] == target) {
                return left;
            } else if (nums[right] ==  target) {
                return right;
            }
        }

        return -1;
    }
};

/*
IDEA

see if middle element is target, if not 
    split the array in half and figure out which part has the pivot point
    now see if the element fits in the comparable half, if it does not take the other half
repeat process

PSEUDOCODE

left = 0
right = size(nums) - 1

while (right - left > 1) {
    if (nums[right+left // 2] == target) {
        return right+left // 2;
    }
    
    if (nums[left] < nums[left+right//2]) {
        if target lies within the values of this array
            right = left+right//2
        else
            left = left+right//2
    } else {
        likewise 
    }
}

if (right - left == 1) {
    if (nums[left] == target) {
        return left
    } else if (nums[right] ==  target) {
        return right
    }
}

return -1;
*/