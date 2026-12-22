#ifndef BANKER_H
#define BANKER_H

#define MAX_RESOURCES 10
#define MAX_PROCESSES 100

int checkSafeState(int processes, int resources,
                   int allocation[MAX_PROCESSES][MAX_RESOURCES],
                   int maximum[MAX_PROCESSES][MAX_RESOURCES],
                   int available[MAX_RESOURCES]);

#endif
