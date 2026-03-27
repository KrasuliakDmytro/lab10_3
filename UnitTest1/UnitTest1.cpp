#include "pch.h"
#include "CppUnitTest.h"
#include "../lr10_3/lr10_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestCreateAndCalculate)
		{
			// Ім'я тимчасового тестового файлу
			string testFile = "test_transfers.txt";

			// 1. Створимо файл вручну
			ofstream fout(testFile);
			Assert::IsTrue(fout.is_open());

			fout << "1111 2222 100\n";
			fout << "1111 3333 50\n";
			fout << "4444 5555 200\n";
			fout.close();

			// 2. Перевіримо CalculateTotalForPayer
			double total = CalculateTotalForPayer(testFile, "1111");
			Assert::AreEqual(150.0, total);

			total = CalculateTotalForPayer(testFile, "4444");
			Assert::AreEqual(200.0, total);

			total = CalculateTotalForPayer(testFile, "9999"); // неіснуючий платник
			Assert::AreEqual(0.0, total);

			// 3. Перевіримо, що файл існує і читається
			ifstream fin(testFile);
			Assert::IsTrue(fin.is_open());
			string payer, receiver;
			double amount;
			int count = 0;
			while (fin >> payer >> receiver >> amount)
			{
				count++;
			}
			fin.close();
			Assert::AreEqual(3, count);

			// Очистимо тестовий файл після тесту
			remove(testFile.c_str());
		}
	};
}
