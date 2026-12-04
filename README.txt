UNIVERSITY STUDENT RECORD MANAGEMENT SYSTEM
BST vs HASH TABLE VISUALIZER

FILES
-----
bst_visualizer.c -> COMPLETE visualizer in C (BST + Hash Table, menu driven)
bst.c            -> Basic C implementation of the BST only
Q1_Report.md     -> Written answer: explanation, comparison, Big-O, recommendation
index.html       -> Optional web version of the visualizer (open in Chrome/Edge)

VISUALIZER
----------
Insert, Search and Delete run on a BST and a Hash Table together.
Buttons: Load sample, Sequential demo (BST worst case), Rebalance BST.
Benchmark compares measured steps for random, sequential and colliding keys.
Big-O time and space tables are at the bottom of the page.

C VISUALIZER (main program)
---------------------------
    gcc bst_visualizer.c -o visualizer
    ./visualizer     (Windows: visualizer.exe)

Menu: insert/search/delete on BST and Hash together, ASCII tree, sorted records,
pre/postorder, hash table view, sample and sequential demos, rebalance,
benchmark (measured steps) and Big-O time/space tables.

BASIC C PROGRAM
---------------
    gcc bst.c -o bst

BIG-O
-----
BST:        Search/Insert/Delete  Best O(1)  Average O(log n)  Worst O(n)   Space O(n)
Hash Table: Search/Insert/Delete  Best O(1)  Average O(1)      Worst O(n)   Space O(n + m)
Sorted display: BST O(n) (inorder)  |  Hash O(n log n) (needs sorting)

RECOMMENDATION
--------------
Use a BST, ideally self-balancing (AVL / Red-Black): sorted display and range
queries are required, and balancing guarantees O(log n) in the worst case.
