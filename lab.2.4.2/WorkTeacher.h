#ifndef WORKTEACHER_H
#define WORKTEACHER_H

#include "Discipline.h"

struct LoadElement {
    Discipline subject;
    double timeForControl;
    double totalSubjectHours;

    LoadElement();
    LoadElement(Discipline d);
    LoadElement& operator=(const LoadElement& le);
    operator string() const;
    void refreshCalculations();
};

class WorkTeacher {
    string professorName;
    string approvalDate;
    int maxLimit;
    int currentCount;
    LoadElement* loadList;
    static double standardLoad;

public:
    WorkTeacher();
    WorkTeacher(string pName, string date, int limit = 10);
    WorkTeacher(const WorkTeacher& wt);
    ~WorkTeacher();

    int getLimit() const { return maxLimit; }
    int getCount() const { return currentCount; }
    string getProfessorName() const { return professorName; }

    void addSubject(const Discipline& d);
    void removeSubject(int idx);

    double calcTotalHours() const;
    double calcSalaryRates() const;
    bool isLoadValid() const;

    WorkTeacher& operator=(const WorkTeacher& wt);
    LoadElement& operator[](int i);
    operator string() const;

    friend ostream& operator<<(ostream& out, const WorkTeacher& wt);
    friend istream& operator>>(istream& in, WorkTeacher& wt);
};

#endif