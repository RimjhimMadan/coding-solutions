# Reverse Integer

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given a signed 32-bit integer `x`, return `x` *with its digits reversed*. If reversing `x` causes the value to go outside the signed 32-bit integer range `[-231, 231 - 1]`, then return `0`.

 **Assume the environment does not allow you to store 64-bit integers (signed or unsigned).** 

 

Original
Python3
 **Example 1:** 

```
Input: x = 123
Output: 321

```

 **Example 2:** 

```
Input: x = -123
Output: -321

```

 **Example 3:** 

```
Input: x = 120
Output: 21

```

 

 **Constraints:** 

- `-231 <= x <= 231 - 1`

## Solution

**Language:** Python  
**Runtime:** 1 ms (beats 64.22%)  
**Memory:** 19.2 MB (beats 61.37%)  
**Submitted:** 2026-12-22T20:18:50.894Z  

```py
class Solution:
    def reverse(self, x: int) -> int:
        sign = -1 if x < 0 else 1
        x = abs(x)
        rev = 0
        INT_MAX = 2147483647

        while x > 0:
            digit = x % 10

            if rev > (INT_MAX - digit) // 10:
                return 0

            rev = rev * 10 + digit
            x //= 10

        return sign * rev
```

---

[View on LeetCode](https://leetcode.com/problems/reverse-integer/)