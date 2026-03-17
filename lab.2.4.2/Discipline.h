#ifndef DISCIPLINE_H
#define DISCIPLINE_H

#include <iostream>
#include <string>

using namespace std;

class Discipline {
    string subjectName;
    unsigned int termNo;
    unsigned int students;
    unsigned int lecHours;
    unsigned int pracHours;
    bool hasExam;

public:
    Discipline();
    Discipline(string name, unsigned int term, unsigned int studs, unsigned int lh, unsigned int ph, bool ex);
    Discipline(const Discipline& other);

    bool getHasExam() const { return hasExam; }
    string getSubjectName() const { return subjectName; }
    unsigned int getStudents() const { return students; }
    unsigned int getLecHours() const { return lecHours; }
    unsigned int getPracHours() const { return pracHours; }

    void setTermNo(unsigned int val) { if (val > 0 && val <= 12) termNo = val; }
    void setStudents(unsigned int val) { students = val; }

    Discipline& operator=(const Discipline& d);
    friend bool operator==(const Discipline& a, const Discipline& b);
    operator string() const;

    friend ostream& operator<<(ostream& out, const Discipline& d);
    friend istream& operator>>(istream& in, Discipline& d);
};

#endif