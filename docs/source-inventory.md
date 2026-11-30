# Source inventory

This inventory distinguishes recovered academic work from newly generated practice material. It is intentionally kept separate from the private extraction records and original assessment documents, which are not part of the public repository.

## Summary

| Category | C programs | Publication status |
| --- | ---: | --- |
| Recovered academic implementations | 19 | Included with original algorithm retained and formatting/documentation repairs |
| AI-assisted practice implementations | 18 | Included with explicit provenance; not claimed as independently completed academic work |
| C++ implementations | 0 | Review-only variants excluded |
| Empty or duplicate sources | 0 | Excluded from the public tree |
| **Total public C programs** | **37** | Independently compilable |

## Recovered academic implementations

These programs were recovered from the supplied academic archive. Repairs were limited to extraction damage, formatting, filenames, and concise documentation unless a limitation is explicitly recorded.

| Source file | Recovered source group |
| --- | --- |
| [`01-arrays/array_operations.c`](../01-arrays/array_operations.c) | Assessment 1 |
| [`03-linked-lists/circular_doubly_linked_list.c`](../03-linked-lists/circular_doubly_linked_list.c) | Assessment 2 |
| [`03-linked-lists/circular_singly_linked_list.c`](../03-linked-lists/circular_singly_linked_list.c) | Assessment 2; original heading was incorrect |
| [`03-linked-lists/singly_linked_list.c`](../03-linked-lists/singly_linked_list.c) | Assessment 2 |
| [`04-stacks/array_stack.c`](../04-stacks/array_stack.c) | Assessment 1 |
| [`04-stacks/infix_to_postfix.c`](../04-stacks/infix_to_postfix.c) | Assessment 1 |
| [`04-stacks/postfix_evaluation.c`](../04-stacks/postfix_evaluation.c) | Assessment 1 |
| [`05-queues/circular_deque.c`](../05-queues/circular_deque.c) | Assessment 1 |
| [`05-queues/circular_queue.c`](../05-queues/circular_queue.c) | Assessment 1 |
| [`05-queues/linear_queue.c`](../05-queues/linear_queue.c) | Assessment 1 |
| [`09-trees/avl_tree.c`](../09-trees/avl_tree.c) | Assessment 2 |
| [`09-trees/binary_search_tree.c`](../09-trees/binary_search_tree.c) | Assessment 2 |
| [`10-graphs/bfs_dfs.c`](../10-graphs/bfs_dfs.c) | Assessment 2 |
| [`10-graphs/dijkstra.c`](../10-graphs/dijkstra.c) | Assessment 2 |
| [`10-graphs/prim_mst.c`](../10-graphs/prim_mst.c) | Assessment 2 |
| [`10-graphs/unweighted_shortest_path.c`](../10-graphs/unweighted_shortest_path.c) | Assessment 2 |
| [`13-dynamic-programming/travelling_salesman.c`](../13-dynamic-programming/travelling_salesman.c) | Assessment 3 |
| [`14-backtracking/n_queens.c`](../14-backtracking/n_queens.c) | Assessment 3 |
| [`15-branch-and-bound/job_assignment.c`](../15-branch-and-bound/job_assignment.c) | Assessment 3 |

## AI-assisted practice implementations

These programs were created in C for repository completeness after confirmation that the original C sources were unavailable. They are learning and revision exercises, not representations of independently completed assessment work.

| Source file | Practice topic |
| --- | --- |
| [`01-arrays/two_dimensional_array_operations.c`](../01-arrays/two_dimensional_array_operations.c) | Two-dimensional arrays |
| [`02-pointers/pointer_operations.c`](../02-pointers/pointer_operations.c) | Pointer operations |
| [`03-linked-lists/non_circular_doubly_linked_list.c`](../03-linked-lists/non_circular_doubly_linked_list.c) | Non-circular doubly linked list |
| [`03-linked-lists/polynomial_addition.c`](../03-linked-lists/polynomial_addition.c) | Polynomial addition |
| [`03-linked-lists/polynomial_multiplication.c`](../03-linked-lists/polynomial_multiplication.c) | Polynomial multiplication |
| [`04-stacks/balanced_parentheses.c`](../04-stacks/balanced_parentheses.c) | Balanced parentheses |
| [`05-queues/priority_queue.c`](../05-queues/priority_queue.c) | Priority queue |
| [`06-recursion/tower_of_hanoi.c`](../06-recursion/tower_of_hanoi.c) | Tower of Hanoi |
| [`08-sorting/quick_sort.c`](../08-sorting/quick_sort.c) | Quick sort |
| [`08-sorting/merge_sort.c`](../08-sorting/merge_sort.c) | Merge sort |
| [`08-sorting/heap_sort.c`](../08-sorting/heap_sort.c) | Heap sort |
| [`09-trees/expression_tree.c`](../09-trees/expression_tree.c) | Expression tree |
| [`09-trees/kth_minimum_maximum_bst.c`](../09-trees/kth_minimum_maximum_bst.c) | Kth minimum and maximum in a BST |
| [`12-greedy-algorithms/huffman_coding.c`](../12-greedy-algorithms/huffman_coding.c) | Huffman coding |
| [`13-dynamic-programming/matrix_chain_multiplication.c`](../13-dynamic-programming/matrix_chain_multiplication.c) | Matrix chain multiplication |
| [`13-dynamic-programming/longest_common_subsequence.c`](../13-dynamic-programming/longest_common_subsequence.c) | Longest common subsequence |
| [`13-dynamic-programming/knapsack_01.c`](../13-dynamic-programming/knapsack_01.c) | 0/1 knapsack |
| [`15-branch-and-bound/subset_sum.c`](../15-branch-and-bound/subset_sum.c) | Subset sum using branch and bound |

## Excluded material

- The zero-byte `array_traversal.c` placeholder previously tracked on GitHub.
- Empty standalone `.c` files from the source archive.
- Alternate C implementations that duplicate the selected assessment programs.
- Review-only C++ versions of algorithms now represented by clearly labeled C practice programs.
- Original DOCX, PDF, PPTX, ZIP, textbook, syllabus, screenshot, and operating-systems materials.
- Compiled executables, temporary files, IDE metadata, and local test artifacts.

## Case-study provenance

[`case-studies/flash-sale-queue-sharding/`](../case-studies/flash-sale-queue-sharding/) is a sanitized conceptual rewrite of the supplied flash-sale case-study material. The architecture was revised to distinguish scaling from correctness: sharded queues provide parallelism, while idempotent processing and an atomic conditional reservation prevent duplicate effects and overselling. The original presentation, generated imagery, personal identifiers, and registration information remain excluded.
