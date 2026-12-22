#include <stdio.h>
#include "banker.h"

int checkSafeState(int processes, int resources,
                   int allocation[MAX_PROCESSES][MAX_RESOURCES],
                   int maximum[MAX_PROCESSES][MAX_RESOURCES],
                   int available[MAX_RESOURCES])
{
    int need[MAX_PROCESSES][MAX_RESOURCES];
    int finish[MAX_PROCESSES] = {0};
    int safeSequence[MAX_PROCESSES];
    int work[MAX_RESOURCES];

    // Calculate Need = Maximum - Allocation
    for (int i = 0; i < processes; i++) {
        for (int j = 0; j < resources; j++) {
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    // Copy available resources into work
    for (int j = 0; j < resources; j++) {
        work[j] = available[j];
    }

    int count = 0;

    while (count < processes) {
        int found = 0;

        for (int i = 0; i < processes; i++) {
            if (finish[i] == 0) {
                int canExecute = 1;

                for (int j = 0; j < resources; j++) {
                    if (need[i][j] > work[j]) {
                        canExecute = 0;
                        break;
                    }
                }

                if (canExecute) {
                    for (int j = 0; j < resources; j++) {
                        work[j] += allocation[i][j];
                    }

                    safeSequence[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found) {
            printf("System is NOT in a safe state.\n");
            return 0;
        }
    }

    printf("System is in a SAFE state.\n");
    printf("Safe sequence: ");

    for (int i = 0; i < processes; i++) {
        printf("P%d", safeSequence[i]);

        if (i < processes - 1) {
            printf(" -> ");
        }
    }

    printf("\n");
    return 1;
}
