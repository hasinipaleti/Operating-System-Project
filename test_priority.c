#include <stdio.h>
#include "job.h"
#include "scheduling.h"

int main()
{
    Job jobs[3] = {
        {101, 0, 5, 2, WAITING},
        {102, 0, 3, 1, WAITING},
        {103, 0, 2, 3, WAITING}
    };

    printf("PRIORITY SCHEDULING TEST\n");

    priorityScheduling(jobs, 3);

    return 0;
}
