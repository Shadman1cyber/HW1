#include <iostream>

using namespace std;

struct Student{
    string name;
    long long int studentID;
    int units;
    float gpa;
    string security_code;
    Student* next;
};

void add_student(Student*& head, const string& name,unsigned long long int studentID, int units, float gpa, const string& security_code){
    
    Student* temp1 = head;
    while (temp1 != nullptr)
    {
        if (temp1->studentID == studentID || temp1->name == name){
            cout << "Student already exists" << endl;
            return;    
        }
        if (temp1->security_code == security_code)
        {
            cout << "security code already exists" << endl;
        }
        temp1 = temp1->next; 
    }

    

    Student* new_student = new Student;

    new_student->name = name;
    new_student->studentID = studentID;
    new_student->units = units;
    new_student->gpa = gpa;
    new_student->security_code = security_code;
    new_student->next = nullptr;
    
    if(head == nullptr){
        head = new_student;
        return;
    }
    
    Student* temp = head;
    while(temp->next != nullptr){
        temp = temp->next;
    }
    temp->next = new_student;
    cout << "Student added successfully!" << endl;
}
#include <iostream>
using namespace std;

void update(int *x) {
    *x = *x + 10;
}

int main() {
    int* a = 5;
    update(a);
    cout << a;
}


bool delete_student(Student*& head,unsigned long long int studentID) {
    if (!head) return false;
    Student* current = head;
    Student* prev = nullptr;

    while (current && current->studentID != studentID) {
        prev = current;
        current = current->next;
    }

    if (!current) return false;

    if (!prev) {
        head = head->next;
    } else {
        prev->next = current->next;
    }
    delete current;
    return true;
}



Student* find_student(Student* head,unsigned long long int studentID){
    Student* temp = head;
    while (temp != nullptr){
        if(temp->studentID == studentID){
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

bool update_student(Student* head,unsigned long long int studentID, string name, int units, float gpa, string security_code){
    Student* temp = find_student(head, studentID);
    if(temp != nullptr){
        temp->name = name;
        temp->units = units;
        temp->gpa = gpa;
        temp->security_code = security_code;
        return true;
    }
    return false;
}

void displayAllRecords(Student* head){
    if(head == nullptr){
        cout << "No records found!" << endl;
        return;
    }
    Student* temp = head;
    while (temp != nullptr){
        cout << "ID: " << temp->studentID 
             << " | Name: " << temp->name 
             << " | Units: " << temp->units 
             << " | GPA: " << temp->gpa 
             << " | Security Code: " << temp->security_code << endl;
        temp = temp->next;
    }
}

int main(){
    bool t = true;
    int S;
    Student* head = nullptr;
    
    while(t)
    {
        cout << "\n1. Add student\n2. Delete student\n3. Find student\n4. Update student\n5. Display all\n6. Exit\nEnter choice: ";
        cin >> S;
        
        switch (S){
        case 1:{
            string name, security_code;
            unsigned long long int studentID, units;
            float gpa;
            cout << "Enter name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter studentID: ";
            cin.clear();
            cin >> studentID;
            cout << "Enter units: ";
            cin.clear();
            cin >> units;
            cout << "Enter gpa: ";
            cin.clear();
            cin >> gpa;
            cout << "Enter security code: ";
            cin.clear();
            cin >> security_code;
            add_student(head, name, studentID, units, gpa, security_code);
            break;
        }
        case 2:{
            unsigned long long int studentID;
            cout << "Enter studentID: ";
            cin >> studentID;
            if(delete_student(head, studentID)){
                cout << "Student deleted successfully!" << endl;
            } else {
                cout << "Student not found!" << endl;
                break;
            }
            break;
        }
        case 3:{
            unsigned long long int studentID;
            cout << "Enter studentID: ";
            cin >> studentID;
            Student* found = find_student(head, studentID);
            if(found != nullptr){
                cout << "Found: " << found->name << endl;
            } else {
                cout << "Student not found!" << endl;
                break;
            }
            break;
        }
        case 4:{
            unsigned long long int studentID, units;
            string name, security_code;
            float gpa;
            cout << "Enter studentID: ";
            cin >> studentID;
            cin.ignore();
            cout << "Enter new name: ";
            getline(cin, name);
            cout << "Enter new units: ";
            cin >> units;
            cout << "Enter new gpa: ";
            cin >> gpa;
            cout << "Enter new security code: ";
            cin >> security_code;
            if(update_student(head, studentID, name, units, gpa, security_code)){
                cout << "Student updated successfully!" << endl;
            } else {
                cout << "Student not found!" << endl;
            }
            break;
        }
        case 5:{
            displayAllRecords(head);
            break;
        }
        case 6:{
            t = false;
            break;
        }
        default:
            cout << "Invalid choice!" << endl;
            break;
        }
    }
    

    while(head != nullptr){
        Student* temp = head;
        head = head->next;
        delete temp;
    }
    
    return 0;
}
