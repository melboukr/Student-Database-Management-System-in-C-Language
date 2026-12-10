#ifndef STUDENT_SERVICE_H
#define STUDENT_SERVICE_H

#include "../utils/linked_list.h"
#include "../utils/file_handler.h"

// Initialize the Student service
void initializeStudentService(void);

// Cleanup resources used by the Student service
void cleanupStudentService(void);

// Add a new student to the database
void addStudentService(void);

// Display all students in the database
void displayAllStudentsService(void);

// Search for a student by roll number
void searchStudentService(void);

// Update student information
void updateStudentService(void);

// Delete a student from the database
void deleteStudentService(void);

// update database
void updateDataService(void);

void clearInputBuffer(void);

#endif // STUDENT_SERVICE_H
