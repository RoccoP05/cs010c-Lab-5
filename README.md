# Lab 5 — Binary Search Tree & Binary Tree Traversals

Two related exercises:

- `bst.h` / `bst.cc` — a templated `BST<K>` (binary search tree) supporting `Contains`, `Min`/`Max`, `Insert`, `Remove`, in-order `Print`, lowest common ancestor (`LCA`), and a validity check (`CheckBST`).
- `bt.h` / `bt.cc` — a templated `BinaryTree<T>` with iterative (non-recursive) preorder (`PreorderItr`) and level-order (`LevelItr`) traversals using an explicit stack/queue.

## Build & run

No Makefile; compile each tester directly:

```
g++ -std=c++17 -Wall -Wextra bst.cc -o bst_out
./bst_out

g++ -std=c++17 -Wall -Wextra bt.cc -o bt_out
./bt_out
```
