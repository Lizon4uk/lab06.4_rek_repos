#include "pch.h"
#include "CppUnitTest.h"
#include <algorithm>
#include "../Lab_06.4_rek/Lab_06.4_rek.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab064rek
{
	TEST_CLASS(UnitTestLab064rek)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			const int SIZE = 6;
			double arr[SIZE] = { -2.5, 0, 3.7, 4.1, -1.2, 2.0 };
			int expected = 3;

			int actual = count(arr, SIZE);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(TestSumAfterLastZero)
		{
			const int SIZE = 7;
			double arr[SIZE] = { 2.1, 0.0, -3.5, 0.0, 4.2, 1.1, -2.0 };
			double expected = 4.2 + 1.1 + (-2.0);

			double actual = sum(arr, SIZE);

			Assert::AreEqual(expected, actual, 0.0001);
		}
	};
}
