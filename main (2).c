#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SUBJECTS 3
#define STUDENTS 3  // total number of students

// Structure to store student information
struct Student {
    char firstName[20];
    char lastName[20];
    int id;
    float marks[SUBJECTS];
    float average;
    char grade[10];
};

// Function to calculate average and grade
void calculateGrade(struct Student students[], int i) {
    float sum = 0;
    int allEntered = 1;

    for (int j = 0; j < SUBJECTS; j++) {
        if (students[i].marks[j] < 0)
            allEntered = 0;
        else
            sum += students[i].marks[j];
    }

    if (allEntered) {
        students[i].average = sum / SUBJECTS;
        if (students[i].average >= 85)
            strcpy(students[i].grade, "HD");
        else if (students[i].average >= 75)
            strcpy(students[i].grade, "D");
        else if (students[i].average >= 65)
            strcpy(students[i].grade, "C");
        else if (students[i].average >= 50)
            strcpy(students[i].grade, "P");
        else
            strcpy(students[i].grade, "F");
    } else {
        students[i].average = -1;
        strcpy(students[i].grade, "undefined");
    }
}

// Function to enrol a student
void enrol(struct Student students[], int i) {
    printf("\nEnrol Student %d\n", i + 1);

    printf("Enter First Name: ");
    scanf("%s", students[i].firstName);
    printf("Enter Last Name: ");
    scanf("%s", students[i].lastName);
    printf("Enter Student ID: ");
    scanf("%d", &students[i].id);

    for (int j = 0; j < SUBJECTS; j++) {
        char choice[5];
        printf("Enter mark for Subject %d? (yes/no): ", j + 1);
        scanf("%s", choice);

        if (strcmp(choice, "yes") == 0) {
            printf("Enter mark: ");
            scanf("%f", &students[i].marks[j]);
        } else {
            students[i].marks[j] = -1;
        }
    }

    calculateGrade(students, i);
}

// Custom case-insensitive string compare
int strcasecmp_custom(char a[], char b[]) {
    for (int i = 0; a[i] && b[i]; i++) {
        if (tolower(a[i]) != tolower(b[i]))
            return tolower(a[i]) - tolower(b[i]);
    }
    return 0;
}

// Function to search and update student
void searchUpdate(struct Student students[], int n) {
    char option[10];
    printf("\nSearch by ID or LastName? ");
    scanf("%s", option);

    int found = -1;

    if (strcasecmp_custom(option, "ID") == 0) {
        int sid;
        printf("Enter Student ID: ");
        scanf("%d", &sid);
        for (int i = 0; i < n; i++) {
            if (students[i].id == sid)
                found = i;
        }
    } else {
        char lname[20];
        printf("Enter Last Name: ");
        scanf("%s", lname);
        for (int i = 0; i < n; i++) {
            if (strcasecmp_custom(students[i].lastName, lname) == 0)
                found = i;
        }
    }

    if (found == -1) {
        printf("unfound\n");
        return;
    }

    // Show found record
    printf("\nStudent Found:\n");
    printf("Name: %s %s\nID: %d\nAverage: %.2f\nGrade: %s\n",
           students[found].firstName, students[found].lastName,
           students[found].id, students[found].average, students[found].grade);

    // Ask for update
    char update[5];
    printf("Do you want to update this record? (yes/no): ");
    scanf("%s", update);

    if (strcmp(update, "yes") == 0) {
        printf("Enter new First Name: ");
        scanf("%s", students[found].firstName);
        printf("Enter new Last Name: ");
        scanf("%s", students[found].lastName);
        printf("Enter new ID: ");
        scanf("%d", &students[found].id);

        for (int j = 0; j < SUBJECTS; j++) {
            printf("Enter new mark for Subject %d: ", j + 1);
            scanf("%f", &students[found].marks[j]);
        }

        calculateGrade(students, found);
        printf("Record updated!\n");
    }
}

// Function to print top students
void topStudents(struct Student students[], int n) {
    float highest = 0;

    // Find highest average
    for (int i = 0; i < n; i++) {
        if (students[i].average > highest)
            highest = students[i].average;
    }

    printf("\nTop Students (Average = %.2f):\n", highest);
    for (int i = 0; i < n; i++) {
        if (students[i].average == highest) {
            printf("%s %s (ID: %d) - Grade: %s\n",
                   students[i].firstName, students[i].lastName,
                   students[i].id, students[i].grade);
        }
    }
}

// Main program
int main() {
    struct Student students[STUDENTS];

    for (int i = 0; i < STUDENTS; i++) {
        enrol(students, i);
    }

    searchUpdate(students, STUDENTS);
    topStudents(students, STUDENTS);

    return 0;
}
