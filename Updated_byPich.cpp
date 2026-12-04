#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Student {
private:
    string studentId;
    string fullName;
    string contact;

public:
    Student() {
        studentId = "N/A";
        fullName = "Anonymous";
        contact = "N/A";
    }

    Student(string id, string name, string phone) {
        studentId = id;
        fullName = name;
        contact = phone;
    }

    string getStudentId() { return studentId; }
    string getFullName() { return fullName; }
    string getContact() { return contact; }

    void displayStudent() {
        cout << "Reported By: " << fullName << " (ID: " << studentId << ")\n";
        cout << "Contact: " << contact << "\n";
    }
};

class ItemNode {
private:
    int id;
    string name;
    string status;
    string location;
    string date;
    Student reporter;
    ItemNode* prev;
    ItemNode* next;

public:
    ItemNode(int itemId, string itemName, string itemStatus,
             string loc = "N/A", string reportDate = "N/A",
             Student stu = Student()) {
        id = itemId;
        name = itemName;
        status = itemStatus;
        location = loc;
        date = reportDate;
        reporter = stu;
        prev = nullptr;
        next = nullptr;
    }

    int getId() { return id; }
    string getName() { return name;}
    string getStatus() { return status; }
    string getLocation() { return location; }
    string getDate() { return date; }
    Student getReporter() { return reporter; }
    ItemNode* getPrev() { return prev; }
    ItemNode* getNext() { return next;}

    void setPrev(ItemNode* prevNode) {
        prev = prevNode;
    }
    void setNext(ItemNode* nextNode) {
        next = nextNode;
    }
};

class ItemDLL {
private:
    ItemNode* head;
    ItemNode* tail;
    int itemCount;
    string listType;
    int itemId;

public:

    ItemDLL(string type = "General", int startId = 101) {
        head = nullptr;
        tail = nullptr;
        itemCount = 0;
        listType = type;
        itemId = startId;
    }

    ~ItemDLL() {
        ItemNode* current = head;
        while (current != nullptr) {
            ItemNode* nextNode = current->getNext();
            delete current;
            current = nextNode;
        }
    }

    void SaveData(ItemNode* item){
        fstream file;
        file.open("FINDORA.csv", ios::app);

        file << item->getId() << ","
             << item->getName() << ","
             << item->getLocation() << ","
             << item->getDate() << ","
             << item->getStatus() << ","
             << item->getReporter().getStudentId() << ","
             << item->getReporter().getFullName() << ","
             << item->getReporter().getContact() << endl;

        file.close();

        cout << "Item automatically saved to CSV!" << endl;
    }

    void ReadData (){
        fstream file;

        string id, name, location, date, status;
        string studentId, fullName, contact;

        file.open("FINDORA.csv", ios::in);

        cout << "\n===== SAVED CAMPUS ITEMS =====\n\n";

        while (getline(file, id, ',')) {

            getline(file, name, ',');
            getline(file, location, ',');
            getline(file, date, ',');
            getline(file, status, ',');
            getline(file, studentId, ',');
            getline(file, fullName, ',');
            getline(file, contact);

            cout << "Item ID: " << id << endl;
            cout << "Item Name: " << name << endl;
            cout << "Location: " << location << endl;
            cout << "Date: " << date << endl;
            cout << "Status: " << status << endl;
            cout << "Student ID: " << studentId << endl;
            cout << "Reported By: " << fullName << endl;
            cout << "Contact: " << contact << endl;
            cout << "--------------------------\n";
        }

        file.close();
    }

    void addItem(string name, string location = "N/A", string date = "N/A", Student stu = Student(), bool showUpdate = true) {
        ItemNode* newNode = new ItemNode(itemId, name, listType, location, date, stu);

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->setNext(newNode);
            newNode->setPrev(tail);
            tail = newNode;
        }
        itemCount++;

        if (showUpdate) {
            cout << "\nItem added successfully! Your Item ID is: [" << itemId << "]\n";
            displayUpdatedList();
        }
        SaveData(newNode);
        itemId++;
    }

    void deleteItem(int id) {
        if (head == nullptr) {
            cout << "\nList is empty. Nothing to delete.\n";
            return;
        }

        ItemNode* current = head;
        while (current != nullptr && current->getId() != id) {
            current = current->getNext();
        }

        if (current == nullptr) {
            cout << "\nItem with ID " << id << " not found.\n";
            return;
        }

        if (current == head && current == tail) {
            head = tail = nullptr;
        } else if (current == head) {
            head = head->getNext();
            head->setPrev(nullptr);
        } else if (current == tail) {
            tail = tail->getPrev();
            tail->setNext(nullptr);
        } else {
            current->getPrev()->setNext(current->getNext());
            current->getNext()->setPrev(current->getPrev());
        }

        delete current;
        itemCount--;
        SaveData(newNode);
        cout << "\nItem deleted successfully!\n";
        displayUpdatedList();
    }
    void searchItem(int id) {
        if (head == nullptr) {
            cout << "\nList is empty. No items to search.\n";
            return;
        }

        ItemNode* current = head;
        while (current != nullptr) {
            if (current->getId() == id) {
                cout << "\n===== ITEM FOUND =====\n\n";
                cout << "ID: " << current->getId() << "\n";
                cout << "Name: " << current->getName() << "\n";
                cout << "Status: " << current->getStatus() << "\n";
                cout << "Location: " << current->getLocation() << "\n";
                cout << "Date: " << current->getDate() << "\n";
                current->getReporter().displayStudent();
                // ------------------------------------------
                return;
            }
            current = current->getNext();
        }

        cout << "\nItem with ID " << id << " not found.\n";
    }

    void displayForward() {
        cout << "\n===== FORWARD DISPLAY =====\n\n";
        if (head == nullptr) {
            cout << "The list is currently empty.\n";
            cout << "Total items: 0\n";
            return;
        }
        ItemNode* current = head;
        while (current != nullptr) {
            cout << "[" << current->getId() << "] " << current->getName() << "\n";
            if (current->getNext() != nullptr) {
                cout << "  |\n";
            }
            current = current->getNext();
        }
        cout << "\nTotal items: " << itemCount << "\n";
    }
    void displayBackward() {
        cout << "\n===== BACKWARD DISPLAY =====\n\n";
        if (tail == nullptr) {
            cout << "The list is currently empty.\n";
            cout << "Total items: 0\n";
            return;
        }

        ItemNode* current = tail;
        while (current != nullptr) {
            cout << "[" << current->getId() << "] " << current->getName() << "\n";
            if (current->getPrev() != nullptr) {
                cout << "  |\n";
            }
            current = current->getPrev();
        }
        cout << "\nTotal items: " << itemCount << "\n";
    }

    void displayUpdatedList() {
        cout << "\n===== UPDATED ITEM LIST =====\n\n";
        if (head == nullptr) {
            cout << "The list is now empty.\n";
            cout << "Total items: 0\n";
            return;
        }

        ItemNode* current = head;
        while (current != nullptr) {
            cout << "[" << current->getId() << "] " << current->getName() << "\n";
            current = current->getNext();
        }
        cout << "\nTotal items: " << itemCount << "\n";
    }

    void findIdHelper(string searchText) {
        if (head == nullptr) {
            cout << "\nThe " << listType << " list is empty.\n";
            return;
        }

        bool found = false;
        ItemNode* current = head;

        cout << "\n--- Matching Items in " << listType << " List ---\n";
        while (current != nullptr) {
            if (current->getName() == searchText || current->getReporter().getStudentId() == searchText) {
                cout << "ID: [" << current->getId() << "] | Name: " << current->getName()
                << " | Student ID: " << current->getReporter().getStudentId() << "\n";
                found = true;
            }
            current = current->getNext();
        }
        if (!found) {
            cout << "No matching item found.\n";
        }
    }
};


int main(){
    return 0;
}
