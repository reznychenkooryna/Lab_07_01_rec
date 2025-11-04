#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07_01_rec/Lab_07_01_rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			const int rowCount = 3;
			const int colCount = 3;

			int** a = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				a[i] = new int[colCount];
			int test[3][3] = {
				{-5,  2, -3},
				{-8, -4, -1},
				{  7,  0,  6}
			};

			for (int i = 0; i < rowCount; i++)
				for (int j = 0; j < colCount; j++)
					a[i][j] = test[i][j];

			int S = 0, k = 0;
			CalcRec(a, 0, 0, rowCount, colCount, S, k);
			Assert::AreEqual(7, k);
			Assert::AreEqual(6, S);

			int expected[3][3] = {
				{ 0, 0, 0 },
				{-8, -4, 0 },
				{ 0, 0, 0 }
			};

			for (int i = 0; i < rowCount; i++)
				for (int j = 0; j < colCount; j++)
					Assert::AreEqual(expected[i][j], a[i][j]);

			for (int i = 0; i < rowCount; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}
