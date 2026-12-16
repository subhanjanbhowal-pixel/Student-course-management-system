#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

typedef struct Student
{
    int id;
    char name[50];
    float fees;
    char course[20];
    float marks;
    char result[15];

    struct Student *next;
} Student;

/* Structure used for file storage */
typedef struct
{
    int id;
    char name[50];
    float fees;
    char course[20];
    float marks;
    char result[15];
} StudentData;

/* Safe string input */
void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
    {
        printf("\nInput error!\n");
        exit(1);
    }

    if (strchr(str, '\n') == NULL)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    else
    {
        str[strcspn(str, "\n")] = '\0';
    }
}

/* Integer input */
int readInt()
{
    char input[100], extra;
    int value;

    while (1)
    {
        readLine(input, sizeof(input));

        if (sscanf(input, "%d %c", &value, &extra) == 1)
            return value;

        printf("Enter a valid integer: ");
    }
}

/* Float input */
float readFloat()
{
    char input[100], extra;
    float value;

    while (1)
    {
        readLine(input, sizeof(input));

        if (sscanf(input, "%f %c", &value, &extra) == 1)
            return value;

        printf("Enter a valid number: ");
    }
}

/* Non-empty name input */
void readName(char name[], int size)
{
    do
    {
        readLine(name, size);

        if (strlen(name) == 0)
            printf("Name cannot be empty. Enter again: ");

    } while (strlen(name) == 0);
}

/* Login system */
void login()
{
    char user[30], pass[30];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Enter User ID: ");
    readLine(user, sizeof(user));

    printf("Enter Password: ");
    readLine(pass, sizeof(pass));

    if (strcmp(user, "admin") == 0 &&
        strcmp(pass, "1234") == 0)
    {
        printf("\nLogin Successful!\n");
    }
    else
    {
        printf("\nInvalid User ID or Password!\n");
        exit(0);
    }
}

/* Search for duplicate student ID */
Student *findStudent(Student *head, int id)
{
    while (head != NULL)
    {
        if (head->id == id)
            return head;

        head = head->next;
    }

    return NULL;
}

/* Course selection */
void selectCourse(char course[])
{
    int choice;

    printf("\nAvailable Courses\n");
    printf("1. Data Science (DS)\n");
    printf("2. Artificial Intelligence (AI)\n");
    printf("3. Machine Learning (ML)\n");
    printf("4. Web Development (Web)\n");

    while (1)
    {
        printf("Select Course: ");
        choice = readInt();

        switch (choice)
        {
            case 1:
                strcpy(course, "DS");
                return;

            case 2:
                strcpy(course, "AI");
                return;

            case 3:
                strcpy(course, "ML");
                return;

            case 4:
                strcpy(course, "Web");
                return;

            default:
                printf("Invalid course choice! Try again.\n");
        }
    }
}

/* Automatic result calculation */
void calculateResult(Student *s)
{
    if (s->marks >= 80)
        strcpy(s->result, "Excellent");

    else if (s->marks >= 50)
        strcpy(s->result, "Good");

    else
        strcpy(s->result, "Fail");
}

/* Add student */
void addStudent(Student **head)
{
    Student *newNode, *temp;

    newNode = (Student *)malloc(sizeof(Student));

    if (newNode == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    printf("\nEnter Student ID: ");
    newNode->id = readInt();

    if (newNode->id <= 0)
    {
        printf("Student ID must be positive!\n");
        free(newNode);
        return;
    }

    if (findStudent(*head, newNode->id) != NULL)
    {
        printf("\nStudent ID already exists!\n");
        free(newNode);
        return;
    }

    printf("Enter Student Name: ");
    readName(newNode->name, sizeof(newNode->name));

    printf("Enter Fees: ");
    newNode->fees = readFloat();

    if (newNode->fees < 0)
    {
        printf("Fees cannot be negative!\n");
        free(newNode);
        return;
    }

    selectCourse(newNode->course);

    printf("Enter Marks (0-100): ");
    newNode->marks = readFloat();

    if (newNode->marks < 0 || newNode->marks > 100)
    {
        printf("Invalid marks!\n");
        free(newNode);
        return;
    }

    calculateResult(newNode);

    newNode->next = NULL;

    if (*head == NULL)
    {
        *head = newNode;
    }
    else
    {
        temp = *head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("\nStudent added successfully!\n");
}

/* Display all students */
void displayStudents(Student *head)
{
    Student *temp = head;

    if (head == NULL)
    {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    while (temp != NULL)
    {
        printf("\nStudent ID : %d", temp->id);
        printf("\nName       : %s", temp->name);
        printf("\nFees       : %.2f", temp->fees);
        printf("\nCourse     : %s", temp->course);
        printf("\nMarks      : %.2f", temp->marks);
        printf("\nResult     : %s", temp->result);
        printf("\n-------------------------------------\n");

        temp = temp->next;
    }
}

/* Search student */
void searchStudent(Student *head)
{
    int id;
    Student *temp;

    printf("\nEnter Student ID to search: ");
    id = readInt();

    temp = findStudent(head, id);

    if (temp == NULL)
    {
        printf("\nStudent not found.\n");
        return;
    }

    printf("\nStudent Found!\n");
    printf("ID     : %d\n", temp->id);
    printf("Name   : %s\n", temp->name);
    printf("Fees   : %.2f\n", temp->fees);
    printf("Course : %s\n", temp->course);
    printf("Marks  : %.2f\n", temp->marks);
    printf("Result : %s\n", temp->result);
}

/* Update student */
void updateStudent(Student *head)
{
    int id;
    Student *temp;

    printf("\nEnter Student ID to update: ");
    id = readInt();

    temp = findStudent(head, id);

    if (temp == NULL)
    {
        printf("\nStudent not found.\n");
        return;
    }

    printf("Enter New Name: ");
    readName(temp->name, sizeof(temp->name));

    printf("Enter New Fees: ");
    temp->fees = readFloat();

    if (temp->fees < 0)
    {
        printf("Invalid fees! Update cancelled.\n");
        return;
    }

    selectCourse(temp->course);

    printf("Enter New Marks (0-100): ");
    temp->marks = readFloat();

    if (temp->marks < 0 || temp->marks > 100)
    {
        printf("Invalid marks! Update cancelled.\n");
        return;
    }

    calculateResult(temp);

    printf("\nStudent updated successfully!\n");
}

/* Delete student */
void deleteStudent(Student **head)
{
    int id;
    Student *temp = *head;
    Student *prev = NULL;

    printf("\nEnter Student ID to delete: ");
    id = readInt();

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            if (prev == NULL)
                *head = temp->next;
            else
                prev->next = temp->next;

            free(temp);

            printf("\nStudent deleted successfully!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nStudent not found.\n");
}

/* Save data to file */
void saveData(Student *head)
{
    FILE *fp;
    StudentData data;
    Student *temp = head;

    fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("\nFile cannot be opened!\n");
        return;
    }

    while (temp != NULL)
    {
        data.id = temp->id;
        strcpy(data.name, temp->name);
        data.fees = temp->fees;
        strcpy(data.course, temp->course);
        data.marks = temp->marks;
        strcpy(data.result, temp->result);

        if (fwrite(&data, sizeof(StudentData), 1, fp) != 1)
        {
            printf("\nError saving student data!\n");
            fclose(fp);
            return;
        }

        temp = temp->next;
    }

    fclose(fp);
    printf("\nData saved successfully!\n");
}

/* Load data from file */
void loadData(Student **head)
{
    FILE *fp;
    StudentData data;
    Student *newNode, *last = NULL;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return;

    while (fread(&data, sizeof(StudentData), 1, fp) == 1)
    {
        if (findStudent(*head, data.id) != NULL)
            continue;

        newNode = (Student *)malloc(sizeof(Student));

        if (newNode == NULL)
        {
            printf("\nMemory allocation failed while loading!\n");
            break;
        }

        newNode->id = data.id;
        strcpy(newNode->name, data.name);
        newNode->fees = data.fees;
        strcpy(newNode->course, data.course);
        newNode->marks = data.marks;
        strcpy(newNode->result, data.result);
        newNode->next = NULL;

        if (*head == NULL)
            *head = newNode;
        else
            last->next = newNode;

        last = newNode;
    }

    fclose(fp);
}

/* Count students */
int countStudents(Student *head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}

/* Free allocated memory */
void freeMemory(Student *head)
{
    Student *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/* Main function */
int main()
{
    Student *head = NULL;
    int choice;

    login();

    loadData(&head);

    printf("\nExisting records loaded: %d\n",
           countStudents(head));

    while (1)
    {
        printf("\n\n====================================");
        printf("\n STUDENT COURSE MANAGEMENT SYSTEM");
        printf("\n====================================");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Count Students");
        printf("\n7. Exit");
        printf("\n====================================");

        printf("\nEnter your choice: ");
        choice = readInt();

        switch (choice)
        {
            case 1:
                addStudent(&head);
                saveData(head);
                break;

            case 2:
                displayStudents(head);
                break;

            case 3:
                searchStudent(head);
                break;

            case 4:
                updateStudent(head);
                saveData(head);
                break;

            case 5:
                deleteStudent(&head);
                saveData(head);
                break;

            case 6:
                printf("\nTotal Students: %d\n",
                       countStudents(head));
                break;

            case 7:
                saveData(head);
                freeMemory(head);
                printf("\nThank you for using the system!\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
}