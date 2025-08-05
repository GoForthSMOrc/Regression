double** FunctionSummOnVector(double** Matrix, int Rows, int Cols, double* Vector) //Функция суммирования матрицы с вектором
{
	double** array = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols]; //Создали колонки для номеров строк
	}

	double* vector = new double[Rows];

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			array[i][j] = Matrix[i][j] + Vector[i]; //Сумма матрицы с вектором
		}
	}

	return array;

	FunctionDeleteMatrix(array, Rows);
}