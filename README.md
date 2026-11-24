# Reddit Popularity Explorer

COP3530 team project for exploring Reddit submissions and comparing
merge sort and heap sort.

Users will be able to rank posts by score, number of comments, or
posting date and compare the algorithms' execution times.

## Team

- Carlos Reyes: sorting algorithms, correctness tests, and benchmarking.
- Dylan Wells: dataset loading, parsing, and validation.
- Tomas Lopez Devia: Qt graphical interface.

## Current Progress

Implemented:
- Shared `Post` structure.
- Shared comparison function.
- Merge sort.
- Heap sort.
- Timing function.

In progress:
- Dataset parsing and validation.
- Qt graphical interface.

Pending:
- Integration of the parser, sorting functions, and GUI.
- Testing with the full dataset.
- Repeated performance measurements and analysis.

## Dataset

We use Stanford SNAP's Reddit submissions dataset:

https://snap.stanford.edu/data/web-Reddit.html

The dataset contains 132,308 submissions from July 2008 through
January 2013.

Our `Post` structure currently stores:

| Field | Description |
|---|---|
| `imageId` | Identifies the image (multiple submissions may share it) |
| `redditId` | Identifies the Reddit submission |
| `title` | Submission title |
| `subreddit` | Community where the submission was posted |
| `score` | Upvotes minus downvotes; may be negative |
| `numberOfComments` | Number of comments |
| `timestamp` | Submission time from the dataset's `unixtime` field |

The CSV does not contain direct image URLs. Image display requires
additional work and is not currently implemented.

## Project Files

| File | Purpose |
|---|---|
| `Post.h` | Shared submission structure |
| `Sorting.h` | Sorting fields and function declarations |
| `Sorting.cpp` | Comparator, merge sort, and heap sort |
| `Benchmark.h` | Algorithm selection and timing declaration |
| `Benchmark.cpp` | Sorting execution-time measurement |
| `main.cpp` | Current test runner and sample timing code |
| `CMakeLists.txt` | Build configuration |

## Requirements

For the current sorting and test executable:

- CMake 4.2 or newer.
- A compiler supporting C++20.

Qt will be required for the GUI. Its setup instructions will be
added when the GUI is integrated.

## Build and Run

Run these commands from the repository's root directory:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

On macOS or Linux:

```bash
./build/reddit_popularity_explorer
```

For a multi-configuration generator, such as Visual Studio:

```bash
cmake --build build --config Debug
```

The executable will typically be located at:

```text
build/Debug/reddit_popularity_explorer.exe
```

## Sorting Interface

Both algorithms modify the supplied vector:

```cpp
mergeSort(posts, SortField::Score);
heapSort(posts, SortField::Comments, true);
```

Available sorting fields:

- `SortField::Score`
- `SortField::Comments`
- `SortField::Date`

The direction defaults to descending (`ascending = false`):
highest scores, most comments, or newest posts first.

Pass `true` for ascending order.

Ties are resolved by Reddit ID in ascending lexicographical order,
regardless of the primary sorting direction.

## Measuring Execution Time

Include `Benchmark.h` and call:

```cpp
double milliseconds = sortAndMeasure(
    posts,
    SortAlgorithm::Merge,
    SortField::Score,
    false
);
```

Use `SortAlgorithm::Heap` to select heap sort.

This function sorts the vector and returns elapsed time in
milliseconds using `std::chrono::steady_clock`.

For a fair comparison, create identical input copies before timing.
Loading, copying, validation, and display should remain outside
the measured interval.

Full-dataset benchmarks will use repeated runs in Release mode.
Sample timings are only a functional check, not performance results.

## Tests

Both algorithms have passed very simple tests covering:

- Empty input and a single post.
- All three sorting fields in both directions.
- Negative scores.
- Tied values and Reddit ID tie-breaking.
- Already sorted and reverse-sorted input.
- Preservation of post data in the main sample.

Larger-scale and full-dataset testing are still pending.

## Algorithm Complexity

| Algorithm | Worst-case time | Auxiliary space |
|---|---|---|
| Merge sort | O(n log n) | O(n) |
| Heap sort | O(n log n) | O(1) |

These bounds treat record operations and comparisons as constant
time. Actual costs also depend on string lengths.

Merge sort uses a reusable buffer and recursive calls.
Heap sort uses iterative heap maintenance.