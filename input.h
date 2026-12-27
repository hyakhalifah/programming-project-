#ifndef INPUT_H
#define INPUT_H

#include "common.h"

/* Reads one line safely. Returns 1 on success, 0 if the line was too long
   (the rest of the line is discarded). Exits cleanly if input is closed. */
int  readLine(char *buf, int size);

/* Asks until the user enters a whole number between min and max. */
int  readInt(const char *prompt, int min, int max);

/* Asks until the user enters a valid name (letters only). Result is
   capitalized like "Ahmed". */
void readName(const char *prompt, char *out, int size);

/* Reads one in-game command. Returns:
     'D' -> drop a piece, *column is set (0-based, 0..6)
     'U','R','N','S','Q' -> Undo, Redo, Restart, Save, Quit
     0   -> invalid input (an error message was already printed) */
char readGameCommand(int *column);

void pressEnterToContinue(void);

/* Removes spaces at the start and end of s (in place). */
void trimSpaces(char *s);

/* Asks a yes/no question. Returns 1 for yes, 0 for no. */
int  askYesNo(const char *prompt);

/* Writes "YYYY-MM-DD HH:MM:SS" into buf (size >= 20). */
void getCurrentTimestamp(char *buf, int size);

#endif
