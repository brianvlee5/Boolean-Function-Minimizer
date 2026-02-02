# Boolean Function Minimization (SOP Generator)

![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey.svg)
![EDA](https://img.shields.io/badge/Area-Logic%20Synthesis-orange.svg)

## 📖 Introduction
This project implements a **Boolean Function Minimizer** that converts a logic specification (defined by on-sets and don't-care sets) into a simplified **Sum-of-Products (SOP)** representation.

The goal is to generate a set of product terms (implicants) that covers all essential minterms while minimizing the total literal count. This tool is designed to handle large test cases using efficient heuristics, ensuring the result is significantly more compact than a naive canonical expansion.

---

## 🚀 Key Features
* **Logic Simplification**: Reduces Boolean functions to a minimal or near-minimal SOP form using algorithms like Quine-McCluskey or heuristic expansion.
* **Don't-Care Handling**: Effectively utilizes don't-care conditions to further reduce literal count and logic complexity.
* **Validation Compliance**: Guaranteed to satisfy strict correctness rules:
    * Covers all **On-set** minterms.
    * Covers no **Off-set** minterms.
    * Produces no duplicate implicants.
* **Efficiency**: Optimized to solve large instances within strict time limits (3 minutes per case).

---

## ⚙️ Specifications & Constraints
The program operates under the specific constraints defined by the assignment:

* **Input Format**: A 3-line specification file containing:
    1.  `n_bit`: Bit width of the function ($n \ge 0$).
    2.  `on_set`: Decimal minterms where $f=1$.
    3.  `dc_set`: Decimal minterms where $f=$ Don't Care.
* **Output Format**: A valid SOP file where each line is an implicant string (length `n_bit`) consisting of characters `{0, 1, -}`.
    * Bit order: MSB to LSB (Leftmost = MSB).
* **Optimization Requirement**: The total literal count must be strictly less than the naive solution ($|on-set| \times n\_bit$).
* **Time Limit**: Maximum execution time of **3 minutes** per test case.

---

## 📊 Optimization Results
The table below demonstrates the minimization efficiency compared to the naive canonical SOP baseline (unoptimized).

| Benchmark | Inputs (n_bit) | Baseline Cost (Literals) | Optimized Cost (Literals) | Reduction (%) | Runtime (s) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **case_1** | 18 | 1,686,060 | 822,051 | 🔻 **51.2%** | 1.94s |
| **case_2** | 20 | 8,790,300 | 3,737,528 | 🔻 **57.5%** | 5.90s |
| **case_3** | 24 | 71,053,536 | 41,270,001 | 🔻 **41.9%** | 82.46s |

---

## 🛠️ Build & Usage

### Prerequisites
* GCC/Clang supporting C++ STL
* GNU Make
* Python 3 (for running the checker)

### Compilation
Navigate to the project root and run:

```bash
    make
``` 

This will generate the executable named `sop`.

### Execution
The program requires two arguments: the input specification file and the output file path.

```bash
    ./sop <spec_file> <out_sop_file>
```

* `<spec_file>`: The input file defining bit-width, on-set, and dc-set.
* `<out_sop_file>`: The destination file for the generated SOP.

### Validation
To verify the correctness of the generated SOP, use the provided Python checker:
```bash
    python3 checker.py <spec_file> <out_sop_file>
```

---

## 📂 File Formats Example

### Input Specification (`spec.txt`)
Example for a 3-bit function with On-set {1, 2, 5, 7} and DC-set {0, 4, 6}:

    3
    1 2 5 7
    0 4 6

### Output SOP (`out.sop`)
A valid simplified output using `{0, 1, -}` representation:

    -01
    1-1
    010

---


## 🔗 References & Acknowledgement
### 📄 Assignment
This project was developed for **CAD Programming Assignment 1** (Boolean Function Minimization using Sum-of-Products).

### 📚 Algorithms
The implementation applies techniques from logic synthesis literature:
* **Quine-McCluskey Algorithm**: For exact minimization of small-to-medium functions.
* **Espresso Heuristic**: Expand, Reduce, and Irredundant strategies for large-scale minimization.

---

## ⚠️ License & Academic Integrity

This project is released for **educational and portfolio purposes only**.

* **Copyright**: The implementation code is © 2026 Bo-An Li. All rights reserved.
* **Course Material**: The problem statement and checker script belong to the course administration.
* **Warning**: If you are a student currently taking this course, **do not copy or plagiarize this code**. Academic dishonesty may lead to severe consequences.