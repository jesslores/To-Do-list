#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASK_LENGTH 256
#define FILE_NAME "tasks.dat"

typedef struct {
    char description[MAX_TASK_LENGTH];
    int completed;
} Task;

Task *tasks = NULL;
int task_count = 0;

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void save_tasks() {
    FILE *file = fopen(FILE_NAME, "wb"); 
    if (file == NULL) {
        printf("Error: Could not save tasks.\n");
        return;
    }

    fwrite(&task_count, sizeof(int), 1, file);
    fwrite(tasks, sizeof(Task), task_count, file);
    fclose(file);
}

void load_tasks() {
    FILE *file = fopen(FILE_NAME, "rb"); 
    if (file == NULL) return; 

    if (fread(&task_count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return;
    }

    tasks = (Task *)realloc(tasks, task_count * sizeof(Task));
    fread(tasks, sizeof(Task), task_count, file);
    fclose(file);
}

void add_task() {
    tasks = (Task *)realloc(tasks, (task_count + 1) * sizeof(Task));
    
    printf("Enter task description: ");
    fgets(tasks[task_count].description, MAX_TASK_LENGTH, stdin);
    tasks[task_count].description[strcspn(tasks[task_count].description, "\n")] = 0;
    
    tasks[task_count].completed = 0;
    task_count++;
    
    save_tasks();
    printf("Task added successfully!\n");
}

// 4. LIST TASKS
void list_tasks() {
    if (task_count == 0) {
        printf("\nYour task list is empty.\n");
        return;
    }
    printf("\n--- CURRENT TASKS ---\n");
    for (int i = 0; i < task_count; i++) {
        printf("%d. [%s] %s\n", i + 1, tasks[i].completed ? "X" : " ", tasks[i].description);
    }
}


void delete_task() {
    if (task_count == 0) return;
    
    int index;
    printf("Enter task number to delete: ");
    if (scanf("%d", &index) != 1) { clear_buffer(); return; }
    clear_buffer();

    if (index < 1 || index > task_count) {
        printf("Invalid number!\n");
        return;
    }


    for (int i = index - 1; i < task_count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    
    task_count--;
    tasks = (Task *)realloc(tasks, task_count * sizeof(Task)); 
    save_tasks();
    printf("Task deleted.\n");
}

void complete_task() {
    int index;
    if (task_count == 0) return;

    printf("Enter task number to mark as complete: ");
    if (scanf("%d", &index) != 1) { clear_buffer(); return; }
    clear_buffer();

    if (index >= 1 && index <= task_count) {
        tasks[index - 1].completed = 1;
        save_tasks();
        printf("Task status updated.\n");
    } else {
        printf("Invalid task number.\n");
    }
}

int main() {
    load_tasks(); 

    int choice;
    while (1) {
        printf("\n=== Task Manager ===\n");
        printf("1. Add Task\n2. List Tasks\n3. Mark Complete\n4. Delete Task\n5. Exit\n");
        printf("Your Choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_buffer();
            continue;
        }
        clear_buffer();

        switch (choice) {
            case 1: add_task(); break;
            case 2: list_tasks(); break;
            case 3: complete_task(); break;
            case 4: delete_task(); break;
            case 5: 
                free(tasks); 
                printf("Goodbye!\n");
                return 0;
            default: printf("Invalid option. Try again.\n");
        }
    }
}