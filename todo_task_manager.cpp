// =====================================================================
//  TO-DO LIST AND TASK MANAGER  (DSA Project)
//  Singly Linked List + Bubble Sort + Linear Search
//  Single-file version: just compile and run this one file.
//  Modules: MOD-01 Creation | MOD-02 Modification | MOD-03 Deletion
//           MOD-04 Sorting  | MOD-05 Display & Filter
// =====================================================================
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
#include <utility>
using namespace std;

// ---------------------------------------------------------------
// Node Structure Definition (Singly Linked List)  -- MOD-01
// ---------------------------------------------------------------
struct Task {
    int         id;
    string title;
    string description;
    int         priority;   // 1 = High, 2 = Medium, 3 = Low
    bool        completed;  // false = Pending, true = Completed
    Task*       next;
};

// ---------------- MOD-01 : Task Creation ----------------
bool isValidTask(const string& title, int priority);
bool addTask(Task*& head, int id, const string& title,
             const string& description, int priority);

// ---------------- MOD-02 : Task Modification ----------------
Task* findTaskById(Task* head, int id);
bool  editTask(Task* head, int id, const string& newTitle,
               const string& newDescription, int newPriority);
bool  markAsCompleted(Task* head, int id);

// ---------------- MOD-03 : Task Deletion ----------------
bool deleteTask(Task*& head, int id);
void freeAllTasks(Task*& head);

// ---------------- MOD-04 : Task Sorting ----------------
void sortByPriority(Task* head);

// ---------------- MOD-05 : Task Display & Filter ----------------
void displayTasks(Task* head);
void searchTask(Task* head, const string& keyword);
void filterByStatus(Task* head, bool completed);

// =====================================================================
// MOD-01 : Task Creation Module
// DSA: Singly Linked List (Insertion at tail)

// Input validation: title must not be empty, priority must be 1..3
bool isValidTask(const string& title, int priority) {
    if (title.empty()) return false;
    if (priority < 1 || priority > 3) return false;
    return true;
}

// Creates a new node and inserts it at the end of the list.
bool addTask(Task*& head, int id, const string& title,
             const string& description, int priority) {
    if (!isValidTask(title, priority)) return false;

    Task* node = new Task;
    node->id          = id;
    node->title       = title;
    node->description = description;
    node->priority    = priority;
    node->completed   = false;
    node->next        = NULL;

    if (head == NULL) {          // empty list
        head = node;
        return true;
    }
    Task* temp = head;
    while (temp->next != NULL)   // go to last node
        temp = temp->next;
    temp->next = node;
    return true;
}

// =====================================================================
// MOD-02 : Task Modification Module
// DSA: Linked List Traversal & Update

// Traverses the list and returns the node with the given id (or NULL).
Task* findTaskById(Task* head, int id) {
    Task* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

// Field updating: title, description and priority.
bool editTask(Task* head, int id, const string& newTitle,
              const string& newDescription, int newPriority) {
    Task* t = findTaskById(head, id);
    if (t == NULL) return false;
    if (!isValidTask(newTitle, newPriority)) return false;

    t->title       = newTitle;
    t->description = newDescription;
    t->priority    = newPriority;
    return true;
}

bool markAsCompleted(Task* head, int id) {
    Task* t = findTaskById(head, id);
    if (t == NULL) return false;
    t->completed = true;
    return true;
}

// =====================================================================
// MOD-03 : Task Deletion Module
// DSA: Linked List Node Deletion (pointer re-linking + heap memory free)

bool deleteTask(Task*& head, int id) {
    if (head == NULL) return false;

    // Case 1: node to delete is the head
    if (head->id == id) {
        Task* toDelete = head;
        head = head->next;          // pointer re-linking
        delete toDelete;            // free heap memory
        return true;
    }

    // Case 2: node is in the middle / end
    Task* prev = head;
    Task* curr = head->next;
    while (curr != NULL && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) return false;   // id not found

    prev->next = curr->next;        // pointer re-linking
    delete curr;                    // free heap memory
    return true;
}

// Frees the whole list (call before program exit to avoid memory leaks).
void freeAllTasks(Task*& head) {
    while (head != NULL) {
        Task* temp = head;
        head = head->next;
        delete temp;
    }
}

// =====================================================================
// MOD-04 : Task Sorting Module
// DSA: Bubble Sort on Linked List (node data swapping)

// Sorts tasks by priority: 1 (High) -> 3 (Low). Stable: equal priorities
// keep their original order.
void sortByPriority(Task* head) {
    if (head == NULL || head->next == NULL) return;

    bool swapped;
    Task* lastSorted = NULL;

    do {
        swapped = false;
        Task* curr = head;

        while (curr->next != lastSorted) {
            if (curr->priority > curr->next->priority) {
                // Node data swapping (links stay untouched)
                swap(curr->id,          curr->next->id);
                swap(curr->title,       curr->next->title);
                swap(curr->description, curr->next->description);
                swap(curr->priority,    curr->next->priority);
                swap(curr->completed,   curr->next->completed);
                swapped = true;
            }
            curr = curr->next;
        }
        lastSorted = curr;
    } while (swapped);
}

// =====================================================================
// MOD-05 : Task Display & Filter Module
// DSA: Linear Search & Conditional Formatting

static string priorityText(int p) {
    switch (p) {
        case 1:  return "High";
        case 2:  return "Medium";
        default: return "Low";
    }
}

static string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

static void printHeader() {
    cout << left
              << setw(5)  << "ID"
              << setw(22) << "Title"
              << setw(10) << "Priority"
              << setw(13) << "Status"
              << "Description\n"
              << string(72, '-') << "\n";
}

// Conditional formatting: status shown as [ ] Pending / [X] Done
static void printTask(const Task* t) {
    cout << left
              << setw(5)  << t->id
              << setw(22) << t->title.substr(0, 20)
              << setw(10) << priorityText(t->priority)
              << setw(13) << (t->completed ? "[X] Done" : "[ ] Pending")
              << t->description << "\n";
}

void displayTasks(Task* head) {
    if (head == NULL) {
        cout << "\nNo tasks available.\n";
        return;
    }
    cout << "\n";
    printHeader();
    for (Task* t = head; t != NULL; t = t->next)
        printTask(t);
}

// Linear search: case-insensitive match on the title.
void searchTask(Task* head, const string& keyword) {
    string key = toLower(keyword);
    bool found = false;

    for (Task* t = head; t != NULL; t = t->next) {
        if (toLower(t->title).find(key) != string::npos) {
            if (!found) { cout << "\n"; printHeader(); }
            printTask(t);
            found = true;
        }
    }
    if (!found) cout << "\nNo task found matching \"" << keyword << "\".\n";
}

// Status filter: Pending (false) / Completed (true)
void filterByStatus(Task* head, bool completed) {
    bool found = false;

    for (Task* t = head; t != NULL; t = t->next) {
        if (t->completed == completed) {
            if (!found) { cout << "\n"; printHeader(); }
            printTask(t);
            found = true;
        }
    }
    if (!found)
        cout << "\nNo " << (completed ? "completed" : "pending") << " tasks.\n";
}

// =====================================================================
// MAIN : menu driver
// =====================================================================
static int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}

static string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

static void printMenu() {
    cout << "\n===== TO-DO LIST & TASK MANAGER =====\n"
              << "1. Add Task\n"
              << "2. Edit Task\n"
              << "3. Mark Task as Completed\n"
              << "4. Delete Task\n"
              << "5. Sort Tasks by Priority\n"
              << "6. Display All Tasks\n"
              << "7. Search Task by Title\n"
              << "8. Show Pending Tasks\n"
              << "9. Show Completed Tasks\n"
              << "0. Exit\n";
}

int main() {
    Task* head   = NULL;
    int   nextId = 1;
    int   choice;

    do {
        printMenu();
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: {
                string title = readLine("Title: ");
                string desc  = readLine("Description: ");
                int pr = readInt("Priority (1=High, 2=Medium, 3=Low): ");
                if (addTask(head, nextId, title, desc, pr)) {
                    cout << "Task added with ID " << nextId << ".\n";
                    nextId++;
                } else {
                    cout << "Invalid input. Title cannot be empty and priority must be 1-3.\n";
                }
                break;
            }
            case 2: {
                int id = readInt("Task ID to edit: ");
                if (findTaskById(head, id) == NULL) {
                    cout << "Task not found.\n";
                    break;
                }
                string title = readLine("New title: ");
                string desc  = readLine("New description: ");
                int pr = readInt("New priority (1=High, 2=Medium, 3=Low): ");
                cout << (editTask(head, id, title, desc, pr)
                                  ? "Task updated.\n"
                                  : "Invalid input. Task not updated.\n");
                break;
            }
            case 3: {
                int id = readInt("Task ID to mark completed: ");
                cout << (markAsCompleted(head, id)
                                  ? "Task marked as completed.\n"
                                  : "Task not found.\n");
                break;
            }
            case 4: {
                int id = readInt("Task ID to delete: ");
                cout << (deleteTask(head, id)
                                  ? "Task deleted.\n"
                                  : "Task not found.\n");
                break;
            }
            case 5:
                sortByPriority(head);
                cout << "Tasks sorted by priority.\n";
                break;
            case 6:
                displayTasks(head);
                break;
            case 7:
                searchTask(head, readLine("Enter title keyword: "));
                break;
            case 8:
                filterByStatus(head, false);
                break;
            case 9:
                filterByStatus(head, true);
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    freeAllTasks(head);   // release heap memory
    return 0;
}
