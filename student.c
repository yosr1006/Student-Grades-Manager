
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
    scanf("%d", &id);

    if (find_student(list, *count, id) != NULL) {
        printf("ID already exists!\n");
        return;
    }

    Student *s = &list[*count];

    s->id = id;

    printf("Name: ");
    scanf(" %49[^\n]", s->name);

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

    do {
        printf("Grade %d: ", number);
        scanf("%f", &grade);

        if (grade < 0 || grade > 100) {
            printf("Grade must be between 0 and 100.\n");
        }

    } while (grade < 0 || grade > 100);

    return grade;
}

//Calculate average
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

//Print all students
void print_all(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    for (const Student *p = list; p < list + count; p++) {
        print_student(p);
    }
}

//Find student by ID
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

//Sort by average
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

    for (Student *p = target; p < list + *count - 1; p++) {
        *p = *(p + 1);
    }

    (*count)--;

    return 1;
}

//Print statistics
void print_stats(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    const Student *highest = list;
    const Student *lowest = list;

    float total = 0;

    for (int i = 0; i < count; i++) {

        if (list[i].average > highest->average) {
            highest = &list[i];
        }

        if (list[i].average < lowest->average) {
            lowest = &list[i];
        }

        total += list[i].average;
    }

    printf("Highest average: %.2f (%s)\n",
           highest->average, highest->name);

    printf("Lowest average:  %.2f (%s)\n",
           lowest->average, lowest->name);

    printf("Class average:   %.2f\n",
           total / count);
}
