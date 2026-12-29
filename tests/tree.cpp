#include "AVLTree.h"

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

using IntTree = avl::Tree<int>;

template <typename Error, typename Function>
void expectThrow(Function op)
{
    try
    {
        op();
    }
    catch (const Error &)
    {
        return;
    }
    throw std::runtime_error("Expected a tree exception");
}

void checkTree(IntTree &tree, const std::set<int> &keys)
{
    const IntTree &view = tree;
    assert(view.isEmpty() == keys.empty());
    assert(view.size() == static_cast<int>(keys.size()));
    if (keys.empty())
    {
        expectThrow<IntTree::NoSuchElementException>([&] { view.getMin(); });
        expectThrow<IntTree::NoSuchElementException>([&] { view.getMax(); });
    }
    else
    {
        assert(view.getMin() == *keys.begin());
        assert(view.getMax() == *keys.rbegin());
    }

    std::vector<int> ordered, reversed;
    tree.in_order_traversal([&](int value) { ordered.push_back(value); });
    tree.reverse_in_order_traversal([&](int value) { reversed.push_back(value); });
    assert(ordered == std::vector<int>(keys.begin(), keys.end()));
    assert(reversed == std::vector<int>(keys.rbegin(), keys.rend()));
}

avl::Comparison descending(const int &a, const int &b)
{
    return avl::AVLTree_CompareUsingOperators(b, a);
}

int main()
{
    IntTree tree;
    const IntTree &view = tree;
    std::set<int> keys;
    checkTree(tree, keys);
    std::mt19937 rng(42);
    for (int i = 0; i < 5000; ++i)
    {
        const int key = rng() % 128;
        if (rng() % 2)
        {
            if (keys.insert(key).second)
                tree.insert(key);
            else
                expectThrow<IntTree::ElementAlreadyExistsException>([&] { tree.insert(key); });
        }
        else if (keys.erase(key))
            tree.remove(key);
        else
            expectThrow<IntTree::NoSuchElementException>([&] { tree.remove(key); });

        if (keys.count(key))
            assert(view.find(key) == key);
        else
            expectThrow<IntTree::NoSuchElementException>([&] { view.find(key); });
        checkTree(tree, keys);
    }
    tree.clear();
    checkTree(tree, {});
    tree.insert(42);
    checkTree(tree, {42});
    tree.remove(42);
    checkTree(tree, {});

    avl::Tree<int, descending> other;
    for (int k : {4, 2, 7, 9, 5})
        other.insert(k);
    assert(other.find(2) == 2);
    assert(other.getMin() == 9 && other.getMax() == 2);
    std::cout << "Passed 5,000 operations against std::set, clear/reuse and custom ordering.\n";
}
