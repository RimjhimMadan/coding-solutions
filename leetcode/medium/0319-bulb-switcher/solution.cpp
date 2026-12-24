class Solution:
    def bulbSwitch(self, n: int) -> int:
        bulbs = [False] * (n + 1)

        for r in range(1, n + 1):
            for i in range(r, n + 1, r):
                bulbs[i] = not bulbs[i]

        return sum(bulbs)