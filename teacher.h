#ifndef TEACHER_H
#define TEACHER_H

#define TNAME_LEN 50

typedef struct {
    int id;
    char name[TNAME_LEN];
    char subject[30];
} Teacher;

int add_teacher();
void display_all_teachers();

#endif /* TEACHER_H */
