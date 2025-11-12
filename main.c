#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "student.h"
#include "teacher.h"
/* validation.h provides get_int/get_string, and utils.c provides admin password check */
#include "validation.h"

/* forward: admin check implemented in utils.c */
int check_admin_password();

void student_menu() {
    while (1) {
        printf("\n--- Student Menu ---\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search by ID\n");
        printf("4. Modify student\n");
        printf("5. Delete student\n");
        printf("6. Sort by ID\n");
        printf("7. Sort by Name\n");
        printf("8. Grade count report\n");
        printf("0. Back\n");
        int c = get_int("Choose: ");
        if (c == 0) break;
        if (c == 1) add_student();
        else if (c == 2) display_all_students();
        else if (c == 3) {
            int id = get_int("Enter ID to search: ");
            Student s;
            if (search_student_by_id(id, &s)) {
                printf("Found: ID=%d, Name=%s, Age=%d, Grade=%s, FeesDue=%.2f\n",
                       s.id, s.name, s.age, s.grade, s.fees_due);
            } else printf("Not found.\n");
        }
        else if (c == 4) {
            int id = get_int("Enter ID to modify: ");
            modify_student(id);
        }
        else if (c == 5) {
            int id = get_int("Enter ID to delete: ");
            delete_student(id);
        }
        else if (c == 6) sort_students_by_id();
        else if (c == 7) sort_students_by_name();
        else if (c == 8) generate_grade_count_report();
        else printf("Invalid choice.\n");
    }
}

void teacher_menu() {
    while (1) {
        printf("\n--- Teacher Menu ---\n");
        printf("1. Add teacher\n");
        printf("2. Display all teachers\n");
        printf("0. Back\n");
        int c = get_int("Choose: ");
        if (c == 0) break;
        if (c == 1) add_teacher();
        else if (c == 2) display_all_teachers();
        else printf("Invalid choice.\n");
    }
}

int main() {
    printf("School Management System (Console - C)\n");
    while (1) {
        printf("\n--- Main Menu ---\n");
        printf("1. Student Management (admin required)\n");
        printf("2. Teacher Management (admin required)\n");
        printf("3. View Students (no admin)\n");
        printf("0. Exit\n");
        int ch = get_int("Choose: ");
        if (ch == 0) {
            printf("Exiting...\n");
            break;
        } else if (ch == 1) {
            if (check_admin_password()) student_menu();
            else printf("Wrong password.\n");
        } else if (ch == 2) {
            if (check_admin_password()) teacher_menu();
            else printf("Wrong password.\n");
        } else if (ch == 3) {
            display_all_students();
        } else {
            printf("Invalid selection.\n");
        }
    }
    return 0;
}
