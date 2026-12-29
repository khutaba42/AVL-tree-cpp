# AVL tree in C++11

A header-only ordered set that keeps its height logarithmic as keys are inserted and removed. Each update records its search path on a stack and walks back up the tree, rotating unbalanced subtrees. The tree caches its smallest and largest nodes.

[Tree and rotations](AVLTree.h) · [Custom comparator example](example.cpp) · [Tests](tests/tree.cpp)

## Try it

Keep `AVLTree.h`, `AVLUtility.h` and `Stack.h` together. Save the following as `demo.cpp` beside them.

```cpp
#include "AVLTree.h"
#include <iostream>

int main()
{
    avl::Tree<int> keys;
    for (int n : {30, 10, 20, 40})
        keys.insert(n);
    keys.remove(30);

    keys.in_order_traversal([](int n) { std::cout << n << ' '; });
    std::cout << '\n' << keys.find(20) << '\n';
}
```

```sh
c++ -std=c++11 demo.cpp -o demo
./demo
```

```text
10 20 40
20
```

Inserting 20 triggers a left-right rotation. The node containing 20 becomes the root, with 10 on its left and 30 on its right.

## Operations

| Method | Time | Behavior |
| --- | --- | --- |
| `insert(key)` | O(log n) | Throws `ElementAlreadyExistsException` for a duplicate. |
| `remove(key)`, `find(key)` | O(log n) | Throw `NoSuchElementException` for a missing key. |
| `getMin()`, `getMax()` | O(1) | Return a const reference. An empty tree throws `NoSuchElementException`. |
| `size()`, `isEmpty()` | O(1) | Inspect the number of stored keys. |
| `in_order_traversal(fn)`, `reverse_in_order_traversal(fn)` | O(n) | Visit each key in ascending or descending order. |
| `clear()` | O(n) | Free every node and reset the tree. |

The two exception classes are nested in the tree type, for example `avl::Tree<int>::NoSuchElementException`. Pass trees by reference. The tree owns its nodes and does not implement a deep copy. Do not change the ordering of keys inside a traversal callback.

The default comparator uses `<` and `>`. To define another order, supply a function that takes two const references and returns `avl::Comparison::less`, `equal` or `greater`. The [alphabet example](example.cpp) demonstrates the signature.

## Run the checks

```sh
c++ -std=c++11 -I. tests/tree.cpp -o tree-tests
./tree-tests
c++ -std=c++11 example.cpp -o example
./example | diff - example.exe.output
```

The test runs 5,000 deterministic insert and remove attempts against `std::set`, comparing lookups, size, extrema and both traversals. It also checks exceptions, reuse after clearing and a descending comparator. Keep assertions enabled when running it.
