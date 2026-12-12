#include <iostream>
#include <string>

using namespace std;

template <typename T>
void displayValue(const string& label, const T& value) {
    cout << "  " << label << ": " << value << "\n";
}

class Person {
protected:
    int personId;
    string name;

public:
    Person(int id = 0, string name = "") : personId(id), name(std::move(name)) {}

    virtual void displayRole() const {
        cout << "University Person\n";
        displayValue("ID", personId);
        displayValue("Name", name);
    }

    virtual ~Person() = default;
};

class AcademicStaff : virtual public Person {
protected:
    string researchArea;

public:
    AcademicStaff(int id, const string& name, string area)
        : Person(id, name), researchArea(std::move(area)) {}
};

class AdministrativeStaff : virtual public Person {
protected:
    string officeTitle;

public:
    AdministrativeStaff(int id, const string& name, string office)
        : Person(id, name), officeTitle(std::move(office)) {}
};

class DepartmentHead : public AcademicStaff, public AdministrativeStaff {
private:
    string departmentName;
    int facultyCount;

public:
    DepartmentHead(int id, const string& name, const string& area,
                   const string& office, string dept, int count)
        : Person(id, name),
          AcademicStaff(id, name, area),
          AdministrativeStaff(id, name, office),
          departmentName(std::move(dept)),
          facultyCount(count) {}

    void displayRole() const override {
        cout << "[Department Head]\n";
        displayValue("ID", personId);
        displayValue("Name", name);
        displayValue("Department", departmentName);
        displayValue("Office Title", officeTitle);
        displayValue("Research Area", researchArea);
        displayValue("Faculty Supervised", facultyCount);
    }
};

int main() {
    DepartmentHead head(501, "Prof. Mahbubul Alam", "Distributed Systems",
                        "Chair of CSE", "Computer Science & Engineering", 38);

    // Dynamic binding through base-class pointer
    Person* personPtr = &head;
    personPtr->displayRole();

    return 0;
}