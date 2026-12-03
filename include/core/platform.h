#ifndef PLATFORM_H
#define PLATFORM_H

#define STUDENT_VARIANT 14

/* Paths to data directories from working dir */
#define DATA_INPUT_DIR "../../data/input/"
#define DATA_OUTPUT_DIR "../../data/output/"

/* Console setup and screen control */
void console_init(void);
void console_clear(void);
void console_pause(void);

/* Safe numeric input helpers with buffer cleanup */
int input_int(const char* prompt);
double input_double(const char* prompt);

#endif // !PLATFORM_H
