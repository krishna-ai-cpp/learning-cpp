# C++ · Data Structures & Algorithms

<p align="center"><img src="https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++"> <img src="https://img.shields.io/badge/Data%20Structures-2A7F62?style=flat-square" alt="Data Structures"> <img src="https://img.shields.io/badge/Algorithms-6E56CF?style=flat-square" alt="Algorithms"></p>


**Implementing the fundamentals. Applying them in small, practical programs.**

My C++ practice covers arrays, STL, recursion, backtracking, linked lists, and object-oriented programming. Alongside standard problems, I build my own variations and console applications to understand how the structures behave in a complete program.

`C++` · `STL` · `DSA` · `Object-oriented programming`

[Start here](#start-here) · [Topic index](#topic-index) · [Run locally](#run-locally) · [Portfolio](https://github.com/krishna-ai-cpp)

## Start here

| Implementation | What to explore |
| :--- | :--- |
| [LRU cache](lru_cache.cpp) | A hash map and doubly linked list working together for average O(1) lookup and update |
| [Doubly linked playlist](doubly_linked_playlist.cpp) | Pointer operations applied to a playlist |
| [Productivity Engine](ProductivityEngine.cpp) | Classes, task scoring, linked-list storage, and profile management |
| [Recursion practice](recursion_battle_arena.cpp) | Recursive problem decomposition |

## Topic index

Each source file is kept independently so a reader can focus on one implementation at a time.

| Area | Source files |
| :--- | :--- |
| Arrays, vectors & matrices | [Vector operations](Vector_operations.cpp), [binary conversion](Binary_vector.cpp), [vector & matrix problems](vector_matrix_dsa.cpp), [prime spiral & four-sum](prime_spiral_foursum.cpp) |
| Searching, sorting & recursion | [Subarrays, binary search, subsets & permutations](subarray_bs_subsets_permutation.cpp), [recursion arena](recursion_battle_arena.cpp), [algorithm playground](algo_playground.cpp) |
| Backtracking & mixed algorithms | [Maze, combinations, partitions & sorting](maze_combination_partition_sort.cpp), [knight's tour, inversions & quicksort](knight_inversion_quick_palin_matrix.cpp) |
| Linked lists | [Playlist](doubly_linked_playlist.cpp), [post feed](post_feed_linkedlist.cpp), [flattening](flatten_algorithm.cpp), [reverse in groups](reverse_node_in_k_groups.cpp), [swap pairs](swappairs_algorithm.cpp) |
| Hashing & cache design | [LRU cache](lru_cache.cpp) |
| Strings | [Encrypted palindrome](encrypted_palindrome.cpp) |
| Console applications & OOP | [Productivity Engine](ProductivityEngine.cpp), [task manager](smart_task_manager.cpp), [book recommendation simulator](book_recommendation_simulator.cpp), [student–mentor management](student_mentor_management.cpp), [railway analyzer](railway_analyzer.cpp), [chess game](chess_game.cpp) |

## Run locally

Use a C++17-capable compiler such as GCC. In PowerShell, open your **existing repository folder** and compile one program:

```powershell
g++ -std=c++17 -Wall -Wextra lru_cache.cpp -o lru_cache.exe
.\lru_cache.exe
```

The cache example is designed to print:

```text
Get(1): 10
Get(2): -1
Get(3): 30
Get(1): -1
Get(3): 30
Get(4): 40
```

For an interactive application:

```powershell
g++ -std=c++17 -Wall -Wextra ProductivityEngine.cpp -o productivity.exe
.\productivity.exe
```

Compile files separately: several define their own `main()`. Some algorithm files, including `reverse_node_in_k_groups.cpp` and `swappairs_algorithm.cpp`, are implementation snippets and need a test driver before they can run as executables.

## Design discussion

- **LRU cache:** the map finds nodes; the doubly linked list maintains recency. Lookup and update are average O(1), with O(capacity) stored nodes.
- **Linked lists:** insertion and removal make pointer ownership and empty-list handling explicit.
- **Backtracking:** recursive search makes the choice, constraint, and undo steps visible.
- **Console applications:** classes connect data representation with operations a user can try.

## Current scope

This is a learning collection, with a mixture of runnable programs and focused snippets. It does not yet have a shared build system or automated test suite. Next improvements include boundary-case tests, clearer ownership of allocated nodes, and per-problem complexity notes.

---

**Krishna Agrawal** · [Python & AI/ML work](https://github.com/krishna-ai-cpp/python-ai-lab) · [All repositories](https://github.com/krishna-ai-cpp?tab=repositories)

## Preview

A taste of the collection — LRU cache implementation:

```cpp
#include <iostream>
#include <unordered_map>
using namespace std;

class node{
    public:
    int key;
    int val;
    node* next;
    node* prev;
    node(int k, int v){
        key = k;
        val = v;
        prev = next = NULL;
    }
};
class LRU{
    node* head;
    node* tail;
    int lim;
    unordered_map<int,node*>m;
    void addNode(node* newnode) {
        node* oldnext = head->next;
        head->next = newnode;
        newnode->prev = head;
        newnode->next = oldnext;
        oldnext->prev = newnode;
    }
    void delnode(node* oldnode){
        node* oldprev = oldnode->prev;
        node* oldnext = oldnode->next;
        oldprev->next = oldnext;
        oldnext->prev = oldprev;
    }
    public:
    LRU(int capacity){
        lim = capacity;
        head = new node(-1,-1);
        tail = new node(-1,-1);
        head->next = tail;
        tail->prev = head; 
    }

```

Browse the repo root for all runnable examples (linked lists, recursion, backtracking, OOP console apps).
