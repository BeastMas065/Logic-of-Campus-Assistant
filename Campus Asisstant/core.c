#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define TIMETABLE_FILE "timetable.txt"
#define FACULTY_FILE   "faculty.txt"

struct Student
{
    int roll;
    char name[50];
    char dept[20];
    int year;
};
struct Timetable
{
    char section;
    char day[20];
    char sub1[30];
    char sub2[30];
    char sub3[30];
    char sub4[30];
    char sub5[30];
    char sub6[30];
};
struct Faculty
{
    char section;
    char subject[30];
    char name[30];
};

void studentMenu();
void timetableMenu();
void facultyInfo();
void addStudent();
void viewStudent();
void listStudents();
void rulesInfo();


int main() 
{
    int choice;

    while (1) 
    {
        printf("\n==============================\n");
        printf(" SMART CAMPUS SOFTWARE\n");
        printf("==============================\n");
        printf("1. Student Management\n");
        printf("2. Timetable\n");
        printf("3. Faculty Information\n");
        printf("4. Campus Rules\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1: studentMenu(); break;
            case 2: timetableMenu(); break;
            case 3: facultyInfo(); break;
            case 4: rulesInfo(); break;
            case 5: 
                printf("Exiting software...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}

void studentMenu() 
{
    int ch;

    printf("\n--- Student Management ---\n");
    printf("1. Add Student\n");
    printf("2. View Student by Roll\n");
    printf("3. List All Students\n");
    printf("4. Back\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    switch (ch) 
    {
        case 1: addStudent(); break;
        case 2: viewStudent(); break;
        case 3: listStudents(); break;
        case 4: return;
        default: printf("Invalid option\n");
    }
}

void addStudent()
{
    FILE *fp;
    struct Student s;

    fp = fopen(STUDENT_FILE, "a");
    if (fp == NULL)
    {
        printf("Unable to open student file!\n");
        return;
    }

    printf("Roll: ");
    if (scanf("%d", &s.roll) != 1)
    {
        printf("Invalid roll number!\n");
        fclose(fp);
        return;
    }

    printf("Name: ");
    scanf("%49s", s.name);

    printf("Department: ");
    scanf("%19s", s.dept);

    printf("Year: ");
    if (scanf("%d", &s.year) != 1)
    {
        printf("Invalid year!\n");
        fclose(fp);
        return;
    }

    fprintf(fp, "%d %s %s %d\n", s.roll, s.name, s.dept, s.year);
    fclose(fp);
    printf("Student added successfully!\n");
}

void viewStudent()
{
    FILE *fp;
    struct Student s;
    int roll, found = 0;

    printf("Enter roll number: ");
    if (scanf("%d", &roll) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    fp = fopen(STUDENT_FILE, "r");
    if (fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }

    while (fscanf(fp, "%d %s %s %d",
                  &s.roll, s.name, s.dept, &s.year) == 4)
    {
        if (s.roll == roll)
        {
            printf("\nName : %s\nDept : %s\nYear : %d\n",
                   s.name, s.dept, s.year);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");

    fclose(fp);
}

void listStudents()
{
    FILE *fp;
    struct Student s;

    fp = fopen(STUDENT_FILE, "r");
    if (fp == NULL)
    {
        printf("No student records.\n");
        return;
    }

    printf("\nRoll | Name | Dept | Year\n");
    printf("--------------------------\n");

    while (fscanf(fp, "%d %s %s %d",
                  &s.roll, s.name, s.dept, &s.year) == 4)
    {
        printf("%d | %s | %s | %d\n",
               s.roll, s.name, s.dept, s.year);
    }

    fclose(fp);
}

void timetableMenu()
{
    FILE *fp;
    struct Timetable t;
    char section;
    int found = 0;

    printf("\nEnter Section (A/B/C): ");
    scanf(" %c", &section);

    fp = fopen(TIMETABLE_FILE, "r");
    if (fp == NULL)
    {
        printf("Timetable file not found!\n");
        return;
    }

    printf("\n--- TIMETABLE (Section %c) ---\n", section);

    while (fscanf(fp, " %c %s %s %s %s %s %s %s", &t.section, t.day, t.sub1, t.sub2, t.sub3, t.sub4, t.sub5, t.sub6) == 8)
    {
        if (t.section == section || t.section == section + 32)
        {
            printf("%s : %s | %s | %s | %s | %s | %s\n",
                   t.day, t.sub1, t.sub2, t.sub3, t.sub4, t.sub5, t.sub6);
            found = 1;
        }
    }

    if (!found)
        printf("No timetable found for this section.\n");

    fclose(fp);
}

void facultyInfo()
{
    FILE *fp;
    struct Faculty f;
    char section;
    int found = 0;

    printf("\nEnter Section (A/B/C): ");
    scanf(" %c", &section);

    fp = fopen(FACULTY_FILE, "r");
    if (fp == NULL)
    {
        printf("Faculty file not found!\n");
        return;
    }

    printf("\n--- FACULTY DETAILS (Section %c) ---\n", section);

    while (fscanf(fp, " %c %s %s",
                  &f.section, f.subject, f.name) == 3)
    {
        if (f.section == section || f.section == section + 32)
        {
            printf("%s : %s\n", f.subject, f.name);
            found = 1;
        }
    }

    if (!found)
        printf("No faculty data found for this section.\n");

    fclose(fp);
}

void rulesInfo()
{
    printf("\n==============================\n");
    printf("        CAMPUS RULES\n");
    printf("==============================\n");

    printf("1. Student ID card must be carried at all times.\n");
    printf("2. Maintain discipline inside classrooms.\n");
    printf("3. Mobile phones are restricted during lectures.\n");
    printf("4. Ragging is strictly prohibited.\n");
    printf("5. Follow dress code on campus.\n");
    printf("6. Respect faculty and fellow students.\n");
}
