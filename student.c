#include <stdio.h>
#include "student.h"


//Add a new student
void add_student(Student *list, int *count)
{
    int id;

    if (*count == MAX_STUDENTS) {
        printf("List is full!\n");
        return;
    }

    printf("ID: ");
    if (scanf("%d", &id) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        printf("Invalid ID.\n");
        return;
    }

    if (find_student(list, *count, id) != NULL) {
        printf("ID already exists!\n");
        return;
    }

    Student *s = list + *count;

    s->id = id;

    printf("Name: ");
    if (scanf(" %49[^\n]", s->name) != 1) {
        printf("Invalid name.\n");
        return;
    }

    for (int i = 0; i < NUM_GRADES; i++) {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);

    (*count)++;

    printf("Student added.\n");
}


//Read and validate one grade
float read_grade(int number)
{
    float grade;

    while (1) {
        printf("Grade %d: ", number);

        if (scanf("%f", &grade) != 1) {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            printf("Invalid input. Enter a number.\n");
            continue;
        }

        if (grade < 0 || grade > 100) {
            printf("Grade must be between 0 and 100.\n");
            continue;
        }

        return grade;
    }
}


//Calculate the average
float compute_average(const Student *s)
{
    float sum = 0;

    for (int i = 0; i < NUM_GRADES; i++) {
        sum += s->grades[i];
    }

    return sum / NUM_GRADES;
}


//Print one student
void print_student(const Student *s)
{
    printf("%-6d %-24s %6.1f %6.1f %6.1f avg: %6.2f\n",
           s->id,
           s->name,
           s->grades[0],
           s->grades[1],
           s->grades[2],
           s->average);
}


//Print all students using pointer arithmetic
void print_all(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    printf("\nID     Name                     G1     G2     G3     Average\n");

    for (const Student *p = list; p < list + count; p++) {
        print_student(p);
    }
}


//Find a student by ID
Student *find_student(Student *list, int count, int id)
{
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            return &list[i];
        }
    }

    return NULL;
}


//Swap two students
void swap_students(Student *a, Student *b)
{
    Student temp = *a;

    *a = *b;
    *b = temp;
}


//Sort students by average (descending)
void sort_by_average(Student *list, int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            if (list[j].average < list[j + 1].average) {
                swap_students(&list[j], &list[j + 1]);
            }
        }
    }
}


//Update student grades
void update_grades(Student *s)
{
    for (int i = 0; i < NUM_GRADES; i++) {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);

    printf("Grades updated.\n");
}


//Delete a student
int delete_student(Student *list, int *count, int id)
{
    Student *target = find_student(list, *count, id);

    if (target == NULL) {
        return 0;
    }

    Student *p = target;

    while (p < list + *count - 1) {
        *p = *(p + 1);
        p++;
    }

    (*count)--;

    return 1;
}


//Print class statistics 
void print_stats(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    const Student *highest = list;
    const Student *lowest = list;

    float total = 0;

    for (const Student *p = list; p < list + count; p++) {

        if (p->average > highest->average) {
            highest = p;
        }

        if (p->average < lowest->average) {
            lowest = p;
        }

        total += p->average;
    }

    printf("Highest average: %.2f (%s)\n",
           highest->average, highest->name);

    printf("Lowest average:  %.2f (%s)\n",
           lowest->average, lowest->name);

    printf("Class average:   %.2f\n",
           total / count);
}
