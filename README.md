# C-DynaTask Manager 🚀

A robust, CLI-based task management application written in **C**. This project demonstrates advanced programming concepts such as dynamic memory management, binary file persistence, and CRUD (Create, Read, Update, Delete) operations.

## ✨ Key Features

* **Dynamic Memory Allocation:** Uses `malloc` and `realloc` to manage memory on the heap, allowing the task list to grow or shrink infinitely based on usage.
* **Persistent Storage:** Saves and loads tasks using binary file I/O (`tasks.dat`), ensuring your data is preserved even after closing the program.
* **Robust Input Handling:** Includes a custom buffer-clearing mechanism to prevent common `scanf` and `fgets` synchronization issues.
* **Full CRUD Support:**
    * **Create:** Add new tasks with descriptions.
    * **Read:** List all current tasks with their status.
    * **Update:** Mark specific tasks as completed.
    * **Delete:** Remove tasks from the list (automatically re-adjusts memory).

## 🛠️ Technical Concepts Used

* **Structs:** Defining custom data types for tasks.
* **Pointers & Heap Management:** Manual memory control for efficient resource usage. 
* **File I/O:** Reading and writing binary data for speed and structure preservation.
* **Control Structures:** Switch-case menus and loop-driven user interaction.

## 🚀 How to Run

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/jesslores/To-Do-list.git
    ```
2.  **Compile the code:**
    ```bash
    gcc task_manager.c -o task_manager
    ```
3.  **Run the application:**
    ```bash
    ./task_manager
    ```
