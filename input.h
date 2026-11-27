#ifndef INPUT_H
#define INPUT_H
void read_line(const char *prompt, char *buf, int capacity);
// Read the text repeatedly and check each character individually
void required_text(const char *prompt, char *text, int size);
int menu_choice(const char *prompt, int low, int high);
// Convert the entire line to a double
double read_number(const char *prompt);
#endif
