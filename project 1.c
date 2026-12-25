/*
 * Student Attendance Tracker using Structures and Files
 * Concepts: structures, functions, pointers, binary file handling
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "attendance.dat"
#define NAME_LEN 40
#define MIN_PERCENT 75.0f

typedef struct {
    int roll;
    char name[NAME_LEN];
    int held;       /* classes conducted */
    int attended;   /* classes present   */
} Student;

/* function prototypes */
void readLine(char *buf, int size);
int readInt(const char *prompt);
float percentage(const Student *s);
int findStudent(int roll, Student *out);
void addStudent(void);
void markAttendance(void);
void printHeader(void);
void printStudent(const Student *s);
void listStudents(int onlyShortage);
void searchStudent(void);

/* Reads one line and removes the newline; extra characters are discarded */
void readLine(char *buf, int size)
{
    int c;
    if (fgets(buf, size, stdin) == NULL)
        exit(0);            /* input closed */
    if (strchr(buf, '\n') != NULL)
        buf[strcspn(buf, "\n")] = '\0';
    else
        while ((c = getchar()) != '\n' && c != EOF)
            ;
}

/* Keeps asking until a whole number is typed */
int readInt(const char *prompt)
{
    char buf[32], extra;
    int value;

    while (1) {
        printf("%s", prompt);
        readLine(buf, sizeof(buf));
        if (sscanf(buf, "%d %c", &value, &extra) == 1)
            return value;
        printf("Please enter a number.\n");
    }
}

float percentage(const Student *s)
{
    if (s->held == 0)
        return 0.0f;
    return 100.0f * s->attended / s->held;
}

/* Returns 1 and fills *out if the roll number exists, else 0 */
int findStudent(int roll, Student *out)
{
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return 0;
    while (!found && fread(out, sizeof(Student), 1, fp) == 1)
        if (out->roll == roll)
            found = 1;
    fclose(fp);
    return found;
}

void addStudent(void)
{
    Student s = {0}, temp;
    FILE *fp;

    s.roll = readInt("Enter roll number: ");
    if (s.roll <= 0) {
        printf("Error: roll number must be positive.\n");
        return;
    }
    if (findStudent(s.roll, &temp)) {
        printf("Error: roll number %d already exists.\n", s.roll);
        return;
    }
    printf("Enter name: ");
    readLine(s.name, NAME_LEN);
    if (s.name[0] == '\0') {
        printf("Error: name cannot be empty.\n");
        return;
    }

    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error: cannot open file.\n");
        return;
    }
    if (fwrite(&s, sizeof(Student), 1, fp) == 1)
        printf("Student added.\n");
    else
        printf("Error: could not save.\n");
    fclose(fp);
}

/* Marks one class for every student and updates each record in place */
void markAttendance(void)
{
    Student s;
    int status;
    FILE *fp = fopen(FILE_NAME, "r+b");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%d - %s\n", s.roll, s.name);
        do {
            status = readInt("  Present? (1 = yes, 0 = no): ");
        } while (status != 0 && status != 1);

        s.held++;
        s.attended += status;
        fseek(fp, -(long)sizeof(Student), SEEK_CUR);
        fwrite(&s, sizeof(Student), 1, fp);
        fseek(fp, 0L, SEEK_CUR);    /* needed before reading again */
    }
    fclose(fp);
    printf("Attendance saved.\n");
}

void printHeader(void)
{
    printf("\n%-6s %-20s %5s %8s %8s\n",
           "Roll", "Name", "Held", "Present", "Percent");
}

void printStudent(const Student *s)
{
    printf("%-6d %-20.20s %5d %8d %7.2f%%\n",
           s->roll, s->name, s->held, s->attended, percentage(s));
}

/* onlyShortage = 0 lists everyone, 1 lists students below 75% */
void listStudents(int onlyShortage)
{
    Student s;
    int count = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printHeader();
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (!onlyShortage || (s.held > 0 && percentage(&s) < MIN_PERCENT)) {
            printStudent(&s);
            count++;
        }
    }
    fclose(fp);
    printf("Students listed: %d\n", count);
}

void searchStudent(void)
{
    Student s;
    int roll = readInt("Enter roll number: ");

    if (findStudent(roll, &s)) {
        printHeader();
        printStudent(&s);
    } else {
        printf("Roll number %d not found.\n", roll);
    }
}

int main(void)
{
    int choice;

    do {
        printf("\n===== ATTENDANCE TRACKER =====\n");
        printf("1. Add student\n2. Mark attendance\n3. View all\n");
        printf("4. Search student\n5. Shortage list\n6. Exit\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
        case 1: addStudent();     break;
        case 2: markAttendance(); break;
        case 3: listStudents(0);  break;
        case 4: searchStudent();  break;
        case 5: listStudents(1);  break;
        case 6: printf("Thank you.\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 6);

    return 0;
}
