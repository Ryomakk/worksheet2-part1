#ifndef INPUT_H
#define INPUT_H

#include "types.h"

#define INPUT_BUFFER_SIZE 256

/* called by the keyboard interrupt handler; returns 0 if the buffer is full */
int input_put(char c);

/* remove and return one character; waits (hlt) until one is available */
char getc(void);

/* non-blocking: returns -1 if the buffer is empty */
int input_try_getc(void);

/* read a line into buf (at most size-1 chars + '\0'); returns its length */
int readline(char *buf, int size);

#endif