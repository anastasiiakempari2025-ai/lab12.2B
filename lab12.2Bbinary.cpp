#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

enum Specialty { CS, INFO, MATH_ECON, PHYS_INFO, TECH_ED };

union ThirdMark {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    char surname[50];
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdMark thirdMark;
};

void createStudentFile(const string& filename, int n);
void printStudentTable(const string& filename);
int countPhysicsGrades(const string& filename, int grade);
int countHighGradesInPhysicsMath(const string& filename);
string specialtyToString(Specialty sp);

int main() {
    string filename;
    int n;

    cout << "Enter file name: ";
    cin >> filename;
    cout << "Enter number of students: ";
    cin >> n;

    createStudentFile(filename, n);

    cout << "\nStudent table:\n";
    printStudentTable(filename);

    int grade5 = countPhysicsGrades(filename, 5);
    int grade4 = countPhysicsGrades(filename, 4);
    int grade3 = countPhysicsGrades(filename, 3);

    cout << "\nPhysics grades count: 5=" << grade5
        << " 4=" << grade4
        << " 3=" << grade3 << endl;

    int highGrades = countHighGradesInPhysicsMath(filename);
    cout << "Number of students with 4 or 5 in both Physics and Math: " << highGrades << endl;

    return 0;
}

void createStudentFile(const string& filename, int n) {
    ofstream fout(filename, ios::binary);
    if (!fout) { cerr << "Cannot open file for writing!\n"; return; }

    for (int i = 0; i < n; i++) {
        Student s;
        cout << "\nEnter surname: ";
        cin >> s.surname;
        cout << "Enter course: ";
        cin >> s.course;

        int sp;
        cout << "Enter specialty (0-CS,1-INFO,2-MATH_ECON,3-PHYS_INFO,4-TECH_ED): ";
        cin >> sp;
        s.specialty = static_cast<Specialty>(sp);

        do { cout << "Enter Physics grade (1-5): "; cin >> s.physics; } while (s.physics < 1 || s.physics > 5);
        do { cout << "Enter Math grade (1-5): "; cin >> s.math; } while (s.math < 1 || s.math > 5);

        int mark;
        switch (s.specialty) {
        case CS:
            do { cout << "Enter Programming grade (1-5): "; cin >> mark; } while (mark < 1 || mark > 5);
            s.thirdMark.programming = mark;
            break;
        case INFO:
            do { cout << "Enter Numerical Methods grade (1-5): "; cin >> mark; } while (mark < 1 || mark > 5);
            s.thirdMark.numericalMethods = mark;
            break;
        default:
            do { cout << "Enter Pedagogy grade (1-5): "; cin >> mark; } while (mark < 1 || mark > 5);
            s.thirdMark.pedagogy = mark;
        }

        fout.write(reinterpret_cast<char*>(&s), sizeof(Student));
    }
    fout.close();
}

void printStudentTable(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) { cerr << "Cannot open file for reading!\n"; return; }

    const int wNo = 4, wSurname = 15, wCourse = 8, wSpec = 15;
    const int wGrade = 10;

    cout << left
        << setw(wNo) << "ID"
        << setw(wSurname) << "Surname"
        << setw(wCourse) << "Course"
        << setw(wSpec) << "Specialty"
        << setw(wGrade) << "Physics"
        << setw(wGrade) << "Math"
        << setw(wGrade) << "Programming"
        << setw(wGrade) << "NumericalMeth"
        << setw(wGrade) << "Pedagogy" << endl;

    cout << string(wNo + wSurname + wCourse + wSpec + wGrade * 5, '-') << endl;

    Student s;
    int id = 1;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        cout << left
            << setw(wNo) << id++
            << setw(wSurname) << s.surname
            << setw(wCourse) << s.course
            << setw(wSpec) << specialtyToString(s.specialty)
            << setw(wGrade) << s.physics
            << setw(wGrade) << s.math;

        if (s.specialty == CS)
            cout << setw(wGrade) << s.thirdMark.programming
            << setw(wGrade) << "" << setw(wGrade) << "";
        else if (s.specialty == INFO)
            cout << setw(wGrade) << ""
            << setw(wGrade) << s.thirdMark.numericalMethods
            << setw(wGrade) << "";
        else
            cout << setw(wGrade) << ""
            << setw(wGrade) << ""
            << setw(wGrade) << s.thirdMark.pedagogy;

        cout << endl;
    }

    fin.close();
}

int countPhysicsGrades(const string& filename, int grade) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;
    int count = 0;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.physics == grade) count++;
    }
    fin.close();
    return count;
}

int countHighGradesInPhysicsMath(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;
    int count = 0;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.physics >= 4 && s.math >= 4) count++;
    }
    fin.close();
    return count;
}

string specialtyToString(Specialty sp) {
    switch (sp) {
    case CS: return "CS";
    case INFO: return "INFO";
    case MATH_ECON: return "MATH_ECON";
    case PHYS_INFO: return "PHYS_INFO";
    case TECH_ED: return "TECH_ED";
    default: return "UNKNOWN";
    }
}
