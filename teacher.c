#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "teacher.h"
#include "validation.h"

const char *TEACHER_FILE = "data/teachers.dat";

static int load_all_teachers(Teacher **out) {
    FILE *fp = fopen(TEACHER_FILE, "rb");
    if (!fp) { *out = NULL; return 0; }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    int n = (int)(size / sizeof(Teacher));
    if (n == 0) { *out = NULL; fclose(fp); return 0; }
    Teacher *arr = malloc(n * sizeof(Teacher));
    fread(arr, sizeof(Teacher), n, fp);
    fclose(fp);
    *out = arr;
    return n;
}

static int save_all_teachers(Teacher *arr, int n) {
    FILE *fp = fopen(TEACHER_FILE, "wb");
    if (!fp) return 0;
    fwrite(arr, sizeof(Teacher), n, fp);
    fclose(fp);
    return 1;
}

int add_teacher() {
    Teacher t;
    printf("\n--- Add Teacher ---\n");
    t.id = get_int("Enter teacher ID: ");
    /* simple: no uniqueness check for teacher in this basic version */
    get_string("Enter name: ", t.name, sizeof(t.name));
    get_string("Enter subject: ", t.subject, sizeof(t.subject));

    Teacher *arr = NULL;
    int n = load_all_teachers(&arr);
    Teacher *newarr = (Teacher*)realloc(arr, (n+1)*sizeof(Teacher));
    if (!newarr) { free(arr); printf("Memory error.\n"); return 0; }
    newarr[n] = t;
    if (!save_all_teachers(newarr, n+1)) { free(newarr); printf("Save failed.\n"); return 0; }
    free(newarr);
    printf("Teacher added.\n");
    return 1;
}

void display_all_teachers() {
    Teacher *arr = NULL;
    int n = load_all_teachers(&arr);
    if (n == 0) { printf("No teachers found.\n"); return; }
    printf("\n--- All Teachers (%d) ---\n", n);
    printf("%-6s %-20s %-15s\n", "ID", "Name", "Subject");
    printf("----------------------------------------\n");
    for (int i = 0; i < n; ++i)
        printf("%-6d %-20s %-15s\n", arr[i].id, arr[i].name, arr[i].subject);
    free(arr);
}
