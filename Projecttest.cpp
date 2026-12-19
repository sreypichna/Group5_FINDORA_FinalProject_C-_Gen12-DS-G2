#include <iostream>
#include <string>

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
    string getStudentId() {
        return studentId;
    }
    string getFullName() {
        return fullName;
    }
    string getContact() {
        return contact;
    }
    void displayStudent() {
        cout << "Reported By: " << fullName << " (ID: " << studentId << ")\n";
        cout << "Contact: " << contact << "\n";
    }
};
class ItemNode {
private:
    string id;
    string name;
    string status;
    string Type;
    string location;
    string date;
    string Category;
    string Brand;
    string Color;
    string Features;
    string Material;
    string historyLog;
    Student reporter;
    ItemNode* prev;
    ItemNode* next;

public:

    ItemNode(string itemId, string itemName, string itemType,
             string loc = "N/A", string reportDate = "N/A", string Cate = "Others", string brand = "N/A",
             string col = "N/A", string Feature = "N/A", string Mat = "N/A", Student stu = Student()) {
        id = itemId;
        name = itemName;
        status = "Active";
        Type = itemType;
        location = loc;
        date = reportDate;
        Category = Cate;
        Brand = brand;
        Color = col;
        Features = Feature;
        Material = Mat;
        historyLog = "Reported as " + itemType + " on " + reportDate + " at " + loc;
        reporter = stu;
        prev = nullptr;
        next = nullptr;

    }
    string getId() {
        return id;
    }
    string getName() {
        return name;
    }
    string getStatus() {
        return status;
    }
    string getLocation() {
        return location;
    }
    string getDate() {
        return date;
    }
    string getCategory() {
        return Category;
    }
    string getBrand() {
        return Brand;
    }
    string getColor() {
        return Color;
    }
    string getFeatures() {
        return Features;
    }
    string getMaterial() {
        return Material;
    }
    string getType() {
        return Type;
    }

    Student getReporter() {
        return reporter;
    }
    ItemNode* getPrev() {
        return prev;
    }
    ItemNode* getNext() {
        return next;
    }
    void setPrev(ItemNode* prevNode) {
        prev = prevNode;
    }
    void setNext(ItemNode* nextNode) {
        next = nextNode;
    }
    void setCategory(string newCategory) {
        Category = newCategory;
        addHistoryNote("Staff updated category to: " + newCategory);
    }
    string getHistoryLog() {
        return historyLog;
    }

    void addHistoryNote(string note) {
        historyLog += "\n -> " + note;
    }

    void archiveItem(string note = "Item claimed/resolved") {
        status = "Archived";
        addHistoryNote(note);
    }

};
class ItemDLL {
private:
    ItemNode* head;
    ItemNode* tail;
    int itemCount;
    string listType;
    int num;

    string generateId() {
        string prefix = (listType == "Found") ? "F" : "L";
        string numStr = to_string(num);
        while (numStr.length() < 3) {
            numStr = "0" + numStr;
        }
        num++;
        return prefix + numStr;
    }


public:
    ItemNode* findNodeById(string id) {
        ItemNode* current = head;
        while (current != nullptr) {
            if (current->getId() == id) {
                return current;
            }
            current = current->getNext();
        }
        return nullptr;
    }

    ItemDLL(string type = "lost") {
        head = nullptr;
        tail = nullptr;
        itemCount = 0;
        listType = type;
        num = 1;
    }

    ~ItemDLL() {
        ItemNode* current = head;
        while (current != nullptr) {
            ItemNode* nextNode = current->getNext();
            delete current;
            current = nextNode;
        }
    }

    void addItem(string name, string location = "N/A", string date = "N/A",
                 string category = "Others", string brand = "N/A", string color = "N/A",
                 string features = "N/A", string material = "N/A",
                 Student stu = Student(), bool showUpdate = true) {

        string itemId = generateId();
        ItemNode* newNode = new ItemNode(itemId, name, listType, location, date,
                                         category, brand, color, features, material, stu);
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
    }

    void deleteItem(string id) {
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

        cout << "\nItem deleted successfully!\n";
        displayUpdatedList();
    }
    void searchItem(string name) {
        if (head == nullptr) {
            cout << "\nList is empty. No items to search.\n";
            return;
        }

        ItemNode* current = head;
        while (current != nullptr) {
            if (current->getName()  == name) {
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

        cout << "\nItem with Name " << name << " not found.\n";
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
    void manageItemsByCategory(ItemDLL& foundList) {
        string categories[5] = {
            "Electronics",
            "Personal Belongings",
            "School Supplies",
            "Clothing",
            "Others"
        };
        int choice;

        while (true) {
            cout << "\n===== Manage Items By Category =====\n";
            for (int i = 0; i < 5; i++) {
                cout << i + 1 << ". " << categories[i] << "\n";
            }
            cout << "0. Back\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 0) {
                return;
            } else if (choice >= 1 && choice <= 5) {
                showCategoryItems(categories[choice - 1], foundList);
            } else {
                cout << "Invalid choice! Choose again.\n";
            }
        }
    }

    void showCategoryItems(string Category, ItemDLL& foundList) {
        string categories[5] = {
            "Electronics",
            "Personal Belongings",
            "School Supplies",
            "Clothing",
            "Others"
        };
        int choice;

        while (true) {
            cout << "\n===== " << Category << " Items =====\n";

            cout << "--- ACTIVE LOST ITEMS ---\n";
            ItemNode* current = head;
            bool foundLost = false;
            while (current != nullptr) {
                if (current->getCategory() == Category && current->getStatus() == "Active") {
                    cout << "[" << current->getId() << "] " << current->getName()
                         << " | Location: " << current->getLocation()
                         << " | Date: " << current->getDate() << "\n";
                    foundLost = true;
                }
                current = current->getNext();
            }
            if (!foundLost) {
                cout << "No active lost items in this category.\n";
            }

            cout << "\n--- ACTIVE FOUND ITEMS ---\n";
            ItemNode* currentFound = foundList.head;
            bool foundAny = false;
            while (currentFound != nullptr) {
                if (currentFound->getCategory() == Category && currentFound->getStatus() == "Active") {
                    cout << "[" << currentFound->getId() << "] " << currentFound->getName()
                         << " | Location: " << currentFound->getLocation()
                         << " | Date: " << currentFound->getDate() << "\n";
                    foundAny = true;
                }
                currentFound = currentFound->getNext();
            }
            if (!foundAny) {
                cout << "No active found items in this category.\n";
            }

            cout << "\nOptions:\n";
            cout << "1. View Item Detail\n";
            cout << "2. View Item History\n";
            cout << "3. Archive an Item (Mark Claimed/Resolved)\n";
            cout << "4. View Archived Items in " << Category << "\n";
            cout << "5. Assign / Move Item to Another Category\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 0) {
                return;
            } else if (choice == 1) {
                string id;
                cout << "Enter Item ID: ";
                cin >> id;
                ItemNode* item = findNodeById(id);
                if (item == nullptr) item = foundList.findNodeById(id);

                if (item != nullptr && item->getCategory() == Category && item->getStatus() == "Active") {
                    showSelectedItemDetail(item);
                } else {
                    cout << "Active item not found in this category.\n";
                }
            } else if (choice == 2) {
                string id;
                cout << "Enter Item ID: ";
                cin >> id;
                ItemNode* item = findNodeById(id);
                if (item == nullptr) item = foundList.findNodeById(id);

                if (item != nullptr && item->getCategory() == Category) {
                    showSelectedItemHistory(item);
                } else {
                    cout << "Item not found in this category.\n";
                }
            } else if (choice == 3) {
                string id;
                cout << "Enter Item ID to archive: ";
                cin >> id;
                ItemNode* item = findNodeById(id);
                if (item == nullptr) item = foundList.findNodeById(id);

                if (item != nullptr && item->getCategory() == Category && item->getStatus() == "Active") {
                    item->archiveItem("Archived from " + Category + " menu.");
                    cout << "Item [" << id << "] moved to archive!\n";
                } else {
                    cout << "Active item not found in this category.\n";
                }
            } else if (choice == 4) {
                showArchivedCategoryItems(Category, foundList);
            } else if (choice == 5) {
                string id;
                int newCatChoice;
                cout << "Enter Item ID to assign/move: ";
                cin >> id;
                ItemNode* item = findNodeById(id);
                if (item == nullptr) item = foundList.findNodeById(id);

                if (item != nullptr && item->getCategory() == Category && item->getStatus() == "Active") {
                    cout << "\nSelect New Category for [" << item->getId() << "] " << item->getName() << ":\n";
                    for (int i = 0; i < 5; i++) {
                        cout << i + 1 << ". " << categories[i] << "\n";
                    }
                    cout << "Enter choice (1-5): ";
                    cin >> newCatChoice;

                    if (newCatChoice >= 1 && newCatChoice <= 5) {
                        item->setCategory(categories[newCatChoice - 1]);
                        cout << "Item moved to " << categories[newCatChoice - 1] << "!\n";
                    } else {
                        cout << "Invalid category choice.\n";
                    }
                } else {
                    cout << "Active item not found in this category.\n";
                }
            } else {
                cout << "Invalid choice!\n";
            }
        }
    }

    void showArchivedCategoryItems(string Category, ItemDLL& foundList) {
        int choice;
        while (true) {
            cout << "\n===== ARCHIVED " << Category << " ITEMS =====\n";
            bool found = false;

            ItemNode* current = head;
            while (current != nullptr) {
                if (current->getCategory() == Category && current->getStatus() == "Archived") {
                    cout << "[" << current->getId() << "] " << current->getName() << " (Lost - Archived)\n";
                    found = true;
                }
                current = current->getNext();
            }

            ItemNode* currentFound = foundList.head;
            while (currentFound != nullptr) {
                if (currentFound->getCategory() == Category && currentFound->getStatus() == "Archived") {
                    cout << "[" << currentFound->getId() << "] " << currentFound->getName() << " (Found - Archived)\n";
                    found = true;
                }
                currentFound = currentFound->getNext();
            }

            if (!found) {
                cout << "No archived items in this category.\n";
                return;
            }

            cout << "\n1. View Archived Item Detail\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 0) {
                return;
            } else if (choice == 1) {
                string id;
                cout << "Enter Archived Item ID: ";
                cin >> id;
                ItemNode* item = findNodeById(id);
                if (item == nullptr) item = foundList.findNodeById(id);

                if (item != nullptr && item->getCategory() == Category && item->getStatus() == "Archived") {
                    showArchivedItemDetail(item);
                } else {
                    cout << "Archived item not found in this category.\n";
                }
            } else {
                cout << "Invalid choice!\n";
            }
        }
    }

    void showSelectedItemDetail(ItemNode* item) {
        if (item == nullptr) return;
        cout << "==========================================\n";
        cout << "               ITEM DETAILS               \n";
        cout << "==========================================\n";
        cout << "Item ID          : " << item->getId() << "\n";
        cout << "Item Name        : " << item->getName() << "\n";
        cout << "Category         : " << item->getCategory() << "\n";
        cout << "Type             : " << item->getType() << "\n";
        cout << "Color            : " << item->getColor() << "\n";
        cout << "Brand            : " << item->getBrand() << "\n";
        cout << "Material         : " << item->getMaterial() << "\n";
        cout << "Special Features : " << item->getFeatures() << "\n";
        cout << "Location         : " << item->getLocation() << "\n";
        cout << "Date             : " << item->getDate() << "\n";
        cout << "Status           : " << item->getStatus() << "\n";
        item->getReporter().displayStudent();
        cout << "==========================================\n";
    }

    void showSelectedItemHistory(ItemNode* item) {
        if (item == nullptr) return;
        cout << "\n===== ITEM HISTORY [" << item->getId() << " - " << item->getName() << "] =====\n";
        cout << item->getHistoryLog() << "\n";
        cout << "==========================================\n";
    }

    void showArchivedItemDetail(ItemNode* item) {
        if (item == nullptr) return;
        cout << "\n===== ARCHIVED ITEM DETAILS =====\n";
        showSelectedItemDetail(item);
        cout << "--- Archive History ---\n";
        cout << item->getHistoryLog() << "\n";
        cout << "=================================\n";
    }
};

