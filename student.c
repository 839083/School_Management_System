#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"
#include "validation.h"

const char *STUDENT_FILE = "data/students.dat";

/* internal helpers */
static int load_all_students(Student **arr_out) {
    FILE *fp = fopen(STUDENT_FILE, "rb");
    if (!fp) {
        *arr_out = NULL;
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    int count = (int)(size / sizeof(Student));
    if (count == 0) {
        *arr_out = NULL;
        fclose(fp);
        return 0;
    }
    Student *arr = (Student*)malloc(count * sizeof(Student));
    if (!arr) { fclose(fp); return 0; }
    fread(arr, sizeof(Student), count, fp);
    fclose(fp);
    *arr_out = arr;
    return count;
}

static int save_all_students(Student *arr, int n) {
    FILE *fp = fopen(STUDENT_FILE, "wb");
    if (!fp) return 0;
    fwrite(arr, sizeof(Student), n, fp);
    fclose(fp);
    return 1;
}

int add_student() {
    Student s;
    printf("\n--- Add New Student ---\n");
    s.id = get_int("Enter student ID: ");
    if (!is_unique_student_id(s.id)) {
        printf("ID already exists. Aborting add.\n");
        return 0;
    }
    get_string("Enter name: ", s.name, sizeof(s.name));
    s.age = get_int("Enter age: ");
    get_string("Enter grade (e.g. A1/B2): ", s.grade, sizeof(s.grade));
    printf("Enter fees due (0 if none): ");
    if (scanf("%f", &s.fees_due) != 1) s.fees_due = 0.0f;
    flush_stdin();

    Student *arr = NULL;
    int n = load_all_students(&arr);
    Student *newarr = (Student*)realloc(arr, (n+1) * sizeof(Student));
    if (!newarr) {
        free(arr);
        printf("Memory error.\n");
        return 0;
    }
    newarr[n] = s;
    if (!save_all_students(newarr, n+1)) {
        printf("Failed to save student.\n");
        free(newarr);
        return 0;
    }
    free(newarr);
    printf("Student added successfully.\n");
    return 1;
}

void display_all_students() {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    if (n == 0) {
        printf("\nNo student records found.\n");
        return;
    }
    printf("\n--- All Students (%d) ---\n", n);
    printf("%-6s %-20s %-4s %-6s %-8s\n", "ID", "Name", "Age", "Grade", "FeesDue");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < n; ++i) {
        printf("%-6d %-20s %-4d %-6s %-8.2f\n",
               arr[i].id, arr[i].name, arr[i].age, arr[i].grade, arr[i].fees_due);
    }
    free(arr);
}

int search_student_by_id(int id, Student *out) {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    for (int i = 0; i < n; ++i) {
        if (arr[i].id == id) {
            if (out) *out = arr[i];
            free(arr);
            return 1;
        }
    }
    free(arr);
    return 0;
}

int modify_student(int id) {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    if (n == 0) {
        printf("No records.\n");
        return 0;
    }
    int idx = -1;
    for (int i = 0; i < n; ++i) if (arr[i].id == id) { idx = i; break; }
    if (idx == -1) {
        printf("Student ID %d not found.\n", id);
        free(arr);
        return 0;
    }
    printf("\nModifying student (ID=%d, Name=%s)\n", arr[idx].id, arr[idx].name);
    get_string("Enter new name (leave blank to keep): ", arr[idx].name, sizeof(arr[idx].name));
    printf("Enter new age (0 to keep): ");
    int age;
    if (scanf("%d", &age) == 1 && age > 0) arr[idx].age = age;
    flush_stdin();
    get_string("Enter new grade (leave blank to keep): ", arr[idx].grade, sizeof(arr[idx].grade));
    printf("Enter new fees due (-1 to keep): ");
    float f;
    if (scanf("%f", &f) == 1 && f >= 0) arr[idx].fees_due = f;
    flush_stdin();

    int ok = save_all_students(arr, n);
    free(arr);
    if (ok) {
        printf("Student modified successfully.\n");
        return 1;
    } else {
        printf("Failed to save changes.\n");
        return 0;
    }
}

int delete_student(int id) {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    if (n == 0) {
        printf("No records.\n");
        return 0;
    }
    int idx = -1;
    for (int i = 0; i < n; ++i) if (arr[i].id == id) { idx = i; break; }
    if (idx == -1) {
        printf("Student ID %d not found.\n", id);
        free(arr);
        return 0;
    }
    for (int i = idx; i < n-1; ++i) arr[i] = arr[i+1];
    n--;
    int ok = save_all_students(arr, n);
    free(arr);
    if (ok) {
        printf("Student deleted successfully.\n");
        return 1;
    } else {
        printf("Failed to save changes.\n");
        return 0;
    }
}

/* Simple in-memory sorts: reads, sorts, rewrites file */

static int compare_id(const void *a, const void *b) {
    const Student *sa = a;
    const Student *sb = b;
    return (sa->id - sb->id);
}
static int compare_name(const void *a, const void *b) {
    const Student *sa = a;
    const Student *sb = b;
    return strcasecmp(sa->name, sb->name);
}

void sort_students_by_id() {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    if (n <= 1) { free(arr); printf("Not enough records to sort.\n"); return; }
    qsort(arr, n, sizeof(Student), compare_id);
    if (save_all_students(arr, n)) printf("Sorted by ID successfully.\n");
    else printf("Failed to save sorted data.\n");
    free(arr);
}

void sort_students_by_name() {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    if (n <= 1) { free(arr); printf("Not enough records to sort.\n"); return; }
    qsort(arr, n, sizeof(Student), compare_name);
    if (save_all_students(arr, n)) printf("Sorted by Name successfully.\n");
    else printf("Failed to save sorted data.\n");
    free(arr);
}

void generate_grade_count_report() {
    Student *arr = NULL;
    int n = load_all_students(&arr);
    if (n == 0) { printf("No records.\n"); return; }
    /* Very simple: count unique grades */
    typedef struct { char grade[GRADE_LEN]; int count; } GCount;
    GCount *g = NULL;
    int gsize = 0;
    for (int i = 0; i < n; ++i) {
        int found = 0;
        for (int j = 0; j < gsize; ++j) {
            if (strcasecmp(arr[i].grade, g[j].grade) == 0) { g[j].count++; found = 1; break; }
        }
        if (!found) {
            g = (GCount*)realloc(g, (gsize+1)*sizeof(GCount));
            strncpy(g[gsize].grade, arr[i].grade, GRADE_LEN);
            g[gsize].grade[GRADE_LEN-1] = '\0';
            g[gsize].count = 1;
            gsize++;
        }
    }
    printf("\n--- Students Count by Grade ---\n");
    for (int i = 0; i < gsize; ++i) {
        printf("Grade %-6s : %d\n", g[i].grade, g[i].count);
    }
    free(g);
    free(arr);
}
