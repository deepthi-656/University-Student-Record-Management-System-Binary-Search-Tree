# Q1. University Student Record Management System: BST vs Hash Table

## 1. Problem and application scenario
A university stores records of (roll number, name, course, marks). The system needs frequent
insertion, deletion and search by roll number (the unique key), and must display all records in
ascending roll-number order (merit lists, attendance sheets).

## 2. How a BST manages the records
Each node holds one student record. Roll numbers in the left subtree are smaller, those in the
right subtree are larger, and duplicates are rejected.

Example (insert 50, 30, 70, 20, 40, 60, 80):

            50
          /    \
        30      70
       /  \    /  \
     20   40  60   80

- Search: compare with the node, go left if smaller, right if larger.
- Insert: search for the key and attach the new node at the NULL position reached.
- Delete: leaf -> remove; one child -> replace by the child; two children -> copy the inorder
  successor (smallest node of the right subtree) and delete that successor.
- Inorder traversal (Left, Root, Right) gives ascending roll numbers: 20 30 40 50 60 70 80.

Pseudocode:

    SEARCH(node, k): if node == NULL or node.roll == k return node
                     if k < node.roll return SEARCH(node.left, k)
                     return SEARCH(node.right, k)
    INSERT(node, rec): if node == NULL return NEW(rec)
                       if rec.roll < node.roll node.left = INSERT(node.left, rec)
                       else if rec.roll > node.roll node.right = INSERT(node.right, rec)
                       return node
    DELETE(node, k): (as described above, recursion on left / right, three cases at the match)
    INORDER(node): if node != NULL: INORDER(left); VISIT(node); INORDER(right)

## 3. How a hash table manages the records
A hash function h(roll) = roll mod m picks a bucket. Collisions are handled by chaining (a linked
list per bucket) or open addressing. Example, m = 10, keys 50, 30, 70, 25, 35:

    [0] -> 50 -> 30 -> 70
    [5] -> 25 -> 35

Search, insert and delete are O(1) on average. Keys are scattered, so sorted display requires
extracting all n records and sorting them: O(n log n).

## 4. Time and space complexity (Big-O)

| Operation | BST best | BST avg | BST worst | Hash best | Hash avg | Hash worst |
|---|---|---|---|---|---|---|
| Search | O(1) | O(log n) | O(n) | O(1) | O(1) | O(n) |
| Insert | O(1) | O(log n) | O(n) | O(1) | O(1) | O(n) |
| Delete | O(1) | O(log n) | O(n) | O(1) | O(1) | O(n) |
| Sorted display | O(n) | O(n) | O(n) | O(n log n) | O(n log n) | O(n log n) |
| Range query | O(log n + k) | O(log n + k) | O(n) | O(n) | O(n) | O(n) |

| Structure | Space | Notes |
|---|---|---|
| BST | O(n) | two pointers per node; recursion stack O(h) |
| Hash table (chaining) | O(n + m) | bucket array plus one pointer per record |

Why the cases arise:
- BST worst case: sequential roll numbers (1, 2, 3, ...) make a skewed tree of height n.
- BST average case: random insertion order gives height about log2 n.
- Hash worst case: every key lands in one bucket (bad hash function or colliding keys).
- Hash average case: keys spread evenly, so each chain has about n/m records.

## 5. Advantages, limitations and suitability

| Aspect | BST | Hash table |
|---|---|---|
| Single-key lookup | O(log n) average | O(1) average (faster) |
| Sorted output | Free via inorder | Needs O(n log n) sort |
| Range / min / max / successor | Efficient | Not supported |
| Worst-case guarantee | O(n), or O(log n) if AVL / Red-Black | O(n) from collisions |
| Resizing | None | Rehashing needed as it fills |
| Depends on hash function | No | Yes |

## 6. Recommendation
Use a Binary Search Tree, ideally self-balancing (AVL or Red-Black):
1. Sorted display is a core requirement: inorder traversal is O(n), hashing needs an O(n log n) sort.
2. Insertion and deletion are O(log n) with no resizing or rehashing.
3. Range queries (for example rolls 2301 to 2350) are supported only by the BST.
4. The skew weakness is removed by balancing, which guarantees O(log n) in every case.
A hash table is better only if the system needs nothing but exact-match lookups.

## 7. Files in this project
- bst_visualizer.c : complete C visualizer (BST + hash table, benchmark, Big-O tables)
- bst.c            : basic BST program
- index.html       : web visualizer
