#ifndef VALIDATION_H
#define VALIDATION_H

/* input helpers */
void flush_stdin(void);
int get_int(const char *prompt);
void get_string(const char *prompt, char *out, int maxlen);

/* specific checks */
int is_unique_student_id(int id); /* checks data/students.dat for uniqueness */

#endif /* VALIDATION_H */
