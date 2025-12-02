#include "program.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121A
{
	TEST_CLASS(UnitTest121A)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			int main() {
				RunAllTests();
				return 0;
			}
			Assert::AreEqual(1, 1);
		}
	};
}
