#include <iostream>
#include <string>

using namespace std;

class Person {
protected:
    int id;
    string name;

public:
    Person(int id = 0, string name = "Unknown") : id(id), name(std::move(name)) {}

    virtual void displayInfo() const {
        cout << "Person ID: " << id << ", Name: " << name << "\n";
    }

    virtual ~Person() = default;
};

class Student : virtual public Person {
protected:
    string program;

public:
    Student(int id, const string& name, string program)
        : Person(id, name), program(std::move(program)) {}
};

class Employee : virtual public Person {
protected:
    string department;

public:
    Employee(int id, const string& name, string department)
        : Person(id, name), department(std::move(department)) {}
};

class ResearchAssistant : public Student, public Employee {
private:
    string researchTopic;

public:
    ResearchAssistant(int id, const string& name, const string& program,
                      const string& department, string topic)
        : Person(id, name),
          Student(id, name, program),
          Employee(id, name, department),
          researchTopic(std::move(topic)) {}

    void displayInfo() const override {
        cout << "[Research Assistant]\n"
             << "  ID:         " << id << "\n"
             << "  Name:       " << name << "\n"
             << "  Program:    " << program << "\n"
             << "  Department: " << department << "\n"
             << "  Topic:      " << researchTopic << "\n";
    }
};

int main() {
    ResearchAssistant ra(1042, "Amina Chowdhury", "MSc in CSE", "Computer Science", "Graph Neural Networks");


    Person* ptr = &ra;
    ptr->displayInfo();

    return 0;
}