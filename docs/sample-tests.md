# Sample smoke tests

Each example was compiled and executed independently. Expected output fragments were checked; prompts and additional output are omitted below. Inputs are line-separated as shown. These are not exhaustive tests.

## array_operations

Source: `01-arrays/array_operations.c`

Input:
```text
3
3 1 2
3
5
6
```

Expected output contains:
```text
1 2 3
```

## circular_doubly_linked_list

Source: `03-linked-lists/circular_doubly_linked_list.c`

Input:
```text
1
42 1
3
1
4
```

Expected output contains:
```text
42 <->
```

## circular_singly_linked_list

Source: `03-linked-lists/circular_singly_linked_list.c`

Input:
```text
1
42 1
3
4
```

Expected output contains:
```text
42 -> (Head)
```

## singly_linked_list

Source: `03-linked-lists/singly_linked_list.c`

Input:
```text
1
42 1
3
4
```

Expected output contains:
```text
42 -> NULL
```

## array_stack

Source: `04-stacks/array_stack.c`

Input:
```text
5
1
42
3
2
5
```

Expected output contains:
```text
42
```

## infix_to_postfix

Source: `04-stacks/infix_to_postfix.c`

Input:
```text
a+b*c
```

Expected output contains:
```text
abc*+
```

## postfix_evaluation

Source: `04-stacks/postfix_evaluation.c`

Input:
```text
23+
```

Expected output contains:
```text
Result: 5
```

## circular_deque

Source: `05-queues/circular_deque.c`

Input:
```text
5
1
42
2
43
5
6
```

Expected output contains:
```text
42 43
```

## circular_queue

Source: `05-queues/circular_queue.c`

Input:
```text
1
42
3
2
4
```

Expected output contains:
```text
42
```

## linear_queue

Source: `05-queues/linear_queue.c`

Input:
```text
5
1
42
3
2
5
```

Expected output contains:
```text
42
```

## avl_tree

Source: `09-trees/avl_tree.c`

Input:
```text
1
30
1
20
1
10
3
4
```

Expected output contains:
```text
AVL Tree (Preorder): 20 10 30
```

## binary_search_tree

Source: `09-trees/binary_search_tree.c`

Input:
```text
1
5
1
3
4
1
5
```

Expected output contains:
```text
3 5
```

## bfs_dfs

Source: `10-graphs/bfs_dfs.c`

Input:
```text
3
2
0 1
1 2
1
0
2
0
3
```

Expected output contains:
```text
BFS Traversal: 0 1 2
DFS Traversal: 0 1 2
```

## dijkstra

Source: `10-graphs/dijkstra.c`

Input:
```text
3
3
0 1 2
1 2 3
0 2 10
0
```

Expected output contains:
```text
To node 2: 5
```

## prim_mst

Source: `10-graphs/prim_mst.c`

Input:
```text
3
3
0 1 2
1 2 3
0 2 10
```

Expected output contains:
```text
Total Cost of MST: 5
```

## unweighted_shortest_path

Source: `10-graphs/unweighted_shortest_path.c`

Input:
```text
3
2
0 1
1 2
0
```

Expected output contains:
```text
To node 2: 2 edges
```

## travelling_salesman

Source: `13-dynamic-programming/travelling_salesman.c`

Input:
```text
3
0 2 3
2 0 4
3 4 0
```

Expected output contains:
```text
minimum distance is: 9
```

## n_queens

Source: `14-backtracking/n_queens.c`

Input:
```text
4
```

Expected output contains:
```text
Q
```

## job_assignment

Source: `15-branch-and-bound/job_assignment.c`

Input:
```text
2
1 4
3 2
```

Expected output contains:
```text
Minimum cost: 3
```

## AI-assisted practice implementations

The following samples document the newly generated C practice programs. Prompts are omitted from expected-output blocks where they do not affect the result.

### two_dimensional_array_operations

Source: `01-arrays/two_dimensional_array_operations.c`

Input:
```text
2 3
1 2 3
4 5 6
```

Expected output contains:
```text
Transpose:
1 4
2 5
3 6
Row sums: 6 15
Column sums: 5 7 9
```

### pointer_operations

Source: `02-pointers/pointer_operations.c`

Input:
```text
5
1 4 -2 7 3
```

Expected output contains:
```text
Sum: 13
Maximum: 7
Reversed values: 3 7 -2 4 1
```

### non_circular_doubly_linked_list

Source: `03-linked-lists/non_circular_doubly_linked_list.c`

Input:
```text
2
10
2
20
4
5
6
```

Expected output contains:
```text
Forward: 10 <-> 20
Backward: 20 <-> 10
```

### polynomial_addition

Source: `03-linked-lists/polynomial_addition.c`

Input:
```text
3
3 2
2 1
1 0
2
5 2
-2 1
```

Expected output contains:
```text
Sum: 8x^2 + 1
```

### polynomial_multiplication

Source: `03-linked-lists/polynomial_multiplication.c`

Input:
```text
2
1 1
1 0
2
1 1
-1 0
```

Expected output contains:
```text
Product: 1x^2 - 1
```

### balanced_parentheses

Source: `04-stacks/balanced_parentheses.c`

Input:
```text
([a+b]*{c-d})
```

Expected output:
```text
The parentheses are balanced.
```

### priority_queue

Source: `05-queues/priority_queue.c`

Input:
```text
5
1
10 2
1
20 1
1
30 3
4
2
5
```

Expected output contains:
```text
Items in service order (value, priority): (20, 1) (10, 2) (30, 3)
Removed value 20 with priority 1.
```

### tower_of_hanoi

Source: `06-recursion/tower_of_hanoi.c`

Input:
```text
3
```

Expected output contains:
```text
Required moves: 7
Move disk 3 from A to C
```

### quick_sort

Source: `08-sorting/quick_sort.c`

Input:
```text
6
5 -1 3 3 2 0
```

Expected output contains:
```text
Sorted array: -1 0 2 3 3 5
```

### merge_sort

Source: `08-sorting/merge_sort.c`

Input:
```text
6
5 -1 3 3 2 0
```

Expected output contains:
```text
Sorted array: -1 0 2 3 3 5
```

### heap_sort

Source: `08-sorting/heap_sort.c`

Input:
```text
6
5 -1 3 3 2 0
```

Expected output contains:
```text
Sorted array: -1 0 2 3 3 5
```

### expression_tree

Source: `09-trees/expression_tree.c`

Input:
```text
ab+c*
```

Expected output contains:
```text
Infix expression: ((a+b)*c)
Prefix expression: *+abc
```

### kth_minimum_maximum_bst

Source: `09-trees/kth_minimum_maximum_bst.c`

Input:
```text
7
5 3 7 2 4 6 8
2
```

Expected output contains:
```text
2nd minimum: 3
2nd maximum: 7
```

### huffman_coding

Source: `12-greedy-algorithms/huffman_coding.c`

Input:
```text
aaabbc
```

Expected output contains one code each for:
```text
a (frequency 3)
b (frequency 2)
c (frequency 1)
```

Exact bit patterns can differ when nodes have equal frequencies while remaining valid prefix codes.

### matrix_chain_multiplication

Source: `13-dynamic-programming/matrix_chain_multiplication.c`

Input:
```text
4
40 20 30 10 30
```

Expected output contains:
```text
Minimum scalar multiplications: 26000
Optimal order: ((A1 x (A2 x A3)) x A4)
```

### longest_common_subsequence

Source: `13-dynamic-programming/longest_common_subsequence.c`

Input:
```text
AGGTAB
GXTXAYB
```

Expected output contains:
```text
LCS length: 4
Longest common subsequence: GTAB
```

### knapsack_01

Source: `13-dynamic-programming/knapsack_01.c`

Input:
```text
3
50
10 60
20 100
30 120
```

Expected output contains:
```text
Maximum value: 220
Selected item numbers: 3 2
```

### subset_sum

Source: `15-branch-and-bound/subset_sum.c`

Input:
```text
6
3 34 4 12 5 2
9
```

Expected output contains:
```text
Subset found: 5 4
```
