# Modern C++ Algorithms Workshop

A workshop from [Modern C++ (5SD818)](https://www.uu.se/en/study/course?query=5SD818) at Uppsala University.

Today we’ll practise refactoring: improving the quality of code without changing its behaviour. Each exercise is based on a problem you’re likely to encounter in game code. Look for what each raw loop does, replace it with a C++ standard library operation that makes its intent clear, and run the existing tests to check that the behaviour hasn’t changed.

## Open in Visual Studio

You can work in [Compiler Explorer](#run-in-compiler-explorer) in your browser without installing anything, or you can work in Visual Studio on Windows. To use Visual Studio, first clone the workshop repository. Cloning makes a copy of the source code on your computer and keeps its Git history.

1. Clone [ulfben/algorithms-workshop](https://github.com/ulfben/algorithms-workshop) using one of these options. For GitHub Desktop or Visual Studio, use the address `https://github.com/ulfben/algorithms-workshop.git`.

   - **Git in PowerShell:** If Git is available in PowerShell, run these commands to clone the workshop into your Windows user folder.

     ```powershell
     cd $HOME
     git clone https://github.com/ulfben/algorithms-workshop.git
     ```

   - **GitHub Desktop:** Open [GitHub Desktop](https://desktop.github.com/) and choose **File → Clone repository → URL**. Paste the address, choose where to save the copy under **Local path**, and click **Clone**.

   - **Visual Studio:** On the start window, choose **Clone a repository**. If Visual Studio is already open, choose **Git → Clone Repository**. Paste the address into **Repository location**, choose where to save the copy under **Path**, and click **Clone**.

   Note where you saved the copy so you can find it in File Explorer. In Visual Studio, choose **File → Open → Folder** and open the folder containing `CMakeLists.txt`.
2. Use the `windows-x64-debug` preset and wait for CMake to finish configuring. The first configure downloads GoogleTest. Use the **Desktop development with C++** workload with CMake tools installed.
3. Select an exercise in the dropdown beside the green Run button. Press **Ctrl+F5** to build and run that exercise’s tests, or **F5** to debug them. Test Explorer’s **Run All** runs the whole workshop.
4. Edit the exercise’s `.cpp` in the `exercises` folder. Once it builds and its tests pass, open **Git Changes**, stage that exercise file, and enter a message that describes the change. Then choose **Commit Staged**.

## How to work

1. Start with **ex01 — Apply an area effect**. Run the tests before you change anything.
2. Read the scenario and the tests. Identify what the loop selects or changes, what it returns, and whether order matters.
3. Refactor one function at a time using the hint. Use the linked cppreference page to check the header, arguments and return value. Name lambda parameters for the things they represent, and capture the values the lambda needs.
4. Rerun the tests. If you have time, consider which inputs the tests cover and whether any edge cases are missing.

Each exercise is a standalone Google Test program with its own `main`. Start with exercises 1-3, which require no lambdas. The next three introduce simple predicates. The remaining exercises build on those skills with captures, comparisons, reductions, output iterators and rearranging sequences.

## Run in Compiler Explorer

[Open exercise 1 in Compiler Explorer](https://compiler-explorer.com/z/cx4Gnc7re).

Press **Ctrl+Enter** to compile and run the code. The Google Test output appears on the right.

To switch exercises, duplicate the browser tab and replace all the code with the contents of the next exercise’s `.cpp` file.

## AI use

<a href="https://0rwx.com/"><picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/0rwx/AI-0-dark.svg">
  <img src="assets/0rwx/AI-0-light.svg" alt="AI:0" width="52" height="52">
</picture></a>
<a href="https://0rwx.com/"><picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/0rwx/AI-R-dark.svg">
  <img src="assets/0rwx/AI-R-light.svg" alt="AI:r" width="52" height="52">
</picture></a>

- **[AI:0](https://0rwx.com/) for the exercise.** Read the loop and tests yourself, write every line of your refactor, and run and interpret the tests. That reading, refactoring, and checking is what you’re practising.
- **[AI:r](https://0rwx.com/) for help.** You can ask AI to explain a C++ concept or standard-library utility, or to help you understand an error or warning. Use the explanation to work out and verify your own change.

**Pro tip.** Compiler Explorer gives you a place to write the refactor without Visual Studio’s AI autocomplete.

The symbols come from the [0rwx framework](https://0rwx.com/). [Original artwork](https://github.com/NamtaoProductions/0rwx.com/tree/main/static)

## Lambdas and reading cppreference

Once you reach exercise 4, you will need to pass a condition to an algorithm. A lambda lets you define that condition where you need it.

```cpp
const auto is_even = [](int value) {
    return value % 2 == 0;
};

is_even(4); // true

const std::vector<int> values{1, 2, 3, 4};
const auto count = std::count_if(values.begin(), values.end(), is_even);
```

Read the lambda as `[captures](parameters) { body }`. The empty brackets mean it does not need any variables from the surrounding scope. Give the lambda a name, call it with an example value, and then pass it to the algorithm.

When a condition needs information from the surrounding function, capture that value explicitly.

```cpp
const int limit = 10;
const auto exceeds_limit = [limit](int value) {
    return value > limit;
};
```

When you follow a cppreference link, work through the declaration of the overload you need.

- Check the header at the top of the page and the parameters in the declaration.
- Read the **Parameters** section. Look for the entry that describes the callable (`p`, `comp` or `op`) and work out what it takes and returns. For example, `std::find_if` accepts a unary predicate, a callable that takes one element and answers true or false. A comparison in `std::sort` takes two elements and answers whether the first should come before the second. A reduction in `std::accumulate` can take the running total and the next element.
- Read **Return value**. `std::find_if` returns an iterator. If no element matches, it returns the end iterator you supplied. Check for that before dereferencing.

See [`std::find_if`](https://en.cppreference.com/cpp/algorithm/find), [`std::sort`](https://en.cppreference.com/cpp/algorithm/sort) and [`std::accumulate`](https://en.cppreference.com/cpp/algorithm/accumulate).

## Exercises

| Exercise | What the code does | Practice |
| --- | --- | --- |
| [1. Apply an area effect](exercises/ex01_apply_damage.cpp) | Change HP and keep it in the legal range. | `clamp` in a range-based loop |
| [2. Shuffle a deck](exercises/ex02_shuffle_deck.cpp) | Shuffle cards with the random engine supplied by the game. | `shuffle`, testing that all cards survive |
| [3. Check for a selected enemy](exercises/ex03_enemy_selected.cpp) | Check for an exact selected ID. | `find`, checking for `end()` |
| [4. Find the first dead enemy](exercises/ex04_find_first_dead.cpp) | Find the first dead enemy in spawn order, if any. | `find_if`, a simple predicate |
| [5. Count poisoned enemies](exercises/ex05_count_poisoned.cpp) | Count active poison flags for a debug HUD. | `count_if` |
| [6. Inspect a map row](exercises/ex06_row_walkable.cpp) | Check if every tile is floor, any tile is lava, or no tile is a wall. | `all_of`, `any_of`, `none_of`, empty input |
| [7. Clean up bullets](exercises/ex07_remove_inactive_bullets.cpp) | Remove spent and off-screen bullets, keeping the order of the survivors. | `erase_if`, a predicate with captures |
| [8. Rank and select targets](exercises/ex08_rank_targets.cpp) | Rank all targets for the menu, or select the closest one for auto-lock. | `sort`, `min_element`, a shared ranking rule |
| [9. Total inventory weight](exercises/ex09_total_weight.cpp) | Sum fractional item weights for the inventory UI. | `accumulate`, the initial value and its type |
| [10. Select enemies and make labels](exercises/ex10_filter_and_label_enemies.cpp) | Copy matching enemy records for the inspector and make names from an existing selection. | `copy_if` and `transform` in separate functions |
| [11. Group nearby enemies](exercises/ex11_partition_near.cpp) | Put nearby enemies first and return the boundary between the groups. | `partition`, an iterator that marks a boundary |
| [12. Collapse repeated collision reports](exercises/ex12_unique_contacts.cpp) | Keep the first sample in each consecutive run for a debug log. | `unique`, equivalence, erasing the unused tail |

## Try passing a view by value

Modern C++ often favours passing small objects by value. A `const&` parameter lets a function read an existing object without copying it. When the function only needs a sequence of elements or characters, you can pass a small **view** by value. The view says where the data starts and how many elements there are. The original data stays where it is and must stay alive while the view is in use.

- If the function takes a `const std::vector<T>&` and just reads the elements, try `std::span<const T>`. The caller can now pass a vector, an array, or a slice of either. Exercise 6 already uses this. [`std::span`](https://en.cppreference.com/cpp/container/span)
- If the function reads text through a `const std::string&` or a pointer and a length, try `std::string_view`. The caller can pass a string, a string literal, or part of a string. [`std::string_view`](https://en.cppreference.com/cpp/string/basic_string_view)

Once your algorithm refactor passes, try changing a parameter and run the same tests. Use `std::span<T>` (non-const T!) if the function needs to change or reorder elements. Keep the vector reference in exercises 7 and 12, where the function changes the vector’s size.
