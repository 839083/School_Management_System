#include <stdio.h>
#include <string.h>
#include "validation.h"

/* basic password check (visible input) */
int check_admin_password() {
    const char *ADMIN_PASS = "admin123"; /* change as needed */
    char buf[64];
    printf("Enter admin password: ");
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    size_t L = strlen(buf);
    if (L && buf[L-1] == '\n') buf[L-1] = '\0';
    return (strcmp(buf, ADMIN_PASS) == 0);
}

/* Implement functions declared in validation.h */

void flush_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int get_int(const char *prompt) {
    char buf[64];
    int v = 0;
    while (1) {
        if (prompt) printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        if (sscanf(buf, "%d", &v) == 1) return v;
        printf("Invalid integer. Try again.\n");
    }
}

void get_string(const char *prompt, char *out, int maxlen) {
    if (prompt) printf("%s", prompt);
    if (!fgets(out, maxlen, stdin)) { out[0] = '\0'; return; }
    size_t L = strlen(out);
    if (L && out[L-1] == '\n') out[L-1] = '\0';
    /* if user left empty (just newline), keep as-is (empty string) */
}

/* Check uniqueness by scanning students.dat */
#include "student.h"
int is_unique_student_id(int id) {
    Student s;
    FILE *fp = fopen("data/students.dat", "rb");
    if (!fp) return 1; /* file not present => unique */
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.id == id) { fclose(fp); return 0; }
    }
    fclose(fp);
    return 1;
}
