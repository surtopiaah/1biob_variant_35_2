/*Variant 35 – Odd count — T
Compute the number of odd entries in each row i, storing it in a 1D array s.
In mathematical notation, si = #{j : 0 ≤ j < N, Aij is odd}. For 0 ≤ i < M and 0 ≤ j < N, set Bj,i = Aij − si;

append BN,i = si.

Output size: (N + 1) × M.
*/

#include <stdio.h> //fopen, fscanf, fprintf, fclose
#define MAX_DIM 20

int main(int argc, char *argv[])
{
    int A[MAX_DIM][MAX_DIM];
    int B[MAX_DIM + 1][MAX_DIM];
    int odd_count[MAX_DIM];

    int M, N;

// argc - counts command-line words (program name + 2 file names)
// stderr = standard error - goes to the error channel (so diagnostics never end up in the output file or mix with the the results)
// argv[0] - prints how the program was called (so even if it is renained, it still works)
    if (argc != 3){
        fprintf(stderr, "Usage: %s input.txt output.txt\n", argv[0]);
        return 1; // 1 = failure, 0 = success
    }

// %s - string
// argv[1] - INPUT file
// Opening the INPUT
    FILE *in = fopen(argv[1], "r");
    if (!in){ //can also use (in == NULL)
        fprintf(stderr, "ERROR: can't open input file '%s'\n", argv[1]);
        return 1;
    }
// %d - decimal format
// %d %d = reads 2 integers skipping whitespace
// &sth = address of sth; without it, fscanf would receive the values of M and N
// reads the first line of the input file, such as 2 3, which holds M and N 
if (fscanf(in, "%d %d", &M, &N) != 2){
        fprintf(stderr, "ERROR: can't read M and N\n");
        fclose(in);
        return 1; 
    }

    // || = OR
    if (M < 1 || M > MAX_DIM || N < 1 || N > MAX_DIM) {
        fprintf(stderr, "ERROR: M and N must be in [1, %d]\n", MAX_DIM);
        fclose(in);
        return 1;
    }
// M * N = total number of values in matrix
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(in, "%d", &A[i][j]) != 1 ||
                A[i][j] < -100 || A[i][j] > 100) {

                fprintf(stderr, "ERROR: expected %d values, failed at row %d, column %d\n", M * N, i, j);
                fclose(in);
                return 1;
            }
        }
    }
    fclose(in);

// counting number of odd entries in each row (from original A(matrix))
for (int i = 0; i < M; i++) {
    odd_count[i] = 0;
    for (int j = 0; j < N; j++){
        if (A[i][j] % 2 != 0) {
            odd_count[i]++;
        }
    }
}

// TRANSPOSE
// subtract the row's ODD_COUNT, append the summary row
const int M1 = N + 1;
const int N1 = M;

for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
        B[j][i] = A[i][j] - odd_count[i];
    }
    B[N][i] = odd_count[i];
}

//argv[2] - output file
FILE *out = fopen(argv[2], "w");
if (!out) { //or (out == NULL)
    fprintf(stderr, "ERROR: can't create OUTPUT file: %s\n", argv[2]);
    return 1;
}

fprintf(out, "%d %d\n", M1, N1);
    for (int i = 0; i < M1; i++) {
        for (int j = 0; j < N1; j++) {
            if (j > 0) fprintf(out, " ");
            fprintf(out, "%d", B[i][j]);
        }
        fprintf(out, "\n");
    }
    
    if (fclose(out) != 0) {
        fprintf(stderr, "ERROR: failed to finish OUTPUT file. \n");
        return 1;
    }

    return 0;
}




