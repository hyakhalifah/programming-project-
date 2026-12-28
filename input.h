#ifndef INPUT_H
#define INPUT_H

#include "common.h"


int  readLine(char *buf, int size);

int  readInt(const char *prompt, int min, int max);

void readName(const char *prompt, char *out, int size);

char readGameCommand(int *column);

void pressEnterToContinue(void);
void trimSpaces(char *s);
int  askYesNo(const char *prompt);
void getCurrentTimestamp(char *buf, int size);

#endif
