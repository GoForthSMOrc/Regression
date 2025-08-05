double** FunctionAdamar(double** Matrix, double** Matrix2, int Rows, int Cols) //Функция поэлементного умножения двух матриц (умножение Адамара)
{
	double** array = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols]; //Создали колонки для номеров строк
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			array[i][j] = Matrix[i][j] * Matrix2[i][j]; //Поэлементное умножение
		}
	}

	return array;

	FunctionDeleteMatrix(array, Rows);
}
