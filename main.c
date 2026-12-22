#include <stdio.h>
#include "job.h"
#include "scheduling.h"
#include "banker.h"
#include "logger.h"

int main(void)
{
    Job jobs[MAX_JOBS];
    int count = 0;
    int choice;

    startLogger();
    logActivity("CampusCompute application started.");

    while (1)
    {
        printf("\n================================\n");
        printf("       CAMPUS COMPUTE\n");
        printf(" Intelligent Job Scheduling\n");
        printf("================================\n");
        printf("1. Add Job\n");
        printf("2. Display Jobs\n");
        printf("3. FCFS Scheduling\n");
        printf("4. Round Robin Scheduling\n");
        printf("5. Priority Scheduling\n");
        printf("6. Check System Safety\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice)
        {
            case 1:
            {
                Job new_job;

                printf("Enter Job ID: ");
                scanf("%d", &new_job.job_id);

                printf("Enter Arrival Time: ");
                scanf("%d", &new_job.arrival_time);

                printf("Enter CPU Burst: ");
                scanf("%d", &new_job.cpu_burst);

                printf("Enter Priority (lower number = higher priority): ");
                scanf("%d", &new_job.priority);

                if (addJob(jobs, &count, new_job))
                    logActivity("New job added successfully.");

                break;
            }

            case 2:
                displayJobs(jobs, count);
                break;

            case 3:
                if (count > 0)
                {
                    fcfsScheduling(jobs, count);
                    logActivity("FCFS scheduling executed.");
                }
                else
                    printf("No jobs available.\n");
                break;

            case 4:
                if (count > 0)
                {
                    int quantum;

                    printf("Enter Time Quantum: ");
                    scanf("%d", &quantum);

                    if (quantum > 0)
                    {
                        roundRobinScheduling(jobs, count, quantum);
                        logActivity("Round Robin scheduling executed.");
                    }
                    else
                        printf("Quantum must be positive.\n");
                }
                else
                    printf("No jobs available.\n");
                break;

            case 5:
                if (count > 0)
                {
                    priorityScheduling(jobs, count);
                    logActivity("Priority scheduling executed.");
                }
                else
                    printf("No jobs available.\n");
                break;

            case 6:
            {
                int processes, resources;
                int allocation[MAX_PROCESSES][MAX_RESOURCES] = {0};
                int maximum[MAX_PROCESSES][MAX_RESOURCES] = {0};
                int available[MAX_RESOURCES] = {0};

                printf("Enter number of processes: ");
                scanf("%d", &processes);

                printf("Enter number of resource types: ");
                scanf("%d", &resources);

                if (processes <= 0 || processes > MAX_PROCESSES ||
                    resources <= 0 || resources > MAX_RESOURCES)
                {
                    printf("Invalid number of processes or resources.\n");
                    break;
                }

                printf("\nEnter Allocation Matrix:\n");
                for (int i = 0; i < processes; i++)
                    for (int j = 0; j < resources; j++)
                        scanf("%d", &allocation[i][j]);

                printf("\nEnter Maximum Matrix:\n");
                for (int i = 0; i < processes; i++)
                    for (int j = 0; j < resources; j++)
                        scanf("%d", &maximum[i][j]);

                printf("\nEnter Available Resources:\n");
                for (int j = 0; j < resources; j++)
                    scanf("%d", &available[j]);

                checkSafeState(processes, resources,
                               allocation, maximum, available);

                logActivity("Banker's safety algorithm executed.");
                break;
            }

            case 7:
                logActivity("CampusCompute application closed.");
                stopLogger();
                printf("Thank you for using CampusCompute!\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    logActivity("CampusCompute application closed.");
    stopLogger();

    return 0;
}
