#ifndef PLATFORM_H
#define PLATFORM_H

#define STUDENT_VARIANT 14

/* Relative paths to data folders from VS project directory */
#define DATA_INPUT_DIR "../../data/input/"
#define DATA_OUTPUT_DIR "../../data/output/"

/* Cross-platform console initialization, screen clearing and pause */
void console_init(void);
void console_clear(void);
void console_pause(void);

/* Safe numeric input helpers that reject trailing garbage and flush stdin */
int input_int(const char* prompt);
double input_double(const char* prompt);

#endif // !PLATFORM_H
