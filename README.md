# Variant 35 — Odd count, T (transpose)

## Problem
Read an M x N matrix A. For each row i compute `odd_count[i]` = the number of odd entries
in row i (negative odd numbers count: -3 is odd). Build B of size (N+1) x M:
`B[j][i] = A[i][j] - odd_count[i]` for 0 <= i < M, 0 <= j < N, and `B[N][i] = odd_count[i]`.

## Input/output
`./variant_35_2 input.txt output.txt`. The first line of the input holds M and N, followed by
M*N integers in row-major order (any whitespace). The first line of the output holds `N+1 M`,
followed by the rows of B, with numbers separated by single spaces.

Input:
```
2 3
1 2 3
4 5 6
```
Output:
```
4 2
-1 3
0 4
1 5
2 1
```

## Build and run
```
gcc -std=c11 -Wall -Wextra -Wpedantic variant_35_2.c -o variant_35_2
./variant_35_2 tests/test_05.in output.txt
bash run_tests_2.sh
```
The saved output of a full test run is in `run_tests_2_output.txt`.

## Explanation
The program reads M and N from the first line of the input file and then M*N integers into the 2D array A.
A one-dimensional array `odd_count` holds, for each row i, the number of odd entries in that row.
I compute it from the original matrix before building the output, and I test `% 2 != 0` so that negative odd numbers are counted too.

The output matrix B has N+1 rows and M columns. 
Each entry A[i][j] is written to B[j][i], which transposes the matrix, and the odd count of row i is subtracted from it.
The last row of B, B[N][i], holds the counts themselves.
Because there is one count per input row, a one-dimensional array is enough.
The program writes the dimensions N+1 and M on the first line, followed by the matrix. 
Errors in the arguments, the files or the values are printed to stderr, and the program exits with status 1.

## How it works
1. `fscanf` reads the dimensions and the elements. The arguments, the files, the dimensions and the values are validated (errors go to stderr, exit code 1).
2. `A[20][20]` stores the original matrix and is never modified.
3. `odd_count[20]` is the 1D helper array; `odd_count[i]` is computed from the original row i. The test is `% 2 != 0`, because `-3 % 2 == -1` in C.
4. `B[21][20]` stores the output: transposed values minus the row's odd count, plus a final summary row.
5. `M1 = N + 1`, `N1 = M`.
6. `fprintf` writes only the dimensions and the numbers.
7. `run_tests_2.sh` compiles the program, runs all tests and compares the results with `diff`.

## Tests
Expected files for tests 1–9 were calculated by hand from the specification before running the program.
Test 10 (20x20) was generated with a separate script, independent of the C program.

| No. | Input size | Expected output size | Result | Notes |
|---|---|---|---|---|
| 1 | 1x1 | 2x1 | PASS | 1x1 zero (even) |
| 2 | 1x1 | 2x1 | PASS | 1x1 negative odd (-3) |
| 3 | 1x4 | 5x1 | PASS | one row, negatives, zero |
| 4 | 4x1 | 2x4 | PASS | one column (M>N), mixed parity |
| 5 | 2x3 | 4x2 | PASS | rectangular, M<N (example from the assignment) |
| 6 | 2x5 | 6x2 | PASS | M<N, negative odd numbers |
| 7 | 5x2 | 3x5 | PASS | M>N, repeated values, zero row |
| 8 | 3x3 | 4x3 | PASS | all-zero, all-odd negative and all-odd positive rows |
| 9 | 3x4 | 5x3 | PASS | extreme values -100/100 and +-99, ties |
| 10 | 20x20 | 21x20 | PASS | 20x20 boundary, pseudo-random values |



## Why the program works this way

Example used below: input `2 3 / 1 2 3 / 4 5 6`, so M = 2 and N = 3.

The odd counts are `odd_count[0] = 2` (1 and 3) and `odd_count[1] = 1` (5).


### 1. Why the output is (N+1) x M

1. Transposing an M x N matrix gives an N x M matrix (rows and columns swap).
2. One extra row holds the odd counts, so there are N + 1 rows.
3. The number of columns stays M.

So `M1 = N + 1` and `N1 = M`. For the example: 3 x 2 after the transpose, plus one summary row, gives 4 x 2.


### 2. Why `B[j][i]` has swapped indices

In `B[j][i] = A[i][j] - odd_count[i];` the input entry in row `i`, column `j` goes to output row `j`, column `i`. Swapping the indices is the transpose.

Example: `A[0][2] = 3` goes to `B[2][0]`. Row 0 has odd count 2, so the value is 3 - 2 = 1.


### 3. Why `odd_count` is one-dimensional

There is exactly one count per input row, so a 1D array of length M is enough.

Input row `i` becomes output column `i`, so `odd_count[i]` is:

- the number subtracted from every value in output column `i`, and
- the value stored at the bottom of that column (`B[N][i]`).

| Output column | Count used | Values |
|---|---|---|
| 0 | `odd_count[0] = 2` | 1-2, 2-2, 3-2, then 2 |
| 1 | `odd_count[1] = 1` | 4-1, 5-1, 6-1, then 1 |


### 4. Why `% 2 != 0` is used for negative numbers

In C the remainder has the sign of the left-hand number:

| x | `x % 2` |
|---|---|
| 3 | 1 |
| 4 | 0 |
| -3 | -1 |
| -4 | 0 |

The test `x % 2 == 1` would miss -3, but the assignment says negative numbers such as -3 are odd. `x % 2 != 0` is true for both 1 and -1, so every odd number is counted.



### Short answers

1. The transpose gives N rows and M columns, and the summary adds one row, so the output is (N+1) x M.
2. Swapping the indices turns input rows into output columns, which is the transpose.
3. There is one count per input row, so a 1D array is enough; each count belongs to the output column made from that row.
4. In C, `-3 % 2` is `-1`, so I test `!= 0` to count negative odd numbers too.