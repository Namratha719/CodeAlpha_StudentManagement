/*
 * CodeAlpha C Programming Internship
 * Task 3: Student Management System
 * Menu-driven program using structures + binary file handling.
 * Features: Add, Delete, Update, Search, Display
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "students.dat"
#define TEMPFILE "temp.dat"

typedef struct
{
    int   id;
    char  name[50];
    int   age;
    char  course[30];
    float marks;
} Student;

/* ---------- helper functions ---------- */
void readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    }
}

int readInt(const char *prompt)
{
    char line[64];
    int value;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%d", &value) == 1)
            return value;
        printf("Invalid input. Please enter a number.\n");
    }
}

float readFloat(const char *prompt)
{
    char line[64];
    float value;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%f", &value) == 1)
            return value;
        printf("Invalid input. Please enter a number.\n");
    }
}

/* Returns 1 if a student with this ID exists in the file */
int idExists(int id)
{
    FILE *fp = fopen(FILENAME, "rb");
    Student s;
    if (!fp) return 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.id == id) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

void printHeader(void)
{
    printf("\n%-6s %-25s %-5s %-20s %-6s\n", "ID", "Name", "Age", "Course", "Marks");
    printf("---------------------------------------------------------------\n");
}

void printStudent(const Student *s)
{
    printf("%-6d %-25s %-5d %-20s %-6.2f\n",
           s->id, s->name, s->age, s->course, s->marks);
}

/* ---------- main features ---------- */
void addStudent(void)
{
    Student s;
    s.id = readInt("Enter ID: ");
    if (idExists(s.id)) {
        printf("Error: A student with ID %d already exists.\n", s.id);
        return;
    }
    printf("Enter Name: ");
    readLine(s.name, sizeof(s.name));
    s.age = readInt("Enter Age: ");
    printf("Enter Course: ");
    readLine(s.course, sizeof(s.course));
    s.marks = readFloat("Enter Marks: ");

    FILE *fp = fopen(FILENAME, "ab");
    if (!fp) { printf("Error: Cannot open file.\n"); return; }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Student added successfully!\n");
}

void displayStudents(void)
{
    FILE *fp = fopen(FILENAME, "rb");
    Student s;
    int count = 0;

    if (!fp) { printf("No records found.\n"); return; }

    printHeader();
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printStudent(&s);
        count++;
    }
    fclose(fp);

    if (count == 0) printf("No records found.\n");
    else            printf("\nTotal records: %d\n", count);
}

void searchStudent(void)
{
    int id = readInt("Enter ID to search: ");
    FILE *fp = fopen(FILENAME, "rb");
    Student s;
    int found = 0;

    if (!fp) { printf("No records found.\n"); return; }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.id == id) {
            printHeader();
            printStudent(&s);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Student with ID %d not found.\n", id);
}

void updateStudent(void)
{
    int id = readInt("Enter ID to update: ");
    FILE *fp = fopen(FILENAME, "r+b");
    Student s;
    int found = 0;

    if (!fp) { printf("No records found.\n"); return; }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.id == id) {
            printf("Enter new details (ID cannot be changed):\n");
            printf("Enter Name: ");
            readLine(s.name, sizeof(s.name));
            s.age = readInt("Enter Age: ");
            printf("Enter Course: ");
            readLine(s.course, sizeof(s.course));
            s.marks = readFloat("Enter Marks: ");

            fseek(fp, -(long)sizeof(Student), SEEK_CUR);   /* go back one record */
            fwrite(&s, sizeof(Student), 1, fp);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (found) printf("Record updated successfully!\n");
    else       printf("Student with ID %d not found.\n", id);
}

void deleteStudent(void)
{
    int id = readInt("Enter ID to delete: ");
    FILE *fp = fopen(FILENAME, "rb");
    FILE *temp;
    Student s;
    int found = 0;

    if (!fp) { printf("No records found.\n"); return; }
    temp = fopen(TEMPFILE, "wb");
    if (!temp) { fclose(fp); printf("Error: Cannot create temp file.\n"); return; }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.id == id) found = 1;               /* skip this record */
        else            fwrite(&s, sizeof(Student), 1, temp);
    }
    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename(TEMPFILE, FILENAME);

    if (found) printf("Record deleted successfully!\n");
    else       printf("Student with ID %d not found.\n", id);
}

int main(void)
{
    int choice;

    do
    {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1: addStudent();      break;
            case 2: displayStudents(); break;
            case 3: searchStudent();   break;
            case 4: updateStudent();   break;
            case 5: deleteStudent();   break;
            case 6: printf("Exiting... Goodbye!\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}