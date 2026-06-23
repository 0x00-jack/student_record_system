#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASS_MARK 40    //pass threshold
#define FILE_NAME "students.txt"  //storage location for student record

//this structure groups all details of one student together
//each student will have a name, roll number, and marks, using appropriate data types
struct Student {
    char name[50];  //char datatype with a limit of 50
    int rollNumber;
    float marks;
};

//function declarations
//these tell C that these functions exist before they are used
void addStudent(struct Student **students, int *studentCount);
void displayStudents(struct Student *students, int studentCount);
void modifyStudent(struct Student *students, int studentCount);
void removeStudent(struct Student **students, int *studentCount);
void searchStudent(struct Student *students, int studentCount);
void calculateAverage(struct Student *students, int studentCount);
void sortStudents(struct Student *students, int studentCount);
void saveToFile(struct Student *students, int studentCount);
void loadFromFile(struct Student **students, int *studentCount);
void displayExistingSummary(struct Student *students, int studentCount);
void displayStudentStatus(float marks);
void printStudent(struct Student student);
void clearInputBuffer();
int getValidInteger(char message[]);
float getValidFloat(char message[]);
int findStudentIndex(struct Student *students, int studentCount, int rollNumber);
int isRollNumberUnique(struct Student *students, int studentCount, int rollNumber);

int main() {
    //this pointer will store the list of students
    //it starts as NULL because no memory has been allocated yet
    struct Student *students = NULL;

    //this keeps track of how many students are currently stored
    int studentCount = 0;

    int userChoice;
    char userName[50];

    //to display welcome message
    printf("Welcome to Student Record System\n");

    //ask the user for their name
    printf("Enter your name: ");
    fgets(userName, sizeof(userName), stdin);

    //remove the newline character added by fgets()
    userName[strcspn(userName, "\n")] = '\0';

    //greet the user using their name
    printf("\nGood day, %s! Let's manage student records.\n", userName);

    //load saved student records from the file if the file exists
    //the & symbol is used because the function needs to update the students pointer and studentCount variable
    loadFromFile(&students, &studentCount);

    //show summary only if some records exist in the file
    displayExistingSummary(students, studentCount);

    //main menu loop
    //this loop keeps showing the menu until the user chooses "Exit"
    do {
        printf("\nMENU\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Modify Student\n");
        printf("4. Remove Student\n");
        printf("5. Search Student\n");
        printf("6. Calculate Average Marks\n");
        printf("7. Sort Students by Marks\n");
        printf("8. Exit\n\n");

        userChoice = getValidInteger("Enter your choice: ");

        //conditional statements to call the correct function depending on the user's choice
        if (userChoice == 1) {
            addStudent(&students, &studentCount);
        } else if (userChoice == 2) {
            displayStudents(students, studentCount);
        } else if (userChoice == 3) {
            modifyStudent(students, studentCount);
        } else if (userChoice == 4) {
            removeStudent(&students, &studentCount);
        } else if (userChoice == 5) {
            searchStudent(students, studentCount);
        } else if (userChoice == 6) {
            calculateAverage(students, studentCount);
        } else if (userChoice == 7) {
            sortStudents(students, studentCount);
        } else if (userChoice == 8) {
            printf("Goodbye, %s!\n", userName);
        } else {
            printf("Invalid choice. Please try again.\n");
        }

    } while (userChoice != 8);

    //we'll free the memory that was dynamically allocated
    //this should prevent memory leaks
    free(students);

    return 0;
}

//this function clears unwanted characters from the input area
//it helps prevent letters from disturbing the next input
void clearInputBuffer() {
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

//this function keeps asking until the user enters a valid whole number
int getValidInteger(char message[]) {
    int number;
    int result;

    while (1) {
        printf("%s", message);
        result = scanf("%d", &number);

        if (result == 1) {
            clearInputBuffer();
            return number;
        } else {
            printf("Invalid input. Please enter a valid whole number.\n");
            clearInputBuffer();
        }
    }
}

//this function keeps asking until the user enters a valid number
float getValidFloat(char message[]) {
    float number;
    int result;

    while (1) {
        printf("%s", message);
        result = scanf("%f", &number);

        if (result == 1) {
            clearInputBuffer();
            return number;
        } else {
            printf("Invalid input. Please enter a valid number.\n");
            clearInputBuffer();
        }
    }
}

//this function displays pass or fail status for a student
//it prevents us from repeating the same pass/fail code many times
void displayStudentStatus(float marks) {
    if (marks >= PASS_MARK) {
        printf("Status: Passed\n");
    } else {
        printf("Status: Failed\n");
    }
}

//this function prints one student's full details
//same code is utilized in display, search, and sort functions
void printStudent(struct Student student) {
    printf("Name: %s\n", student.name);
    printf("Roll Number: %d\n", student.rollNumber);
    printf("Marks: %.2f\n", student.marks);
    displayStudentStatus(student.marks);
}

//this function searches for a student by roll number and returns the student's index
//if the student is not found, it returns -1
int findStudentIndex(struct Student *students, int studentCount, int rollNumber) {
    int index;

    for (index = 0; index < studentCount; index++) {
        if (students[index].rollNumber == rollNumber) {
            return index;
        }
    }

    return -1;
}

//this function displays a summary of existing records
//it only displays something if students already exist in the record file
void displayExistingSummary(struct Student *students, int studentCount) {
    int index;
    int passedStudents = 0;
    int failedStudents = 0;

    //if there are no records, do not display anything
    if (studentCount == 0) {
        return;
    }

    //go through all students and count how many passed or failed
    for (index = 0; index < studentCount; index++) {
        if (students[index].marks >= PASS_MARK) {
            passedStudents++;
        } else {
            failedStudents++;
        }
    }

    //this summary will show total number of student and how many students passed and failed
    printf("\nSTUDENT SUMMARY\n");
    printf("Total Number of Students: %d\n", studentCount);
    printf("Total Number of Students Who Passed: %d\n", passedStudents);
    printf("Total Number of Students Who Failed: %d\n", failedStudents);
}

//this function checks whether a roll number already exists
//roll numbers must be unique so that each student can be identified
int isRollNumberUnique(struct Student *students, int studentCount, int rollNumber) {
    if (findStudentIndex(students, studentCount, rollNumber) == -1) {
        return 1;
    }

    return 0;
}

//this function allows the user to add one or more students
//I used a double pointer here because realloc() can change the memory address
void addStudent(struct Student **students, int *studentCount) {
    char continueAdding;

    do {
        struct Student newStudent;

        //input student name
        printf("\nEnter student name: ");
        fgets(newStudent.name, sizeof(newStudent.name), stdin);
        newStudent.name[strcspn(newStudent.name, "\n")] = '\0';

        //input roll number
        newStudent.rollNumber = getValidInteger("Enter roll number: ");

        //check if the roll number already exists
        if (!isRollNumberUnique(*students, *studentCount, newStudent.rollNumber)) {
            printf("Roll number already exists. Student not added.\n");
        } else {
            //input marks
            newStudent.marks = getValidFloat("Enter marks: ");

            //increase the memory size by one student
            //realloc() resizes the existing memory block
            *students = realloc(*students, (*studentCount + 1) * sizeof(struct Student));

            //check if memory allocation failed
            if (*students == NULL) {
                printf("Memory allocation failed.\n");
                exit(1);
            }

            //store the new student at the next available position
            (*students)[*studentCount] = newStudent;

            //increase student count by 1
            (*studentCount)++;

            //automatically save records immediately after adding
            saveToFile(*students, *studentCount);

            printf("Student added successfully. ");
            displayStudentStatus(newStudent.marks);
        }

        //ask if another student should be added immediately
        printf("\nDo you want to add another student? (Y/N): ");
        scanf(" %c", &continueAdding);
        clearInputBuffer();

    } while (continueAdding == 'Y' || continueAdding == 'y');
}

//this function displays all student records
void displayStudents(struct Student *students, int studentCount) {
    int index;

    //if no students exist, show a message and stop the function
    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\nSTUDENT RECORDS\n");

    //loop through all students and print their details
    for (index = 0; index < studentCount; index++) {
        printf("\n#%d\n", index + 1);
        printStudent(students[index]);
    }
}

//this function modifies an existing student record
void modifyStudent(struct Student *students, int studentCount) {
    int rollNumber;
    int studentIndex;

    if (studentCount == 0) {
        printf("\nNo records to modify.\n");
        return;
    }

    //ask for the roll number of the student to modify
    rollNumber = getValidInteger("\nEnter roll number of student to modify: ");

    //search for the student
    studentIndex = findStudentIndex(students, studentCount, rollNumber);

    if (studentIndex != -1) {
        //update name
        printf("Enter new name: ");
        fgets(students[studentIndex].name, sizeof(students[studentIndex].name), stdin);
        students[studentIndex].name[strcspn(students[studentIndex].name, "\n")] = '\0';

        //update marks
        students[studentIndex].marks = getValidFloat("Enter new marks: ");

        //save changes automatically
        saveToFile(students, studentCount);

        printf("Student record modified successfully.\n");
    } else {
        printf("Student with roll number %d not found.\n", rollNumber);
    }
}

//this function removes a student record
void removeStudent(struct Student **students, int *studentCount) {
    int rollNumber;
    int index;
    int removeIndex;
    struct Student *temporaryPointer;

    if (*studentCount == 0) {
        printf("\nNo records to remove.\n");
        return;
    }

    rollNumber = getValidInteger("\nEnter roll number of student to remove: ");

    //find the index of the student to remove
    removeIndex = findStudentIndex(*students, *studentCount, rollNumber);

    if (removeIndex == -1) {
        printf("Student with roll number %d not found.\n", rollNumber);
        return;
    }

    //shift records backward to cover the removed student
    for (index = removeIndex; index < *studentCount - 1; index++) {
        (*students)[index] = (*students)[index + 1];
    }

    //reduce student count
    (*studentCount)--;

    //if no records are left, free the memory
    if (*studentCount == 0) {
        free(*students);
        *students = NULL;
    } else {
        //resize memory to match the new number of students
        temporaryPointer = realloc(*students, (*studentCount) * sizeof(struct Student));

        if (temporaryPointer != NULL) {
            *students = temporaryPointer;
        }
    }

    //save the updated records automatically
    saveToFile(*students, *studentCount);

    printf("Student removed successfully.\n");
}

//this function searches for a student using roll number
void searchStudent(struct Student *students, int studentCount) {
    int rollNumber;
    int studentIndex;

    if (studentCount == 0) {
        printf("\nNo records to search.\n");
        return;
    }

    rollNumber = getValidInteger("\nEnter roll number to search: ");

    //loop through records until the matching roll number is found
    studentIndex = findStudentIndex(students, studentCount, rollNumber);

    if (studentIndex != -1) {
        printf("\nStudent Found\n");
        printStudent(students[studentIndex]);
    } else {
        printf("Student with roll number %d not found.\n", rollNumber);
    }
}

//this function calculates and displays marks summary
void calculateAverage(struct Student *students, int studentCount) {
    int index;
    float totalMarks = 0;
    float averageMarks;

    if (studentCount == 0) {
        printf("\nNo records available to calculate average.\n");
        return;
    }

    //add all students' marks together
    for (index = 0; index < studentCount; index++) {
        totalMarks += students[index].marks;
    }

    //divide total marks by number of students
    averageMarks = totalMarks / studentCount;

    printf("\nMARKS SUMMARY\n");
    printf("Number of Students: %d\n", studentCount);
    printf("Total Marks: %.2f\n", totalMarks);
    printf("Average Marks: %.2f\n", averageMarks);
}

//this function sorts records by marks
//it does not change the original order in memory or file
void sortStudents(struct Student *students, int studentCount) {
    int sortChoice;
    int i;
    int j;
    struct Student temporaryStudent;
    struct Student *sortedStudents;

    if (studentCount == 0) {
        printf("\nNo records available to sort.\n");
        return;
    }

    sortChoice = getValidInteger("\n1. Sort in Ascending Order\n2. Sort in Descending Order\nEnter your choice: ");

    if (sortChoice != 1 && sortChoice != 2) {
        printf("Invalid sorting choice.\n");
        return;
    }

    //create temporary memory for sorted records
    sortedStudents = malloc(studentCount * sizeof(struct Student));

    if (sortedStudents == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    //copy original records into temporary array
    for (i = 0; i < studentCount; i++) {
        sortedStudents[i] = students[i];
    }

    //sort only the temporary array
    for (i = 0; i < studentCount - 1; i++) {
        for (j = i + 1; j < studentCount; j++) {
            if (
                (sortChoice == 1 && sortedStudents[i].marks > sortedStudents[j].marks) ||
                (sortChoice == 2 && sortedStudents[i].marks < sortedStudents[j].marks)
            ) {
                temporaryStudent = sortedStudents[i];
                sortedStudents[i] = sortedStudents[j];
                sortedStudents[j] = temporaryStudent;
            }
        }
    }

    if (sortChoice == 1) {
        printf("\nSTUDENTS SORTED BY MARKS IN ASCENDING ORDER\n");
    } else {
        printf("\nSTUDENTS SORTED BY MARKS IN DESCENDING ORDER\n");
    }

    //display sorted result once
    for (i = 0; i < studentCount; i++) {
        printf("\n#%d\n", i + 1);
        printStudent(sortedStudents[i]);
    }

    //free temporary sorted memory.
    free(sortedStudents);
}

//this function saves all student records to students.txt
void saveToFile(struct Student *students, int studentCount) {
    FILE *filePointer;
    int index;

    //open file in write-mode
    //write mode replaces the old file content with updated records
    filePointer = fopen(FILE_NAME, "w");

    if (filePointer == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    //write each student record to the file.
    for (index = 0; index < studentCount; index++) {
        fprintf(
            filePointer,
            "%s,%d,%.2f\n",
            students[index].name,
            students[index].rollNumber,
            students[index].marks
        );
    }

    //close the file after writing
    fclose(filePointer);
}

//this function loads records from students.txt into memory
void loadFromFile(struct Student **students, int *studentCount) {
    FILE *filePointer;
    struct Student loadedStudent;

    //open file in read mode
    filePointer = fopen(FILE_NAME, "r");

    //if the file does not exist, create it immediately
    if (filePointer == NULL) {
        filePointer = fopen(FILE_NAME, "w");

        if (filePointer == NULL) {
            printf("Error creating student record file.\n");
            return;
        }

        fclose(filePointer);
        return;
    }

    //read records from the file one by one
    while (
        fscanf(
            filePointer,
            "%49[^,],%d,%f\n",
            loadedStudent.name,
            &loadedStudent.rollNumber,
            &loadedStudent.marks
        ) == 3
    ) {
        //allocate space for one more loaded student
        *students = realloc(*students, (*studentCount + 1) * sizeof(struct Student));

        if (*students == NULL) {
            printf("Memory allocation failed.\n");
            fclose(filePointer);
            exit(1);
        }

        //store loaded student in memory
        (*students)[*studentCount] = loadedStudent;

        //increase number of students
        (*studentCount)++;
    }

    //close the file after reading
    fclose(filePointer);
}