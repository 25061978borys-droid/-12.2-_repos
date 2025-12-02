#pragma once
#include <string>
using namespace std;

enum Specialty { FI, BI, ME };

struct Student {
    char surname[20];
    int course;
    Specialty spec;
    int physics;
    int math;
    int biology;
};

// Functions from main project
void WriteStudent(ofstream& fout, const Student& st);
double AvgStudent(const Student& st);
string HighestAvg(double phy, double math, double bio);

// Tests
void RunAllTests();
void TestAvgStudent();
void TestHighestAvg();
void TestBinaryWriteRead();
