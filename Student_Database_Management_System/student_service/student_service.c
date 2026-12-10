#include "student_service.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

static LinkedList* studentsList = NULL;
const char* studentDataFile = "data/studentDataFile.txt";

void initializeStudentService(void) {
    studentsList = loadFromFile(studentDataFile);
    if (studentsList == NULL) {
        studentsList = createLinkedList();
    }
    if (studentsList == NULL) {
        fprintf(stderr, "Error: Unable to initialize student storage.\n");
        exit(EXIT_FAILURE);
    }
}

void cleanupStudentService(void) {
    destroyLinkedList(studentsList);
    studentsList = NULL;
}

void updateDataService(void) {
    saveToFile(studentsList, studentDataFile);
}

void displayAllStudentsService(void) {
    displayLinkedList(studentsList);
}

int integrityCheck(int rollNumber) {
    Node* current = studentsList->head;

    while (current != NULL) {
        if (current->student.rollNumber == rollNumber) {
            return 1; // Student with the given roll number found
        }
        current = current->next;
    }

    return 0; // Student with the given roll number not found
}


bool isValidAge(int age) {
    return (age >= 0 && age <= 120);
}

bool isValidGrade(float grade) {
    return (grade >= 0 && grade <= 100);
}

bool isNumericInput(const char* input) {
    bool hasDigit = false;
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i]) && input[i] != '.' && input[i] != '-') {
            return false;
        }
        if (isdigit(input[i])) {
            hasDigit = true;
        }
    }
    return hasDigit;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void addStudentService(void) {
    Student newStudent;
    printf("Enter Student Name: ");
    scanf(" %49[^\n]", newStudent.name);

    int rollNumber;
    char input[50];
    bool validRollNumber = false; // Flag to control loop
    do {
        printf("Enter Roll Number: ");
        scanf("%49s", input);
        if (!isNumericInput(input)) {
            printf("Error: Invalid input. Please enter a valid roll number.\n");
            continue;
        }
        rollNumber = atoi(input);
        if (integrityCheck(rollNumber)) {
            printf("A student with the same Roll Number already exists. Please try again.\n");
        } else {
            validRollNumber = true; // Set flag to true to exit loop
        }
    } while (!validRollNumber);

    newStudent.rollNumber = rollNumber;

    int age;
    do {
        printf("Enter Age: ");
        scanf("%49s", input);
        if (!isNumericInput(input)) {
            printf("Error: Invalid input. Please enter a valid age.\n");
            continue;
        }
        age = atoi(input);
        if (!isValidAge(age)) {
            printf("Error: Invalid age. Please enter a valid age between 0 and 120.\n");
        }
    } while (!isValidAge(age));

    newStudent.age = age;

    float grade;
    do {
        printf("Enter Grade: ");
        scanf("%49s", input);
        if (!isNumericInput(input)) {
            printf("Error: Invalid input. Please enter a valid grade.\n");
            continue;
        }
        grade = atof(input);
        if (!isValidGrade(grade)) {
            printf("Error: Invalid grade. Please enter a valid grade between 0 and 100.\n");
        }
    } while (!isValidGrade(grade));

    newStudent.grade = grade;

    if (!insertNode(studentsList, &newStudent)) {
        printf("Error: Failed to add student. Memory allocation failed.\n");
        return;
    }
    updateDataService();
    printf("Student added successfully.\n");
}


void searchStudentService(void) {
    int rollNumber;
    printf("Enter Roll Number to search: ");
    scanf("%d", &rollNumber);

    Node* result = findNode(studentsList, rollNumber);
    if (result != NULL) {
        printf("Student Found:\n");
        printf("Name: %s, Roll Number: %d, Age: %d, Grade: %.2f\n",
               result->student.name, result->student.rollNumber, result->student.age, result->student.grade);
    } else {
        printf("Student not found.\n");
    }
}

void updateStudentService(void) {
    int rollNumber;
    printf("Enter Roll Number to update: ");
    scanf("%d", &rollNumber);

    Node* result = findNode(studentsList, rollNumber);
    if (result != NULL) {
        float grade;
        do {
            printf("Enter new Grade (0-100): ");
            if (scanf("%f", &grade) != 1) {
                clearInputBuffer();
                grade = -1.0f;
            }
        } while (!isValidGrade(grade));
        result->student.grade = grade;
        printf("Student information updated.\n");
        updateDataService();
    } else {
        printf("Student not found.\n");
    }
}

void deleteStudentService(void) {
    int rollNumber;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &rollNumber);

    deleteNode(studentsList, rollNumber);
    updateDataService();

}
