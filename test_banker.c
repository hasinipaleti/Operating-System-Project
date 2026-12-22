#include <stdio.h>
#include "banker.h"

int main(void)
{
    int allocation[MAX_PROCESSES][MAX_RESOURCES] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    int maximum[MAX_PROCESSES][MAX_RESOURCES] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    int available[MAX_RESOURCES] = {3, 3, 2};

    checkSafeState(5, 3, allocation, maximum, available);

    return 0;
}
