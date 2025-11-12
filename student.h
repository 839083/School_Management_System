#ifndef STUDENT_H
#define STUDENT_H

#define NAME_LEN 50
#define GRADE_LEN 4

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char grade[GRADE_LEN];
    float fees_due;
} Student;

/* CRUD and utility functions */
int add_student();
void display_all_students();
int search_student_by_id(int id, Student *out); /* returns 1 if found */
int modify_student(int id);
int delete_student(int id);
void sort_students_by_id();
void sort_students_by_name();
void generate_grade_count_report(); /* prints count by grade */

#endif /* STUDENT_H */
