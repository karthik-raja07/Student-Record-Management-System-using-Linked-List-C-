// Student Record Management using Linked List
// Author: Karthik Raja
// Language: C++
#include<iostream>
#include<string>
#include<fstream>
using namespace std;
struct Student{
    string name;
    int roll;
    double cgpa;
    Student* next;
};
Student* head=nullptr;
void addStudent(){
    Student* newnode=new Student;
    cout<<"Enter roll.no: ";
    cin>>newnode->roll;
    cout<<"Enter name: ";
    cin>>newnode->name;
    cout<<"Enter cgpa: ";
    cin>>newnode->cgpa;
    newnode->next=NULL;
    ofstream fout("students.txt", ios::app);
    fout << newnode->roll << " "
     << newnode->name << " "
     << newnode->cgpa << endl;
    fout.close();

    if(!head){
        head=newnode;
        return;
    }
    Student* temp=head;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=newnode;
    cout<<"Student added successfully"<<endl;
}
// Loads student records from file into linked list
void loadFromFile() {
    ifstream fin("students.txt");
    if (!fin) return;

    while (true) {
        Student* newnode = new Student;
        fin >> newnode->roll >> newnode->name >> newnode->cgpa;
        if (fin.fail()) {
            delete newnode;
            break;
        }
        newnode->next = NULL;

        if (!head) {
            head = newnode;
        } else {
            Student* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newnode;
        }
    }
    fin.close();
}

void deleteStudent(){
    if(!head){
        cout<<"No student records found!"<<endl;
        return;
    }
    int roll;
    cout<<"Enter Roll number of student to be deleted: ";
    cin>>roll;
    if(roll==head->roll){
        Student* temp=head;
        head=head->next;
        delete temp;
        cout<<"Student deleted successfully"<<endl;
        return;
    }
    Student* curr=head;
    Student* prev=NULL;
    while(curr!=NULL && curr->roll!=roll){
        prev=curr;
        curr=curr->next;
    }
    if(!curr){
        cout<<"Student Not found!"<<endl;
        return;
    }
    prev->next=curr->next;
    delete curr;
    cout<<"Student deleted successfully!"<<endl;    
}
void displayStudents(){
    if(!head){
        cout<<"No student records found!"<<endl;
        return;
    }
    Student* temp=head;
    cout<<"\n Students Record:"<<endl;
    while(temp!=NULL){
        cout<<"ROLL.NO: "<<temp->roll<<" | NAME: "<<temp->name<<" |CGPA: "<<temp->cgpa<<endl;
        temp=temp->next;
    }
}
int main(){
    int choice;
    loadFromFile();
    do {
        cout << "\n--- Student Record Management ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Delete Student\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                deleteStudent();
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    }while (choice != 4);
    return 0;
}
