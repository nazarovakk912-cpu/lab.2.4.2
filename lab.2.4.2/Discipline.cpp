#include "Discipline.h"
#include <sstream>

Discipline::Discipline() : subjectName("Undefined"), termNo(1), students(0), lecHours(0), pracHours(0), hasExam(false) {}

Discipline::Discipline(string name, unsigned int term, unsigned int studs, unsigned int lh, unsigned int ph, bool ex)
    : subjectName(name), students(studs), lecHours(lh), pracHours(ph), hasExam(ex) {
    setTermNo(term);
}

Discipline::Discipline(const Discipline& other) { *this = other; }

Discipline& Discipline::operator=(const Discipline& d) {
    if (this != &d) {
        subjectName = d.subjectName; termNo = d.termNo; students = d.students;
        lecHours = d.lecHours; pracHours = d.pracHours; hasExam = d.hasExam;
    }
    return *this;
}

bool operator==(const Discipline& a, const Discipline& b) { return a.subjectName == b.subjectName; }

Discipline::operator string() const {
    return subjectName + " [Term:" + to_string(termNo) + ", Stud:" + to_string(students) + "]";
}

ostream& operator<<(ostream& out, const Discipline& d) { out << (string)d; return out; }
istream& operator>>(istream& in, Discipline& d) {
    cout << "    Name: "; in >> d.subjectName;
    cout << "    Term: "; in >> d.termNo;
    cout << "    Stud: "; in >> d.students;
    cout << "    Lec/Prac: "; in >> d.lecHours >> d.pracHours;
    cout << "    Exam(1/0): "; in >> d.hasExam;
    return in;
}