#ifndef MATRIX_H
#define MATRIX_H

void InitMatrix(matrix_t matrix);
void MultMatrix(matrix_t one,matrix_t two,matrix_t dest);
scalar_t DetMatrix(matrix_t m);
int InvMatrix(matrix_t m,matrix_t dst);

void PrintMatrix(const char *name,matrix_t m);

void GenerateIRotMatrix(matrix_t m,scalar_t rx,scalar_t ry,scalar_t rz);
void GenerateRotMatrix(matrix_t m,scalar_t rx,scalar_t ry,scalar_t rz);

#endif

