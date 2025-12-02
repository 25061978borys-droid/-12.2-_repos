#include "program.h"
#include <fstream>
#include <iostream>
#include <cassert>
using namespace std;

void WriteStudent(ofstream& fout, const Student& st) {
    fout.write((char*)&st, sizeof(Student));
}

double AvgStudent(const Student& st) {
    return (st.physics + st.math + st.biology) / 3.0;
}

string HighestAvg(double phy, double math, double bio) {
    if (phy > math && phy > bio) return "Physics";
    if (math > phy && math > bio) return "Maths";
    return "Biology";
}

// ============= TESTS =============

void TestAvgStudent() {
    Student s = { "Ivanov", 1, FI, 5, 4, 3 };
    double avg = AvgStudent(s);
    assert(avg == (5 + 4 + 3) / 3.0);
    cout << "TestAvgStudent passed.\n";
}

void TestHighestAvg() {
    assert(HighestAvg(5, 3, 2) == "Physics");
    assert(HighestAvg(3, 5, 2) == "Maths");
    assert(HighestAvg(3, 2, 5) == "Biology");
    cout << "TestHighestAvg passed.\n";
}

void TestBinaryWriteRead() {
    const char* fname = "test_students.dat";

    Student s1 = { "Test", 2, ME, 5, 5, 5 };

    ofstream fout(fname, ios::binary);
    WriteStudent(fout, s1);
    fout.close();

    ifstream fin(fname, ios::binary);
    Student readS;
    fin.read((char*)&readS, sizeof(Student));
    fin.close();

    assert(readS.physics == 5);
    assert(readS.course == 2);
    assert(readS.spec == ME);

    cout << "TestBinaryWriteRead passed.\n";
}

void RunAllTests() {
    cout << "=== Running NAIVE UNIT TESTS ===\n";
    TestAvgStudent();
    TestHighestAvg();
    TestBinaryWriteRead();
    cout << "=== ALL TESTS PASSED ===\n";
}
