/* student_mgmt.c
   Simple Student Management System (binary file persistence)
   Compile: gcc -o student_mgmt student_mgmt.c
   Run: ./student_mgmt
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define NAME_LEN 64
#define BRANCH_LEN 32

typedef struct Student {
    int id;
    char name[NAME_LEN];
    int age;
    char branch[BRANCH_LEN];
    float cgpa;
    struct Student *next;
} Student;

Student* load_students(void);
void save_students(Student *head);
Student* create_student_node(int id, const char *name, int age, const char *branch, float cgpa);
void add_student(Student **head);
void display_all(Student *head);
Student* find_by_id(Student *head, int id);
void search_student(Student *head);
void modify_student(Student *head);
void delete_student(Student **head);
void free_list(Student *head);
int get_int_input(const char *prompt);
float get_float_input(const char *prompt);
void get_string_input(const char *prompt, char *buffer, int buflen);
void press_enter_to_continue(void);
void sort_students_by_id(Student **head);

/* Main */
int main(void) {
    Student *head = load_students();
    int choice;

    do {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Modify Student by ID\n");
        printf("5. Delete Student by ID\n");
        printf("6. Sort Students by ID\n");
        printf("7. Save & Exit\n");
        printf("Enter choice: ");
        choice = get_int_input("");

        switch (choice) {
            case 1: add_student(&head); break;
            case 2: display_all(head); break;
            case 3: search_student(head); break;
            case 4: modify_student(head); break;
            case 5: delete_student(&head); break;
            case 6: sort_students_by_id(&head); printf("Sorted by ID.\n"); break;
            case 7:
                save_students(head);
                printf("Saved to file and exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 7);

    free_list(head);
    return 0;
}

/* Load students from DATA_FILE (binary). Returns head pointer (linked list). */
Student* load_students(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        return NULL; /* no file yet */
    }

    Student *head = NULL;
    Student *tail = NULL;
    Student tmp;
    while (fread(&tmp, sizeof(Student) - sizeof(Student*), 1, fp) == 1) {
        /* fread reads only the data fields, not the 'next' pointer */
        Student *node = (Student*)malloc(sizeof(Student));
        if (!node) {
            perror("malloc");
            fclose(fp);
            free_list(head);
            return NULL;
        }
        /* copy fields */
        node->id = tmp.id;
        strncpy(node->name, tmp.name, NAME_LEN);
        node->age = tmp.age;
        strncpy(node->branch, tmp.branch, BRANCH_LEN);
        node->cgpa = tmp.cgpa;
        node->next = NULL;

        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    fclose(fp);
    return head;
}

/* Save entire linked list to binary file (overwrite). */
void save_students(Student *head) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }

    Student *cur = head;
    while (cur) {
        /* write only the data fields (not the pointer) */
        if (fwrite(cur, sizeof(Student) - sizeof(Student*), 1, fp) != 1) {
            perror("fwrite");
            break;
        }
        cur = cur->next;
    }
    fclose(fp);
}

/* Create a new student node (allocated). */
Student* create_student_node(int id, const char *name, int age, const char *branch, float cgpa) {
    Student *s = (Student*)malloc(sizeof(Student));
    if (!s) return NULL;
    s->id = id;
    strncpy(s->name, name, NAME_LEN-1); s->name[NAME_LEN-1] = '\0';
    s->age = age;
    strncpy(s->branch, branch, BRANCH_LEN-1); s->branch[BRANCH_LEN-1] = '\0';
    s->cgpa = cgpa;
    s->next = NULL;
    return s;
}

/* Add student to the end (ensure no duplicate IDs). */
void add_student(Student **head) {
    int id = get_int_input("Enter student ID: ");
    if (find_by_id(*head, id)) {
        printf("A student with ID %d already exists. Aborting add.\n", id);
        return;
    }
    char name[NAME_LEN];
    get_string_input("Enter name: ", name, NAME_LEN);
    int age = get_int_input("Enter age: ");
    char branch[BRANCH_LEN];
    get_string_input("Enter branch: ", branch, BRANCH_LEN);
    float cgpa = get_float_input("Enter CGPA: ");

    Student *node = create_student_node(id, name, age, branch, cgpa);
    if (!node) {
        printf("Memory allocation error.\n");
        return;
    }
    if (!*head) *head = node;
    else {
        Student *t = *head;
        while (t->next) t = t->next;
        t->next = node;
    }
    printf("Student added successfully.\n");
}

/* Display all students in a table. */
void display_all(Student *head) {
    if (!head) {
        printf("No records to display.\n");
        return;
    }
    printf("\n%-6s %-20s %-4s %-12s %-5s\n", "ID", "Name", "Age", "Branch", "CGPA");
    printf("---------------------------------------------------------------\n");
    Student *cur = head;
    while (cur) {
        printf("%-6d %-20s %-4d %-12s %-5.2f\n", cur->id, cur->name, cur->age, cur->branch, cur->cgpa);
        cur = cur->next;
    }
}

/* Find student by ID. */
Student* find_by_id(Student *head, int id) {
    Student *cur = head;
    while (cur) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

/* Search and display a student. */
void search_student(Student *head) {
    int id = get_int_input("Enter ID to search: ");
    Student *s = find_by_id(head, id);
    if (!s) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    printf("Found: ID=%d, Name=%s, Age=%d, Branch=%s, CGPA=%.2f\n", s->id, s->name, s->age, s->branch, s->cgpa);
}

/* Modify student fields by ID. */
void modify_student(Student *head) {
    int id = get_int_input("Enter ID to modify: ");
    Student *s = find_by_id(head, id);
    if (!s) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    printf("Leave blank (press Enter) to keep current value.\n");

    char buf[128];
    printf("Current name: %s\n", s->name);
    get_string_input("New name: ", buf, sizeof(buf));
    if (strlen(buf)) strncpy(s->name, buf, NAME_LEN-1);

    printf("Current age: %d\n", s->age);
    printf("New age (0 to keep): ");
    int newAge = get_int_input("");
    if (newAge > 0) s->age = newAge;

    printf("Current branch: %s\n", s->branch);
    get_string_input("New branch: ", buf, sizeof(buf));
    if (strlen(buf)) strncpy(s->branch, buf, BRANCH_LEN-1);

    printf("Current CGPA: %.2f\n", s->cgpa);
    printf("New CGPA (-1 to keep): ");
    float newCgpa = get_float_input("");
    if (newCgpa >= 0.0f) s->cgpa = newCgpa;

    printf("Student updated.\n");
}

/* Delete student by ID. */
void delete_student(Student **head) {
    if (!*head) { printf("No records.\n"); return; }
    int id = get_int_input("Enter ID to delete: ");
    Student *cur = *head, *prev = NULL;
    while (cur && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    if (!prev) *head = cur->next;
    else prev->next = cur->next;
    free(cur);
    printf("Student deleted.\n");
}

/* Free list memory. */
void free_list(Student *head) {
    Student *cur = head;
    while (cur) {
        Student *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
}

/* Safe integer input: reads a line and parses int */
int get_int_input(const char *prompt) {
    char buf[128];
    if (prompt && strlen(prompt)) printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    /* trim newline */
    char *p = strchr(buf, '\n');
    if (p) *p = '\0';
    if (strlen(buf) == 0) return 0;
    return atoi(buf);
}

/* Safe float input */
float get_float_input(const char *prompt) {
    char buf[128];
    if (prompt && strlen(prompt)) printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return -1.0f;
    char *p = strchr(buf, '\n');
    if (p) *p = '\0';
    if (strlen(buf) == 0) return -1.0f;
    return (float)atof(buf);
}

/* String input trimmed; buffer always null-terminated */
void get_string_input(const char *prompt, char *buffer, int buflen) {
    printf("%s", prompt);
    if (!fgets(buffer, buflen, stdin)) {
        buffer[0] = '\0';
        return;
    }
    char *p = strchr(buffer, '\n');
    if (p) *p = '\0';
}

/* Sort linked list using simple bubble sort by swapping data fields */
void sort_students_by_id(Student **head) {
    if (!*head || !(*head)->next) return;
    int swapped;
    do {
        swapped = 0;
        Student *a = *head;
        while (a->next) {
            if (a->id > a->next->id) {
                /* swap fields except next pointer */
                int id_tmp = a->id;
                char name_tmp[NAME_LEN]; strncpy(name_tmp, a->name, NAME_LEN);
                int age_tmp = a->age;
                char branch_tmp[BRANCH_LEN]; strncpy(branch_tmp, a->branch, BRANCH_LEN);
                float cgpa_tmp = a->cgpa;

                a->id = a->next->id;
                strncpy(a->name, a->next->name, NAME_LEN);
                a->age = a->next->age;
                strncpy(a->branch, a->next->branch, BRANCH_LEN);
                a->cgpa = a->next->cgpa;

                a->next->id = id_tmp;
                strncpy(a->next->name, name_tmp, NAME_LEN);
                a->next->age = age_tmp;
                strncpy(a->next->branch, branch_tmp, BRANCH_LEN);
                a->next->cgpa = cgpa_tmp;

                swapped = 1;
            }
            a = a->next;
        }
    } while (swapped);
}

void press_enter_to_continue(void) {
    printf("Press Enter to continue...");
    while (getchar() != '\n'); /* flush until newline */
}