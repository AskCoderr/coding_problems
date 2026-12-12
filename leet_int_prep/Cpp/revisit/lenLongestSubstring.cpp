#include <string>
#include <unordered_set>

using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        if (s.size() == 0) {
            return 0;
        } else if (s.size() == 1) {
            return 1;
        }

        int left = 0, right = 1;
        unordered_set<int> data = {s[0]};
        int max_size = 0;

        while (right != size(s)) {
            if (!data.contains(s[right])) {
                data.insert(s[right]);
                right++;
            } else {
                max_size = (right-left) > max_size ? (right-left) : max_size;
                while (true) {
                    if (s[left] == s[right]) {
                        data.erase(s[left]);
                        left++;
                        break;
                    }
                    data.erase(s[left]);
                    left++;
                }
            }
        }
        max_size = (right-left) > max_size ? (right-left) : max_size;
        return max_size;
    }
};

/*
IDEA

left pointer at 0 right pointer at 1, and add s[0] in set as well
every iteration if repeating characters dont arrive right pointer + 1
    and add to set
if they do arrive remove from set until that char gone
    and adjust left pointer
always record the max size achieved so far
if right pointer at end, then return max_size


PSEUDOCODE

left_pointer = 0, right_pointer = 1
set = {s[0]}
max_size = 0

while right_pointer != size(s):
    if s[right_pointer] not in set:
        add s[right_pointer] to set
        right_pointer++
    else:
        if right-left > max_size:
            max_size = right_pointer-left_pointer
        while true:
            if s[left_pointer] == s[right_pointer]:
                data.remove(s[left_pointer])
                left_pointer++
                break
            data.remove(s[left_pointer])
            left_pointer++
*/