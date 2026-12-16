# Red-Black Tree Dictionary

A C++17 ordered dictionary backed by a left-leaning red-black tree, not a wrapper around the standard library map. It rebalances during insertion and deletion with rotations and recoloring. Nodes own their children with unique pointers. Lookups and mutations take O(log n); collecting an ordered snapshot takes O(n).

Build with a C++17 compiler and make. Try both modes:

~~~sh
make
printf 'Blue slug blue\n' | ./words
printf 'Blue slug blue\n' | ./words --unique
make test
~~~

The test checks the red-black properties after every one of 16,000 seeded random operations and compares the sorted results with std::map. It also walks in reverse, checks independent copies, and removes 4,000 keys in sorted order.

The point was to make balancing mistakes obvious: the invariant tests check the tree after each update, not just the final output. This standalone version uses its own interface and test cases.
