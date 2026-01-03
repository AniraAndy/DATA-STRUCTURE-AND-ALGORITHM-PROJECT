#include <iostream>
#include <string>
#include <iomanip> // For nice table formatting

using namespace std;

// ==========================================
// 1. DATA STRUCTURES
// ==========================================

struct Project {
    int projectID;
    string studentName;
    string supervisor;
    string topic;
    string submissionDate;
    string status;      // "Completed", "In Progress", "Overdue"
    
    string milestones[5]; // Permanent storage
    int milestoneCount;

    Project* next;
};

// Global Head Pointer for the Linked List
Project* head = NULL;

// Custom Stack for Requirement: "Use Stack for temporary milestone updates" 
struct MilestoneStack {
    string items[5];
    int top;

    MilestoneStack() {
        top = -1;
    }

    bool isFull() { return top == 4; }
    bool isEmpty() { return top == -1; }

    void push(string val) {
        if (!isFull()) {
            items[++top] = val;
            cout << "Milestone added to temporary stack: " << val << endl;
        } else {
            cout << "Stack full! Cannot add more milestones.\n";
        }
    }

    void pop() {
        if (!isEmpty()) {
            cout << "Removed recent milestone: " << items[top--] << endl;
        } else {
            cout << "Nothing to remove.\n";
        }
    }
    
    // Transfer stack contents to the Project's permanent array
    void saveToProject(Project* p) {
        // Stack is LIFO, so we transfer them to array 
        // Note: For simplicity in this assignment, we just dump the stack to the array
        p->milestoneCount = 0;
        for (int i = 0; i <= top; i++) {
            p->milestones[i] = items[i];
            p->milestoneCount++;
        }
    }
};

// ==========================================
// 2. LINKED LIST OPERATIONS
// ==========================================

void addProject(int id, string student, string supervisor, 
                string topic, string date, string status, MilestoneStack* tempStack = NULL) {

    Project* newProject = new Project();
    newProject->projectID = id;
    newProject->studentName = student;
    newProject->supervisor = supervisor;
    newProject->topic = topic;
    newProject->submissionDate = date;
    newProject->status = status;
    newProject->next = NULL;

    // If a stack was used (during manual entry), save milestones
    if (tempStack != NULL) {
        tempStack->saveToProject(newProject);
    } else {
        newProject->milestoneCount = 0; // Default for hardcoded data
    }

    if (head == NULL) {
        head = newProject;
    } else {
        Project* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newProject;
    }
}

// Helper to count nodes (needed for Binary Search)
int getCount() {
    int count = 0;
    Project* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// Helper to get a node at a specific index (for Binary Search/Sorting)
Project* getNodeAt(int index) {
    Project* current = head;
    int count = 0;
    while (current != NULL) {
        if (count == index) return current;
        count++;
        current = current->next;
    }
    return NULL;
}

// ==========================================
// 3. SORTING ALGORITHMS [cite: 38]
// ==========================================

// Bubble Sort on Linked List (Swapping Data)
// We need this because Binary Search ONLY works on sorted lists 
void sortByID() {
    int count = getCount();
    if (count < 2) return;

    for (int i = 0; i < count - 1; i++) {
        Project* current = head;
        for (int j = 0; j < count - i - 1; j++) {
            if (current->projectID > current->next->projectID) {
                // Swap Data (Easier than swapping nodes for this level)
                swap(current->projectID, current->next->projectID);
                swap(current->studentName, current->next->studentName);
                swap(current->supervisor, current->next->supervisor);
                swap(current->topic, current->next->topic);
                swap(current->submissionDate, current->next->submissionDate);
                swap(current->status, current->next->status);
                // Also swap milestones arrays
                swap(current->milestoneCount, current->next->milestoneCount);
                for(int m=0; m<5; m++) swap(current->milestones[m], current->next->milestones[m]);
            }
            current = current->next;
        }
    }
    cout << "Projects sorted by ID successfully.\n";
}

// ==========================================
// 4. SEARCHING ALGORITHMS 
// ==========================================

// Linear Search by Student Name
void linearSearchByName(string name) {
    Project* temp = head;
    bool found = false;
    while (temp != NULL) {
        if (temp->studentName == name) {
            cout << "\n--- Record Found (Linear Search) ---\n";
            cout << "ID: " << temp->projectID << " | Name: " << temp->studentName << endl;
            cout << "Topic: " << temp->topic << " | Status: " << temp->status << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found) cout << "Student not found.\n";
}

// Binary Search by Project ID (Requires Sorted List)
void binarySearchByID(int id) {
    sortByID(); // Ensure list is sorted first
    
    int lower = 0;
    int upper = getCount() - 1;
    bool found = false;

    while (lower <= upper) {
        int mid = lower + (upper - lower) / 2;
        Project* midNode = getNodeAt(mid);

        if (midNode->projectID == id) {
            cout << "\n--- Record Found (Binary Search) ---\n";
            cout << "ID: " << midNode->projectID << " | Name: " << midNode->studentName << endl;
            cout << "Topic: " << midNode->topic << " | Status: " << midNode->status << endl;
            found = true;
            break;
        }
        if (midNode->projectID < id) {
            lower = mid + 1;
        } else {
            upper = mid - 1;
        }
    }
    if (!found) cout << "Project ID not found.\n";
}

// ==========================================
// 5. DISPLAY & MENU
// ==========================================

void displayProjects() {
    Project* temp = head;
    if (temp == NULL) {
        cout << "No projects found.\n";
        return;
    }
    
    cout << "\n" << left << setw(5) << "ID" << setw(15) << "Student" 
         << setw(15) << "Supervisor" << setw(15) << "Status" << setw(15) << "Date" << endl;
    cout << "----------------------------------------------------------------\n";
    
    while (temp != NULL) {
        cout << left << setw(5) << temp->projectID 
             << setw(15) << temp->studentName 
             << setw(15) << temp->supervisor
             << setw(15) << temp->status
             << setw(15) << temp->submissionDate << endl;
        temp = temp->next;
    }
    cout << endl;
}

// Function to handle Adding a New Project with Stack Interaction
void userAddProject() {
    int id;
    string name, sup, topic, date, stat;
    MilestoneStack tempStack; // Using Stack for temp updates 

    cout << "\n--- Add New Project ---\n";
    cout << "Enter Project ID: "; cin >> id;
    cin.ignore(); 
    cout << "Enter Student Name: "; getline(cin, name);
    cout << "Enter Supervisor: "; getline(cin, sup);
    cout << "Enter Topic: "; getline(cin, topic);
    cout << "Enter Date (DD/MM/YYYY): "; getline(cin, date);
    cout << "Enter Status (In Progress/Completed/Overdue): "; getline(cin, stat);

    // Milestone Management via Stack
    char choice;
    do {
        cout << "\nManage Milestones (Stack Op):\n1. Push Milestone\n2. Pop Milestone\n3. Confirm & Save\nChoice: ";
        cin >> choice;
        cin.ignore();
        
        if (choice == '1') {
            string m;
            cout << "Enter Milestone Name: ";
            getline(cin, m);
            tempStack.push(m);
        } else if (choice == '2') {
            tempStack.pop();
        }
    } while (choice != '3');

    addProject(id, name, sup, topic, date, stat, &tempStack);
    cout << "Project Successfully Added!\n";
}

void createSampleData() {
    addProject(101, "Eizlyn", "Dr. Aiman", "Pseudocode", "29/11/2025", "In Progress");
    addProject(105, "Anira", "Dr. Siti", "Stack", "25/07/2025", "Completed");
    addProject(103, "Alvin", "Dr. Lim", "Recursion", "20/06/2025", "Overdue");
    addProject(104, "Illie", "Dr. Farah", "Queues", "10/05/2025", "In Progress");
    addProject(102, "Afeefa", "Dr. Razak", "Search Algo", "18/03/2025", "Completed");
}

int main() {
    createSampleData();
    int choice;

    do {
        cout << "\n=== GRADTRACK SYSTEM ===\n"; // [cite: 10]
        cout << "1. View All Projects\n";
        cout << "2. Add New Project (Stack Demo)\n";
        cout << "3. Search by Name (Linear Search)\n";
        cout << "4. Search by ID (Binary Search)\n";
        cout << "5. Sort by ID\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: displayProjects(); break;
            case 2: userAddProject(); break;
            case 3: {
                string n;
                cout << "Enter Name: "; getline(cin, n);
                linearSearchByName(n);
                break;
            }
            case 4: {
                int id;
                cout << "Enter ID: "; cin >> id;
                binarySearchByID(id);
                break;
            }
            case 5: sortByID(); displayProjects(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}
