# OpenMP Parallel Computing Examples

This repository contains C programs demonstrating parallel programming concepts using the OpenMP API. It includes a mathematical simulation using Monte Carlo methods, a demonstration of parallelizing dynamic data structures like linked lists, and task-based parallelism on Binary Search Trees (BST).

## 1. Monte Carlo Integration (`montecarlo.c`)

### Problem Description

Numerical integration methods are used to calculate the approximate value of definite integrals. While deterministic methods like Trapezoidal or Simpson's rules use fixed points, the **Monte Carlo method** uses randomly selected points within the integration interval. This approach is particularly efficient for high-dimensional problems or complex functions where deterministic grid-based methods become computationally expensive.

The algorithm approximates the integral by calculating the arithmetic mean of the function values $f(x)$ for $N$ random points $x$ in the interval $[a, b]$:

$$ I*{[a,b]} \approx \frac{b - a}{N} \sum*{i=1}^{N} f(x_i) $$

The precision of the calculation depends on the number of random samples $N$. The estimation error $V$ is defined as the standard deviation divided by the square root of the number of samples:

$$ V \approx \frac{\sigma}{\sqrt{N}} $$

Where the standard deviation $\sigma$ is calculated as:

$$ \sigma = \sqrt{(b-a)(E[f(x)^2] - E[f(x)]^2)} $$

### Implementation Details

This program calculates the integral of the function:
$$ f(x) = e^{-x^2} $$
on the interval $[0, 10]$.

**Parallelization Strategy:**

- **Thread Safety:** The standard `rand()` function is not recommended for parallel execution as it relies on shared state. This implementation uses `rand_r()`, which takes a pointer to a seed, allowing each thread to maintain its own independent state.
- **Unique Seeding:** To ensure statistical validity, the seed for `rand_r` is initialized uniquely for each thread (combining time, clock, and thread ID).
- **Reduction:** The program uses `#pragma omp parallel reduction(+:sum, E_sq)` to safely aggregate partial results from all threads without race conditions.

### Usage

The program accepts the number of iterations ($N$) as a single command-line argument. The number of threads is controlled via the `OMP_NUM_THREADS` environment variable.

**Compile:**

```bash
gcc -fopenmp montecarlo.c -o montecarlo -lm
```

**Run:**

```bash
# Linux/WSL
export OMP_NUM_THREADS=4
./montecarlo 5000000

# Windows (PowerShell)
$env:OMP_NUM_THREADS=4
.\montecarlo.exe 5000000
```

**Output Format:**
The program outputs three lines, each containing a floating-point number (6 decimal places):

1. Approximate Integral Value ($I$)
2. Error Estimate ($V$)
3. Execution Time (seconds)

## 2. Parallel Linked List Processing (`linkedList.c`)

### Description

This program demonstrates the challenge of parallelizing dynamic data structures like linked lists. Unlike arrays, linked lists do not allow random access, making it difficult to simply split the data range among threads.

### Parallelization Strategy

The program processes a linked list where each node contains data used to compute a Fibonacci number (a computationally intensive task).

- **Work Distribution:** The program uses a striding approach or task-based parallelism (depending on the specific implementation version) to distribute node processing.
- **Computation:** Each node is processed by the `processwork()` function, which computes the Nth Fibonacci number.

### Usage

**Compile:**

```bash
gcc -fopenmp linkedList.c -o linkedList
```

**Run:**

```bash
# Linux/WSL
export OMP_NUM_THREADS=4
./linkedList

# Windows (PowerShell)
$env:OMP_NUM_THREADS=4
.\linkedList.exe
```

## 3. Parallel Binary Search Tree Hashing (`bst_hash.c`)

### Description

This program demonstrates how to parallelize operations on a Binary Search Tree (BST) using OpenMP tasks. It computes a custom hash value for the entire tree by recursively hashing the left and right subtrees and combining them with the current node's key.

### Helper Files

- **`bst.h`**: Contains the definition of the binary tree node (`node_t`) and functions for sequential BST insertion, deterministic randomized tree generation, and memory management.
- **`custom_hash.h`**: Defines the custom hash type (`hash_t`) and the `hash_combine` function, which safely combines the hashes of the left child, the current node's key, and the right child using bitwise operations and prime multiplication.

### Parallelization Strategy

- **Task-Based Parallelism**: The program uses OpenMP tasks (`#pragma omp task`) to traverse the left and right subtrees concurrently. This is ideal for recursive data structures like trees where the workload is unbalanced and not known a priori.
- **Depth Cutoff**: To prevent excessive task creation overhead, the parallel hashing function (`tree_hash_parallel`) switches to a sequential hashing function (`tree_hash_seq`) once a certain depth threshold (e.g., 16) is reached.
- **Synchronization**: `#pragma omp taskwait` ensures that the parent node waits for the completion of its child tasks before combining their hash values.

### Usage

**Compile:**

```bash
gcc -fopenmp bst_hash.c -o bst_hash
```

**Run:**

The program accepts two command-line arguments: the random seed and the number of nodes to generate.

```bash
# Linux/WSL
export OMP_NUM_THREADS=4
./bst_hash 12345 1000000

# Windows (PowerShell)
$env:OMP_NUM_THREADS=4
.\bst_hash.exe 12345 1000000
```

**Output Format:**

1. The computed hash value in hexadecimal format.
2. Sequential execution time (seconds).
3. Parallel execution time (seconds).

## About OpenMP

OpenMP (Open Multi-Processing) is an API that supports multi-platform shared-memory parallel programming in C, C++, and Fortran. It consists of a set of compiler directives, library routines, and environment variables that influence run-time behavior.

### Key Concepts

- **Shared Memory Model**: All threads share the same memory space, making data sharing implicit but requiring careful synchronization to avoid race conditions.
- **Fork-Join Model**: OpenMP programs begin as a single master thread. When a parallel region is encountered (`#pragma omp parallel`), the master thread forks a team of worker threads. At the end of the parallel region, the threads join back into the master thread.
- **Work-Sharing Constructs**: Directives like `#pragma omp for` distribute loop iterations among threads, while `#pragma omp sections` assigns different code blocks to different threads.
- **Tasking**: Introduced in OpenMP 3.0, tasks (`#pragma omp task`) allow for dynamic and irregular parallelism, such as traversing linked lists or trees, where the number of iterations is not known before execution.
- **Synchronization**: OpenMP provides mechanisms like `critical`, `atomic`, `barrier`, and `reduction` to coordinate thread execution and safely update shared variables.

In these examples, OpenMP is used to:

1. **Create Thread Teams:** Using `#pragma omp parallel` to fork a team of threads.
2. **Distribute Work:** Using `#pragma omp for` to split loop iterations among threads.
3. **Manage Data Scope:** Using clauses like `private`, `firstprivate`, and `shared` to control variable visibility and memory handling.
4. **Synchronization:** Using `reduction` to combine results and implicit barriers to synchronize thread execution.
