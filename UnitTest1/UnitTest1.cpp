#include "pch.h"
#include "CppUnitTest.h"

#include "../Lab_7.1.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab71Tests
{
	TEST_CLASS(CalcFunctionTests)
	{
	public:

	
		TEST_METHOD(TestCalc_Count_WithKnownMatrix)
		{

			const int rowCount = 3;
			const int colCount = 3;

			int** Z = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				Z[i] = new int[colCount];

			Z[0][0] = 10; Z[0][1] = 5;  Z[0][2] = 20; 
			Z[1][0] = 7;  Z[1][1] = 8;  Z[1][2] = 9;  
			Z[2][0] = 30; Z[2][1] = 1;  Z[2][2] = 41; 

			int expectedCount = 3; 

			int count = 0;
			int sum = 0;

			Calc(Z, rowCount, colCount, count, sum);

			Assert::AreEqual(expectedCount, count);

			for (int i = 0; i < rowCount; i++)
				delete[] Z[i];
			delete[] Z;
		}
	};
}