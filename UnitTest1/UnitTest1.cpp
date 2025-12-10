#define _CRT_SECURE_NO_WARNINGS

#include "pch.h"
#include "CppUnitTest.h"
#include "../gitpr10.3/gitpr10.3.cpp"
#include <sstream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace StudentUnitTests
{
    TEST_CLASS(StudentUnitTests)
    {
    public:

        TEST_METHOD(TestAddEditDeleteFilters)
        {
            int size = 0;
            Student* students = nullptr;

            // --- AddStudent ---
            string addInput = "Smith\nJ.D.\n5\n5\n5\n5\n5\n";
            stringstream cinAdd(addInput);
            auto cinBuf = cin.rdbuf();
            cin.rdbuf(cinAdd.rdbuf());
            students = addStudent(students, size);
            cin.rdbuf(cinBuf);

            Assert::AreEqual(1, size);
            Assert::AreEqual(string("Smith"), students[0].surname);
            Assert::IsTrue(allGradesFive(students[0]));

            // --- EditStudent ---
            string editInput = "\n\n0\n0\n0\n0\n4\n"; // змінюємо тільки останню оцінку
            stringstream cinEdit(editInput);
            cin.rdbuf(cinEdit.rdbuf());
            editStudent(students[0]);
            cin.rdbuf(cinBuf);

            Assert::AreEqual(4, students[0].grades[4]);

            // --- DeleteStudent ---
            students = deleteStudent(students, size, 0);
            Assert::AreEqual(0, size);

            delete[] students;

            // --- Filters ---
            Student s1 = { "A", "B", {5,5,5,5,5} };
            Student s2 = { "C", "D", {3,4,5,3,5} };
            Student s3 = { "E", "F", {2,4,5,5,5} };

            Assert::IsTrue(allGradesFive(s1));
            Assert::IsTrue(hasThree(s2));
            Assert::IsTrue(hasSingleTwo(s3));
        }
    };
}