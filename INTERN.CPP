#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct QualificationInfo {
    string qualification;
};

class Student {
private:
    string name;
    int age;
    static int count;

public:
    QualificationInfo q;
    float marks12;

    Student() {
        name = "Unknown";
        age = 0;
        marks12 = 0;
    }

    friend void showPrivate(Student);

    void input() {
        count++;
        cout << "\nEnter Name: ";
        cin >> name;
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Qualification (UG / PG): ";
        cin >> q.qualification;
        cout << "Enter 12th Marks: ";
        cin >> marks12;
    }

    void display() const {
        cout << "\n-- Student Details --\n";
        cout << "Name: " << name << endl;
        cout << "Qualification: " << q.qualification << endl;
        cout << "12th Marks: " << marks12 << "%" << endl;
    }

    static void totalStudents() {
        cout << "\nTotal Students Entered: " << count << endl;
    }

    virtual void suggest() {}
    ~Student() {}
};

int Student::count = 0;

void showPrivate(Student s) {
    cout << "(Private data checked successfully)\n";
}

class Scholarship : public Student {
public:
    void suggest() {
        cout << "\n--- Scholarship Suggestion ---\n";
        if (marks12 >= 90)
            cout << "Eligible for National Merit Scholarship\n";
        else if (marks12 >= 80)
            cout << "Eligible for SBI Scholarship\n";
        else if (marks12 >= 75)
            cout << "Eligible for Pragati Scholarship\n";
        else if (q.qualification == "PG" && marks12 >= 70)
            cout << "Eligible for PG Merit Scholarship\n";
        else
            cout << "No Scholarship Available\n";
    }
};

class Internship : public Scholarship {
public:
    void suggest(string type) {
        cout << "\n--- Internship Suggestion ---\n";
        if (marks12 >= 65)
            cout << "✔ Eligible: Unlox or Govt Internships\n";
        else
            cout << "No Internship Available\n";
    }
};

class ExtraBenefits : public Student {
public:
    void showBenefits() {
        cout << "\n---Benefits ---\n";
        cout << "Career Guidance Sessions are Available\n";
    }
};

template <class T>
void showData(T data) {
    cout << "\n" << data << endl;
}

void saveToFile(Student *s) {
    try {
        ofstream file("suggestions.txt", ios::app);
        if (!file) throw "Error!";
        file << "Qualification: " << s->q.qualification
             << " | Marks: " << s->marks12 << endl;
        file.close();
        cout << "\nData Saved Successfully in File!\n";
    }
    catch (...) {
        cout << "\nException: Unable to write to file!\n";
    }
}

int main() {
    string choice;

    cout << "\nInterScholar System\n";

    do {
        Internship* s = new Internship;
        s->input();
        s->display();
        showPrivate(*s);

        s->Scholarship::suggest();
        s->suggest("internship");

        ExtraBenefits e;
        e.showBenefits();

        saveToFile(s);

        Student::totalStudents();
        showData("Thank you for using this system!");

        delete s;

        cout << "\nDo you want to enter another student? (yes/no): ";
        cin >> choice;

    } while (choice == "yes" || choice == "Yes" || choice == "YES");

    cout << "\nProgram Closed Successfully. Thank you for using InterScholar System!\n";
    return 0;
}
