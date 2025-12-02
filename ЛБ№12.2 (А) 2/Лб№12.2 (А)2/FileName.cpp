#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

enum Specialty { FI, MA, IN };


struct Student {
    string surname;
    int course;
    Specialty spec;
    int physics;
    int math;
    int informatics;
};

void CreateBIN(const char* fname, int N) {
    ofstream fout(fname, ios::binary);
    Student st;

    for (int i = 0; i < N; i++) {
        cout << "\nStudent #" << i + 1 << ":\n";

        cout << "  Surname: ";
        cin >> st.surname;

        cout << "  Course: ";
        cin >> st.course;

        int s;
        cout << "  Specialty {0-FI, 1-MA, 2-IN}: ";
        cin >> s;
        st.spec = (Specialty)s;

        cout << "  Physics: ";
        cin >> st.physics;

        cout << "  Maths: ";
        cin >> st.math;

        cout << "  Informatics: ";
        cin >> st.informatics;

        fout.write((char*)&st, sizeof(Student));
    }
}

void SequentialSearch(const char* fname) {
    ifstream fin(fname, ios::binary);
    Student st;

    int countAvgAbove45 = 0;

    double sumPhy = 0, sumMath = 0, sumInf = 0;
    int total = 0;

    while (fin.read((char*)&st, sizeof(Student))) {
        double avg = (st.physics + st.math + st.informatics) / 3.0;

        if (avg > 4.5)
            countAvgAbove45++;

        sumPhy += st.physics;
        sumMath += st.math;
        sumInf += st.informatics;

        total++;
    }

    cout << "\nStudents with avg > 4.5 = " << countAvgAbove45 << endl;

    if (total > 0) {
        sumPhy /= total;
        sumMath /= total;
        sumInf /= total;

        cout << fixed << setprecision(2);
        cout << "Avg Physics = " << sumPhy << endl;
        cout << "Avg Maths   = " << sumMath << endl;
        cout << "Avg Informatics = " << sumInf << endl;

        cout << "\nSubject with highest avg: ";
        if (sumPhy > sumMath && sumPhy > sumInf) cout << "Physics\n";
        else if (sumMath > sumPhy && sumMath > sumInf) cout << "Maths\n";
        else cout << "Informatics\n";
    }
}

int main() {
    const char* fname = "students.dat";

    int N;
    cout << "Amount of students = ";
    cin >> N;

    CreateBIN(fname, N);

    cout << "\n===== Sequential search in binary file =====\n";
    SequentialSearch(fname);

    return 0;
}