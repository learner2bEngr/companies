
/******************************************************************************/
/*                                INCLUDE FILES	                              */
/******************************************************************************/
#include "matrix_operators.h"


/**
* @brief    Matrix multiplication.
* @note     multiplication two matrixes with dimensions 2 by 2 
*
* @param[in] first  input array for this matrix operation 
* @param[in] second  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[in] r2  number of rows for input matrix 'second' 
* @param[in] c2  number of columns for input matrix 'second' 
* @param[out] result  output matrix for this matrix operation
* @return    void
**/
void multiply_matrices2_to_2(float first[][2], float second[][2], float result[][2], int r1, int c1, int r2, int c2)
{
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      result[i][j] = 0;
    }
  }

  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      for (int k = 0; k < c1; ++k)
      {
        result[i][j] += first[i][k] * second[k][j];
      }
    }
  }
}


/**
* @brief    Matrix multiplication.
* @note     multiplication two matrixes with dimensions 2x2 on 2x1
*
* @param[in] first  input array for this matrix operation 
* @param[in] second  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[in] r2  number of rows for input matrix 'second' 
* @param[in] c2  number of columns for input matrix 'second' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*
*/

void multiply_matrices_2_to_1(float first[][2], float second[][1], float result[][1], int r1, int c1, int r2, int c2)
{
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      result[i][j] = 0;
    }
  }

  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      for (int k = 0; k < c1; ++k)
      {
        result[i][j] += first[i][k] * second[k][j];
      }
    }
  }
}


/**
* @brief    Matrix multiplication.
* @note     multiplication two matrixes with dimensions 2x1 on 2x1
*
* @param[in] first  input array for this matrix operation 
* @param[in] second  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[in] r2  number of rows for input matrix 'second' 
* @param[in] c2  number of columns for input matrix 'second' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*
*/
void multiply_matrices1_to_1(float first[][1], float second[][1], float result[][1], int r1, int c1, int r2, int c2)
{
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      result[i][j] = 0;
    }
  }

  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      for (int k = 0; k < c1; ++k)
      {
        result[i][j] += first[i][k] * second[k][j];
      }
    }
  }
}


/**
* @brief    Matrix multiplication.
* @note     multiplication two matrixes with dimensions 2x1 on 2x2
*
* @param[in] first  input array for this matrix operation 
* @param[in] second  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[in] r2  number of rows for input matrix 'second' 
* @param[in] c2  number of columns for input matrix 'second' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*/
void multiply_matrices_21_to_11(float first[][1], float second[][2], float result[][2], int r1, int c1, int r2, int c2)
{
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      result[i][j] = 0;
    }
  }

  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c2; ++j)
    {
      for (int k = 0; k < c1; ++k)
      {
        result[i][j] += first[i][k] * second[k][j];
      }
    }
  }
}

/**
* @brief    Matrix multiplication on scalar.
* @note     multiplication  matrix on scalar with dimensions 2x2
*
* @param[in] first  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*
*/
void multiply_matrice_on_scalar_2dim(float matrice[][2], float scalar, float result[][2], int r1, int c1)
{
  // Initializing elements of matrix mult to 0.
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = 0;
    }
  }

  // Multiplying first and second matrices and storing it in result
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] += matrice[i][j] * scalar;
    }
  }
}


/**
* @brief    Matrix multiplication on scalar.
* @note     multiplication  matrix on scalar with dimensions 2x1
*
* @param[in] first  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*
*/
void multiply_matrice_on_scalar_1dim(float matrice[][1], float scalar, float result[][1], int r1, int c1)
{
  // Initializing elements of matrix mult to 0.
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = 0;
    }
  }

  // Multiplying first and second matrices and storing it in result
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = matrice[i][j] * scalar;
    }
  }
}



/**
* @brief    Matrix multiplication on scalar.
* @note     multiplication  matrix on scalar with dimensions 2x1
*
* @param[in] first  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*/
void add_matrice_on_scalar_1dim(float matrice[][1], float scalar, float result[][1], int r1, int c1)
{
  // Initializing elements of matrix mult to 0.
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = 0;
    }
  }

  // Multiplying first and second matrices and storing it in result
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = matrice[i][j] + scalar;
    }
  }
}


/**
* @brief    Adding matrix to scalar.
* @note     adding  matrix on scalar with dimensions 2x1
*
* @param[in] first  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*
*/
void add_matrice_on_scalar_2dim(float matrice[][2], float scalar, float result[][2], int r1, int c1)
{
  // Initializing elements of matrix mult to 0.
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = 0;
    }
  }

  // Multiplying first and second matrices and storing it in result
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = matrice[i][j] + scalar;
    }
  }
}



void add_matrices_to_one(float first[][1], float second[][1], float result[][1], int r1, int c1)
{
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = 0;
    }
  }

  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = first[i][j] + second[i][j];
    }
  }
}


/**
* @brief    subtraction two matrix.
* @note     subtraction two matrixes with dimensions 2x2 on 2x2
*
* @param[in] first  input array for this matrix operation 
* @param[in] second  input array for this matrix operation 
* @param[in] r1  number of rows for input matrix 'first' 
* @param[in] c1  number of columns for input matrix 'first' 
* @param[out] result  output matrix for this matrix operation
* @return    void
*
*/
void minus_matrices_to_two(float first[][2], float second[][2], float result[][2], int r1, int c1)
{
  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = 0;
    }
  }

  for (int i = 0; i < r1; ++i)
  {
    for (int j = 0; j < c1; ++j)
    {
      result[i][j] = first[i][j] - second[i][j];
    }
  }
}


/**
* @brief    matrix transposition.
* @note     matrix transposition with dimensions 2x2 
*
* @param[in] origin  input array for this matrix operation 
* @param[in] r  number of rows for input matrix 'origin' 
* @param[in] c  number of columns for input matrix 'origin' 
* @param[out] transpose  output matrix for this matrix operation
* @return    void
*
*/
void transpose_matrix2_2(float origin[][2], float transpose[][2], int r, int c)
{
  for (int i = 0; i < r; ++i)
  {
    for (int j = 0; j < c; ++j)
    {
      transpose[j][i] = origin[i][j];
    }
  }
}


/**
* @brief    matrix transposition.
* @note     matrix transposition with dimensions 2x1
*
* @param[in] origin  input array for this matrix operation 
* @param[in] r  number of rows for input matrix 'origin' 
* @param[in] c  number of columns for input matrix 'origin' 
* @param[out] transpose  output matrix for this matrix operation
* @return    void
*
*/
void transpose_matrix2_1(float origin[][2], float transpose[][1], int r, int c)
{
  for (int i = 0; i < r; ++i)
  {
    for (int j = 0; j < c; ++j)
    {
      transpose[j][i] = origin[i][j];
    }
  }
}


/**
* @brief    matrix transposition.
* @note     matrix transposition with dimensions 1x2
*
* @param[in] origin  input array for this matrix operation 
* @param[in] r  number of rows for input matrix 'origin' 
* @param[in] c  number of columns for input matrix 'origin' 
* @param[out] transpose  output matrix for this matrix operation
* @return    void
*
*/
void transpose_matrix1_2(float origin[][1], float transpose[][2], int r, int c)
{
  for (int i = 0; i < r; ++i)
  {
    for (int j = 0; j < c; ++j)
    {
      transpose[j][i] = origin[i][j];
    }
  }
}


/**
* @brief    matrix inversion.
* @note     matrix inversion with dimensions 2x2
*
* @param[in] origin  input array for this matrix operation 
* @param[in] r  number of rows for input matrix 'origin' 
* @param[in] c  number of columns for input matrix 'origin' 
* @param[out] inverted  output matrix for this matrix operation
* @return    void
*
*/
void inverted_matrix2_2(float origin[][2], float inverted[][2], int r, int c)
{
  for (int i = 0; i < r; ++i)
  {
    for (int j = 0; j < c; ++j)
    {
      inverted[j][i] = 1 / origin[i][j];
    }
  }
}


/**
* @brief    matrix inversion.
* @note     matrix inversion with dimensions 2x1
*
* @param[in] origin  input array for this matrix operation 
* @param[in] r  number of rows for input matrix 'origin' 
* @param[in] c  number of columns for input matrix 'origin' 
* @param[out] inverted  output matrix for this matrix operation
* @return    void
**/
void inverted_matrix2_1(float origin[][1], float inverted[][1], int r, int c)
{
  for (int i = 0; i < r; ++i)
  {
    for (int j = 0; j < c; ++j)
    {
      inverted[j][i] = 1 / origin[i][j];
    }
  }
}
