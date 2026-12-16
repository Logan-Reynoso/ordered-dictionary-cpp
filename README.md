# Ordered Dictionary in C++

A word-count CLI backed by a red-black tree I can check after every update. It counts words or lists them once in sorted order. The comparison tests use std::map as a reference; the dictionary itself doesn't wrap it.

## Try it

Use make and a C++17 compiler.

~~~sh
make
printf 'Blue slug blue\n' | ./words
printf 'Blue slug blue\n' | ./words --unique
make test
~~~

The first command with input prints **blue 2** and **slug 1** on separate lines, with tab-separated counts. The second prints just the two words.

## What I wanted to check

It's easy for a tree to return the right answer once and still be out of balance. The tests check the red-black rules throughout 16,000 seeded operations, compare contents to std::map, and delete 4,000 keys in order. They also cover reverse traversal, copies, and exact CLI output. The tree uses rotations, recoloring, and unique pointers for node ownership. Lookups and updates are O(log n); a full sorted traversal is O(n).
