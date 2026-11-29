# To-Do List and Task Manager

A console-based task manager written in **C++**, built on a **Singly Linked List**
with **Bubble Sort** (sorting by priority) and **Linear Search** (searching by title).
The project is divided into 5 independent modules, one per team member.

## Modules

| Module ID | Module Name | Member | Primary DSA / Algorithm | Core Deliverables | File |
|-----------|-------------|--------|-------------------------|-------------------|------|
| MOD-01 | Task Creation | Member 1 | Singly Linked List (Insertion) | `addTask()`, Node structure, Input validation | `todo_task_manager.cpp` |
| MOD-02 | Task Modification | Member 2 | Linked List Traversal & Update | `editTask()`, `markAsCompleted()`, Field updating | `todo_task_manager.cpp` |
| MOD-03 | Task Deletion | Member 3 | Linked List Node Deletion | `deleteTask()`, Pointer re-linking, `delete` | `todo_task_manager.cpp` |
| MOD-04 | Task Sorting | Member 4 | Bubble Sort on Linked List | `sortByPriority()`, Node data swapping | `todo_task_manager.cpp` |
| MOD-05 | Task Display & Filter | Member 5 | Linear Search & Conditional Formatting | `displayTasks()`, `searchTask()`, Status filter | `todo_task_manager.cpp` |

## Project Structure

```
todo-task-manager/
├── todo_task_manager.cpp   # Complete program (MOD-01 to MOD-05 + main menu)
└── README.md
```

## Task Node

```cpp
struct Task {
    int id;
    string title;
    string description;
    int priority;     // 1 = High, 2 = Medium, 3 = Low
    bool completed;   // false = Pending, true = Completed
    Task* next;
};
```

## How to Build & Run

```bash
g++ todo_task_manager.cpp -o todo_task_manager
./todo_task_manager        # on Windows: todo_task_manager.exe
```

Or simply open `todo_task_manager.cpp` in Code::Blocks / Dev-C++ / VS Code / any online compiler and press Run.

## Features

- Add tasks with title, description and priority (with input validation)
- Edit tasks and mark them as completed
- Delete tasks (head / middle / last) with proper memory release
- Sort tasks by priority using Bubble Sort
- Display all tasks, search by title (case-insensitive), filter Pending / Completed

## Time Complexity

| Operation | Complexity |
|-----------|-----------|
| Add task (insert at tail) | O(n) |
| Edit / Mark complete / Search | O(n) |
| Delete task | O(n) |
| Sort by priority (Bubble Sort) | O(n²) |
| Display / Filter | O(n) |

## Team

| Member | Module |
|--------|--------|
| Member 1 | MOD-01 Task Creation |
| Member 2 | MOD-02 Task Modification |
| Member 3 | MOD-03 Task Deletion |
| Member 4 | MOD-04 Task Sorting |
| Member 5 | MOD-05 Task Display & Filter |
