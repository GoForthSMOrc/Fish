#pragma once

double FunctionDeterminantMatrix(double** Matrix, int Rows, int Cols)
{
	double DeterminantMatrix = 0; //ќпределитель
	double NumberForDegreeNumber;
	double MiniDeterminantMatrix;
	double** array = new double* [Rows]; //—оздали основной массив дл€ определител€
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols]; //—оздали колонки дл€ номеров строк
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			array[i][j] = Matrix[i][j]; //ћассив определител€ получает свои значени€
		}
	}

	double** arraymini = new double* [Rows-1]; //—оздали массив дл€ определител€ матрицы размерности на 1 меньше основной. Ќужен дл€ разложени€ по строчке.
	for (int i = 0; i < Rows-1; i++)
	{
		arraymini[i] = new double[Cols-1]; //—оздали колонки дл€ номеров строк
	}

	for (int i = 0; i < (Rows-1); i++)
	{
		for (int j = 0; j < (Cols-1); j++)
		{
			arraymini[i][j] = 0; //ћатрица меньшей размерности на 1 заполн€етс€ нул€ми
		}
	}

	if (Rows == 2 && Cols == 2)
	{
		DeterminantMatrix = array[0][0] * array[1][1] - array[1][0] * array[0][1]; //ѕравило дл€ вычислени€ определител€ матрицы 2 на 2
	}
	else
	{
		if (Rows == 3 && Cols == 3)
		{
			DeterminantMatrix = array[0][0] * array[1][1] * array[2][2] + array[0][1] * array[1][2] * array[2][0] + array[1][0] * array[2][1] * array[0][2] -
				               (array[2][0] * array[1][1] * array[0][2] + array[2][1] * array[1][2] * array[0][0] + array[1][0] * array[0][1] * array[2][2]); //ѕравило треугольника дл€ вычислени€
		}                                                                                                                                                     //определител€ матрицы 3 на 3
		else
		{
			for (int i = 0; i < 1; i++)
			{
				for (int j = 0; j < Cols; j++)
				{
					for (int k = 0, r = 0; k < Rows; ++k)
					{
						if (k != 0)
						{
							for (int g = 0, c = 0; g < Cols; ++g)
							{
								if (g != j)
								{
									arraymini[r][c++] = array[k][g];
								}
							}
							r++;
						}
					}

					NumberForDegreeNumber = FunctionPow(-1, ((i + 1) + (j + 1)));
					MiniDeterminantMatrix = FunctionDeterminantMatrix(arraymini, (Rows - 1), (Cols - 1));
					DeterminantMatrix += array[i][j] * NumberForDegreeNumber * MiniDeterminantMatrix;

				}
			}
		}                                                                                                                                                 
	}

	return DeterminantMatrix;

	FunctionDeleteMatrix(array, Rows);
	FunctionDeleteMatrix(arraymini, Rows - 1);
}
