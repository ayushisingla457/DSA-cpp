
## 1. Array Basics & Memory (Array-1)

* **What it is:** A fixed-size list holding elements of the **same data type** (`int`, `char`, `float`).
* **0-based indexing:** `int arr[5]` has 5 slots numbered `0` to `4` (so `arr[4]` is the **5th** element, and `arr[1]` is the **2nd**).
* **Declaration traps:**
* `int a[25];` ✅ | `int a(25);` ❌ (wrong brackets)
* `int c[] = {0, 1, 2};` ✅ | `int c = {0, 1, 2};` ❌ (missing `[]`)
* You don't have to initialize an array when declaring it, but uninitialized local arrays hold **garbage values**.
* *(Small C++ note: `int b[size]` with a variable `size` works in GCC extensions, but standard C++ prefers `vector<int> b(size)`.)*


* **Out-of-bounds warning:** `int arr[5]; arr[8] = 2;` usually won't stop you at compile time—it silently **overwrites nearby memory** or crashes. Know the difference: in `int num[5]`, `5` is **size**; in `num[5] = 11`, `5` is an **index** (invalid!).
* **Finding length:** `int n = sizeof(arr) / sizeof(arr[0]);` (total bytes ÷ bytes of 1 element). Only works in the scope where `arr` was declared—not inside functions.
* **Contiguous memory:** Elements sit right next to each other in RAM. Each `int` uses **4 bytes**, so addresses jump by `+4` in hex (e.g., `...3d4 → ...3d8 → ...3dc → ...3e0`).
* **Core beginner patterns:**
* **Input/Output:** Loop `for (int i = 0; i < n; i++)` (starting at `1` or using `<= n` causes bugs).
* **Sum / Count / Filter:** Always initialize `sum = 0`, `count = 0` before looping.
* **Linear Search:** Check every element against `x`.
* **Max:** Start with `arr[0]` or `INT_MIN`; update when `arr[i] > max`.
* **Second Max (`smax`):** Pass 1 finds `max`; Pass 2 checks `arr[i] != max && arr[i] > smax`.
* **Swap:** Use a `temp` variable (or built-in `swap(a, b)`).

---

## 2. Functions, Pointers & Vectors (Array-2)

### Arrays with Functions & Pointers

* **Passing an array to a function:** What actually gets passed is the **address of the first element (`&arr[0]`)**—NOT a copy of the array. Changing `b[0] = 100` inside a function **changes the original array** in `main()`.
* **Valid vs. invalid pointers:**
* `int* ptr = arr;` ✅ (points to `arr[0]`)
* `int* ptr = &arr[0];` ✅
* `int* ptr = &arr;` ❌ (type mismatch—`&arr` points to the *whole array*, not 1 `int`)
* `int* ptr = arr[0];` ❌ (`arr[0]` is a value, not an address)
* For a normal variable `int x = 4`: `int* ptr = &x;` ✅ | `int* ptr = x;` ❌


* **Pointer traversal:** Print `*ptr` and move forward with `ptr++` (steps by `+4` bytes for `int`). Reset `ptr = arr` if you loop again!

### Vectors (`std::vector`)

* **Why use it:** Dynamic array—fixes the rigid fixed-size limit of normal arrays.
* **Common operations:** `push_back`, `pop_back`, `size`, `capacity`, `at`, `sort`.
* **`size` vs `capacity`:** `size` = items currently stored; `capacity` = total allocated slots (doubles automatically when full).
* **Indexing trap:** If you declare `vector<int> v;` (empty), **never write `v[1] = 1;`**—it doesn't grow the vector. Either use `v.push_back(1)` or pre-allocate slots first with `vector<int> v(n)`.
* **Huge difference from arrays:** **Vectors are passed by VALUE by default** (creates a full copy every time). Always add `&` to modify the original or avoid wasting memory:
`void fun(vector<int>& v)`

### Array-2 Problem Patterns

* **Last occurrence of `x`:** Keep `idx = -1`, loop forward and keep overwriting `idx = i` whenever `v[i] == x` (or loop backward and `break` on the first match).
* **Two Sum / Doublet = `x` (LeetCode 1):** Brute-force pair check: `i` from `0` to `n - 2`, `j` from `i + 1` to `n - 1`, check `v[i] + v[j] == x`.
* **Copy in reverse (`O(n)` space):** Pre-allocate `vector<int> v2(v.size());` and use **`i + j = size - 1`** → `v2[i] = v[size - 1 - i];`.
* **Reverse in-place — Two Pointers (`O(1)` space):**
* Start `i = 0`, `j = v.size() - 1`.
* While `i < j`: swap `v[i]` and `v[j]`, then `i++`, `j--`.
* **Must stop at `i >= j`** (otherwise you swap elements right back to the original order).


* **Rotate array by `k` steps (LeetCode 189):**
1. **Edge case first:** `k = k % n;` (because `k` can be `>= n`; if `k == n`, array doesn't change).
2. `reversePart(0, n - k - 1, v);`
3. `reversePart(n - k, n - 1, v);`
4. `reversePart(0, n - 1, v);`


* *(Runs in `O(n)` time, `O(1)` extra space.)*

## 3. Classic Interview Patterns (Array-3)

| Problem | Pattern | Core Idea | Time / Space |
| --- | --- | --- | --- |
| **Sort 0s & 1s** | Count (2-pass) OR Two Pointers (1-pass) | **2-pass:** count `noz` & `noo`, refill. **1-pass:** `i=0, j=n-1`; skip `0` on left & `1` on right, swap `1` & `0`. | `O(n)` / `O(1)` |
| **Negatives left, Positives right** | Two Pointers | Exact same partition idea as Sort 0s & 1s: move `i` past negatives, `j` past positives, swap mismatches. | `O(n)` / `O(1)` |
| **Sort 0s, 1s, 2s (LC 75)** | **Dutch National Flag** (3 pointers) | `lo=0, mid=0, hi=n-1`. Keep `0`s left of `lo`, `1`s between `lo..mid-1`, `2`s right of `hi`. | `O(n)` / `O(1)` |
| **Merge 2 Sorted Arrays (LC 88)** | 3 Pointers (`i, j, k`) | Extra array: pick smaller from front. **In-place:** start from the **back** (`m-1, n-1, m+n-1`) and place the larger value so nothing gets overwritten. | `O(m+n)` / `O(1)` in-place |
| **Next Permutation (LC 31)** | Pivot + Reverse + Swap | Find rightmost drop (`nums[i] < nums[i+1]`). If none, reverse all. Otherwise reverse suffix after `idx`, then swap `nums[idx]` with the **first element strictly greater than `nums[idx]`** in that suffix. | `O(n)` / `O(1)` |
| **Trapping Rain Water (LC 42)** | `prev` & `next` Greatest Arrays | Water at `i` = `min(prev[i], next[i]) - height[i]` (only when positive). Precompute max on left (`prev`) and max on right (`next`). | `O(n)` / `O(n)` |

