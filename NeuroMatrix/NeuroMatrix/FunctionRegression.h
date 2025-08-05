double** FunctionRegression(double** Wmatrix, double** Xmatrix, int Rows, int Cols)
{
	double** WeightsMatrix = new double* [Rows];
	double** InfoMatrix = new double* [Rows];
	double** WeightsMatrixTransposition = new double* [Rows];
	double** RegressionMult = new double* [Rows];

	for (int i = 0; i < Rows; i++)
	{
		WeightsMatrix[i] = new double[Cols]; //Создали колонки для номеров строк
		InfoMatrix[i] = new double[Cols]; //Создали колонки для номеров строк
		WeightsMatrixTransposition[i] = new double[Cols]; //Создали колонки для номеров строк
		RegressionMult[i] = new double[Cols]; //Создали колонки для номеров строк
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			WeightsMatrix[i][j] = Wmatrix[i][j];
			InfoMatrix[i][j] = Xmatrix[i][j];
		}
	}

	WeightsMatrixTransposition = FunctionTransposition(WeightsMatrix, Rows, Cols);
	RegressionMult = FunctionMatrixMult(WeightsMatrixTransposition, InfoMatrix, Rows, Cols);

	return RegressionMult;

	FunctionDeleteMatrix(WeightsMatrix,Rows);
	FunctionDeleteMatrix(InfoMatrix, Rows);
	FunctionDeleteMatrix(WeightsMatrixTransposition, Rows);
	FunctionDeleteMatrix(RegressionMult, Rows);
}
