# Maximum Profit from Valid Topological Order in DAG

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

You are given a **Directed Acyclic Graph (DAG)** with `n` nodes labeled from `0` to `n - 1`, represented by a 2D array `edges`, where `edges[i] = [ui, vi]` indicates a directed edge from node `ui` to `vi`. Each node has an associated **score** given in an array `score`, where `score[i]` represents the score of node `i`.

You must process the nodes in a **valid topological order**. Each node is assigned a **1-based position** in the processing order.

The **profit** is calculated by summing up the product of each node's score and its position in the ordering.

Return the **maximum** possible profit achievable with an optimal topological order.

A **topological order** of a DAG is a linear ordering of its nodes such that for every directed edge `u → v`, node `u` comes before `v` in the ordering.

 

Original
C++
 **Example 1:** 

 **Input:** n = 2, edges = [[0,1]], score = [2,3]

 **Output:** 8

 **Explanation:** 

Node 1 depends on node 0, so a valid order is `[0, 1]`.

Node	Processing Order	Score	Multiplier	Profit Calculation
0	1st	2	1	2 × 1 = 2
1	2nd	3	2	3 × 2 = 6

The maximum total profit achievable over all valid topological orders is `2 + 6 = 8`.

 **Example 2:** 

 **Input:** n = 3, edges = [[0,1],[0,2]], score = [1,6,3]

 **Output:** 25

 **Explanation:** 

Nodes 1 and 2 depend on node 0, so the most optimal valid order is `[0, 2, 1]`.

Node	Processing Order	Score	Multiplier	Profit Calculation
0	1st	1	1	1 × 1 = 1
2	2nd	3	2	3 × 2 = 6
1	3rd	6	3	6 × 3 = 18

The maximum total profit achievable over all valid topological orders is `1 + 6 + 18 = 25`.

 

 **Constraints:** 

- `1 <= n == score.length <= 22`
- `1 <= score[i] <= 105`
- `0 <= edges.length <= n * (n - 1) / 2`
- `edges[i] == [ui, vi]` denotes a directed edge from `ui` to `vi`.
- `0 <= ui, vi < n`
- `ui != vi`
- The input graph is **guaranteed** to be a **DAG**.
- There are no duplicate edges.

## Solution

**Language:** C++  
**Runtime:** 14 ms (beats 100.00%)  
**Memory:** 61.2 MB (beats 94.51%)  
**Submitted:** 2026-12-29T17:40:05.399Z  

```cpp
constexpr int V=22, E=V*(V-1)/2;
using int2=pair<int, int>;
using u8=uint8_t;
int2 sId[V]; 
u8 P[V]; // j->sorted places 0 ... n-1
unsigned adj[V];// adjacency masks 
u8 deg[V];
unsigned deg0;// mask for v with deg 0

int dp[1<<V];
class Solution {
public:
    inline static void reset(int n){
        deg0=(1<<n)-1;
        memset(adj, 0, sizeof(unsigned)*n);
        memset(deg, 0, sizeof(u8)*n);
        memset(dp, -1, sizeof(int)* (1<<n));
    }

    static int f(unsigned mask, unsigned curDeg0, int pos){
        if (!curDeg0) return 0;
        if (dp[mask]!=-1) return dp[mask];
        int best=0;
        for(unsigned rem=curDeg0 ; rem; rem&=(rem-1)){
            const u8 u=__builtin_ctz(rem);
            unsigned nxtDeg0=curDeg0^(1<<u);
            for (auto m=adj[u]; m; m&=(m-1)){
                const u8 v=__builtin_ctz(m);
                if (--deg[v]==0) nxtDeg0|=(1<<v);
            }
            best=max(best, pos*sId[u].first+f(mask|(1<<u), nxtDeg0, pos+1));
            // backtracking
            for (auto m=adj[u]; m; m&=(m-1)) {
                const u8 v=__builtin_ctz(m);
                deg[v]++;
            }
        }
        return dp[mask]=best;
    }
    static int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        reset(n);
        
        for(int i=0; i<n; i++)
            sId[i]={score[i], i};
        sort(sId, sId+n);
        for(int i=0; i<n; i++){
            const u8 j=sId[i].second;
            P[j]=i;
        }
        bool ez=1;
        for(auto& e : edges){
            const int Pu=P[e[0]], Pv=P[e[1]];
            ez &= (Pu<Pv); // Greedy can not apply for Pu>Pv
            adj[Pu]|=(1<<Pv);
            deg[Pv]++;
            deg0&=~(1<<Pv); //  remove Pv from deg0
        }
        if (ez){// Greedy can apply for this case
            int sum=0;
            for(int i=0; i<n; i++) sum+=(i+1)*sId[i].first;
            return sum;
        }
        
        return f(0, deg0, 1);
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/)