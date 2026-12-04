#ifndef UTILS_H
#define UTILS_H

void printSuccessMessage(const char *text);
void printErrorMessage(const char *text);
void clearInputBuffer(void);
int getInt(const char *prompt);
void getString(const char *prompt, char *buffer, int size);

#endif
