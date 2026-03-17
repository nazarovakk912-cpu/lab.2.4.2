#include "WorkTeacher.h"
#include <sstream>
#include <iomanip>

double WorkTeacher::standardLoad = 600.0;

LoadElement::LoadElement() : timeForControl(0), totalSubjectHours(0) {}
LoadElement::LoadElement(Discipline d) : subject(d) { refreshCalculations(); }

void LoadElement::refreshCalculations() {
    timeForControl = subject.getHasExam() ? subject.getStudents() * 0.3 : subject.getStudents() * 0.2;
    totalSubjectHours = timeForControl + (double)subject.getLecHours() + (double)subject.getPracHours();
}

LoadElement& LoadElement::operator=(const LoadElement& le) {
    if (this != &le) {
        subject = le.subject;
        timeForControl = le.timeForControl;
        totalSubjectHours = le.totalSubjectHours;
    }
    return *this;
}

LoadElement::operator string() const {
    stringstream ss;
    ss << (string)subject << " | Control: " << fixed << setprecision(1) << timeForControl << "h | Sum: " << totalSubjectHours << "h";
    return ss.str();
}

WorkTeacher::WorkTeacher() : professorName("None"), approvalDate("01.01.2026"), maxLimit(5), currentCount(0) {
    loadList = new LoadElement[maxLimit];
}

WorkTeacher::WorkTeacher(string pName, string date, int limit) : professorName(pName), approvalDate(date), maxLimit(limit), currentCount(0) {
    loadList = new LoadElement[maxLimit];
}

WorkTeacher::WorkTeacher(const WorkTeacher& wt) {
    professorName = wt.professorName; approvalDate = wt.approvalDate;
    maxLimit = wt.maxLimit; currentCount = wt.currentCount;
    loadList = new LoadElement[maxLimit];
    for (int i = 0; i < currentCount; i++) loadList[i] = wt.loadList[i];
}

WorkTeacher::~WorkTeacher() { delete[] loadList; }

void WorkTeacher::addSubject(const Discipline& d) {
    for (int i = 0; i < currentCount; i++) {
        if (loadList[i].subject == d) {
            cout << "  [Alert] This subject is already in the list!\n"; return;
        }
    }
    if (currentCount < maxLimit) loadList[currentCount++] = LoadElement(d);
    else cout << "  [Alert] Max limit reached!\n";
}

void WorkTeacher::removeSubject(int idx) {
    if (idx >= 0 && idx < currentCount) {
        for (int i = idx; i < currentCount - 1; i++) loadList[i] = loadList[i + 1];
        currentCount--;
    }
}

double WorkTeacher::calcTotalHours() const {
    double total = 0;
    for (int i = 0; i < currentCount; i++) total += loadList[i].totalSubjectHours;
    return total;
}

double WorkTeacher::calcSalaryRates() const { return calcTotalHours() / standardLoad; }
bool WorkTeacher::isLoadValid() const { return calcSalaryRates() <= 1.5; }

WorkTeacher& WorkTeacher::operator=(const WorkTeacher& wt) {
    if (this != &wt) {
        delete[] loadList;
        professorName = wt.professorName; approvalDate = wt.approvalDate;
        maxLimit = wt.maxLimit; currentCount = wt.currentCount;
        loadList = new LoadElement[maxLimit];
        for (int i = 0; i < currentCount; i++) loadList[i] = wt.loadList[i];
    }
    return *this;
}

LoadElement& WorkTeacher::operator[](int i) { return loadList[i]; }

WorkTeacher::operator string() const {
    stringstream ss;
    ss << "\nPROFESSOR: " << professorName << " | APPROVED: " << approvalDate << "\n";
    for (int i = 0; i < currentCount; i++) ss << "  [" << i << "] " << (string)loadList[i] << "\n";
    ss << "TOTAL LOAD: " << calcTotalHours() << " hours (" << fixed << setprecision(2) << calcSalaryRates() << " rates)";
    if (!isLoadValid()) ss << " !!! CRITICAL OVERLOAD !!!";
    return ss.str();
}

ostream& operator<<(ostream& out, const WorkTeacher& wt) { out << (string)wt; return out; }
istream& operator>>(istream& in, WorkTeacher& wt) {
    cout << "Enter Professor's Surname: "; in >> wt.professorName;
    cout << "Enter Date: "; in >> wt.approvalDate;
    return in;
}