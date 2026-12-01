# Project 1: Dynamic Matrix Library in C

**Goal**: Build a robust, reusable matrix library that will serve as the foundation for every subsequent neural network component.

This is pure C (C99 or later). No external linear algebra libraries. You own every byte.

---

## Learning Objectives

- Manual memory management with clear ownership rules
- Contiguous memory layouts and pointer arithmetic
- Designing a clean, testable C API
- Handling edge cases (null pointers, dimension mismatches, allocation failures)
- Basic performance awareness (cache-friendly matmul)

---

## Recommended Repository Structure

```
nn-from-scratch-c/
├── include/
│   └── matrix.h
├── src/
│   └── matrix.c
├── tests/
│   └── test_matrix.c
├── examples/
│   └── example_basic.c
├── Makefile
└── README.md
```

---

## Core Design Decisions

| Decision | Choice | Rationale |
|----------|--------|-----------|
| Storage | Contiguous 1D array, row-major | Cache friendly, simple indexing |
| Ownership | Caller owns every `Matrix*` returned | Explicit, no hidden allocations |
| Error handling | Return `NULL` on failure | Simple and idiomatic C |
| Data type | `double` | Good precision for neural nets |
| Indexing | 0-based | Standard C |

---

## Matrix API Specification

### Data Structure

```c
typedef struct {
    size_t rows;
    size_t cols;
    double *data;   // rows * cols contiguous elements, row-major
} Matrix;
```

### Required Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| Create | `Matrix *matrix_create(size_t rows, size_t cols)` | Allocates zeroed matrix. Returns NULL on failure. |
| Free | `void matrix_free(Matrix *m)` | Safe to call with NULL. |
| Get/Set | `double matrix_get(const Matrix *m, size_t i, size_t j)`<br>`void matrix_set(Matrix *m, size_t i, size_t j, double val)` | Bounds-checked access. |
| Fill | `void matrix_fill(Matrix *m, double val)` | Sets every element to `val`. |
| Random | `void matrix_random(Matrix *m, double min, double max)` | Uniform random in [min, max]. |
| Copy | `Matrix *matrix_copy(const Matrix *src)` | Deep copy. |
| Transpose | `Matrix *matrix_transpose(const Matrix *m)` | Returns new matrix. |
| Add | `Matrix *matrix_add(const Matrix *a, const Matrix *b)` | Element-wise. Same shape required. |
| Subtract | `Matrix *matrix_subtract(const Matrix *a, const Matrix *b)` | Element-wise. |
| Scalar multiply | `Matrix *matrix_scale(const Matrix *m, double scalar)` | Returns new matrix. |
| Element-wise multiply | `Matrix *matrix_hadamard(const Matrix *a, const Matrix *b)` | Element-wise product. |
| Matrix multiply | `Matrix *matrix_multiply(const Matrix *a, const Matrix *b)` | Standard matmul. Inner dimensions must match. |
| Print | `void matrix_print(const Matrix *m)` | Human-readable stdout. |
| Save / Load | `int matrix_save(const Matrix *m, const char *path)`<br>`Matrix *matrix_load(const char *path)` | Binary format (see below). Returns 0 on success for save. |

### Optional but Recommended

- `matrix_reshape` (if total elements match)
- In-place versions (`matrix_add_inplace`, etc.) for later performance work
- `matrix_sum`, `matrix_mean` helpers

### Binary File Format (simple)

```
[uint64_t rows]
[uint64_t cols]
[double data[rows * cols]]
```

---

## Implementation Steps

### Step 1: Project Setup
- Create the directory structure above.
- Write a basic `Makefile` that builds a static library or just compiles examples.
- Add a simple `main` that creates and frees a matrix.

### Step 2: Core Allocation & Access
- Implement `matrix_create`, `matrix_free`, `matrix_get`, `matrix_set`, `matrix_fill`.
- Write tests that verify zero-initialization and correct get/set.

### Step 3: Utility Operations
- Implement `matrix_copy`, `matrix_print`, `matrix_random`.
- Add a small example that prints a random matrix.

### Step 4: Element-wise Arithmetic
- Implement `matrix_add`, `matrix_subtract`, `matrix_scale`, `matrix_hadamard`.
- Test with known small matrices (2×2, 3×3).

### Step 5: Transpose & Matrix Multiply
- Implement `matrix_transpose`.
- Implement `matrix_multiply` (naive triple loop is fine to start).
- Verify against hand-calculated examples.

### Step 6: File I/O
- Implement `matrix_save` and `matrix_load` using the binary format.
- Round-trip test: create → save → load → compare.

### Step 7: Hardening
- Add dimension and NULL checks to every function.
- Run under Valgrind to confirm no leaks.
- Add a few larger matrices (e.g., 128×128) to catch indexing bugs.

---

## Acceptance Criteria

All of the following must pass before considering Project 1 complete:

- [ ] `matrix_create` / `matrix_free` work for various sizes (including 1×1 and large).
- [ ] No memory leaks (Valgrind clean on all tests).
- [ ] Get/set correctly round-trip values.
- [ ] Element-wise add, subtract, scale, and Hadamard produce correct results on known inputs.
- [ ] Transpose of a non-square matrix is correct.
- [ ] Matrix multiply matches hand-calculated 2×3 × 3×2 and 3×3 × 3×3 examples.
- [ ] Save + load round-trip preserves data exactly (or within floating-point tolerance if you prefer text later).
- [ ] All functions return `NULL` (or handle gracefully) on:
  - NULL input
  - Dimension mismatch
  - Allocation failure (you can simulate by testing large sizes)
- [ ] Code compiles with `-Wall -Wextra -Werror` (or equivalent strict flags).
- [ ] At least one example program demonstrates creating, operating on, and printing matrices.

---

## Data & Testing Resources

You do **not** need external datasets for this project. Generate everything yourself.

### Recommended Test Cases
1. **Tiny known matrices** (hard-code 2×2 and 3×3 values and expected results).
2. **Identity-like patterns** (diagonal matrices).
3. **Random matrices** of increasing size.
4. **Edge cases**: 1×N, N×1, 0-row/column (decide whether to allow or reject).

### Optional External Data (later)
If you want real numbers to play with:
- Small CSV files you write yourself
- Iris dataset (classic, tiny, easy to parse later)

For Project 1, stick to synthetic data.

---

## Build & Tooling Recommendations

**Compiler flags** (add to Makefile):
```makefile
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2 -g
```

**Valgrind** (highly recommended):
```bash
valgrind --leak-check=full --show-leak-kinds=all ./your_test
```

**Optional**: AddressSanitizer (`-fsanitize=address`) if your compiler supports it.

---

## Stretch Goals (only after acceptance criteria are met)

- Blocked / tiled matrix multiply for better cache behavior
- Simple arena allocator for matrices
- SIMD-friendly data layout notes
- Basic benchmarking of matmul sizes

---

## Next Step After Completion

Once this library is solid, Project 2 will use it to implement linear/logistic regression and a training loop. Every matrix operation you write here will be called thousands of times later — correctness and clean ownership now pay off enormously.
