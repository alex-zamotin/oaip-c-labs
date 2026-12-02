#ifndef PLATFORM_H
#define PLATFORM_H

#define STUDENT_VARIANT 14

#define DATA_INPUT_DIR "../../data/input/"
#define DATA_OUTPUT_DIR "../../data/output/"

void console_init(void);
void console_clear(void);
void console_pause(void);

int input_int(const char* prompt);

#endif // !PLATFORM_H
