#pragma once

double** FunctionInverseMatrix(double** Matrix, int Rows, int Cols)
{
	double DeterminantMatrix;
	double** MatrixForAlgebraicAddition = new double* [Rows];
	double** MatrixForTranspositionAlgAdd = new double* [Cols];
	double** MatrixForInverseMatrix = new double* [Rows];
	double** array = new double* [Rows]; //—оздали номера строк
	
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols]; //—оздали колонки дл€ номеров строк
		MatrixForAlgebraicAddition[i] = new double[Cols];
		MatrixForInverseMatrix[i] = new double[Cols];
	}

	for (int i = 0; i < Cols; i++)
	{
		MatrixForTranspositionAlgAdd[i] = new double[Rows];
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			array[i][j] = Matrix[i][j]; // опи€ полученной матрицы
		}
	}

	//¬ычисление определител€
	DeterminantMatrix = FunctionDeterminantMatrix(array, Rows, Cols);
	//¬ычисление матрицы алгебраических дополнений
	MatrixForAlgebraicAddition = FunctionAlgebraicAddition(array, Rows, Cols);
	//¬ычисление транспонированной матрицы алгебраических дополнений
	MatrixForTranspositionAlgAdd = FunctionTransposition(MatrixForAlgebraicAddition, Rows, Cols);
	//ƒействие умножени€ по формуле A^(-1) = (1/Determinant)*Aij^(T)
	MatrixForInverseMatrix = FunctionMultOnNumber(MatrixForTranspositionAlgAdd, Rows, Cols, 1/DeterminantMatrix);

	return MatrixForInverseMatrix;

	FunctionDeleteMatrix(MatrixForAlgebraicAddition, Rows);
	FunctionDeleteMatrix(MatrixForTranspositionAlgAdd, Rows);
	FunctionDeleteMatrix(MatrixForInverseMatrix, Rows);
	FunctionDeleteMatrix(array, Rows);
}
