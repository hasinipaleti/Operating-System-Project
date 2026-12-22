#include<stdio.h>
#include "job.h"
int main()
{
Job jobs[MAX_JOBS] = {0};
int count = 0;
Job j1={101,0,5,2,WAITING};
printf("\nTEST 1: Adding valid job\n");
addJob(jobs, &count, j1);
Job j2={102,1,3,1,WAITING};
printf("\nTEST 2: Adding another job\n");
addJob(jobs, &count, j2);
Job j3={101,2,4,3,WAITING};
printf("\nTEST 3: Duplicate ID\n");
addJob(jobs, &count, j3);
Job j4={103,-2,4,2,WAITING};
printf("\nTEST 4:Negative arrival time\n");
addJob(jobs, &count, j4);
Job j5={104,2,0,1,WAITING};
printf("\nTEST 5:Zero CPU burst\n");
addJob(jobs, &count, j5);
Job j6={-105,2,4,2,WAITING};
printf("\nTEST 6:Negative Job ID\n");
addJob(jobs,&count,j6);
Job j7={106,2,4,-1,WAITING};
printf("\nTEST 7:Negative priority\n");
addJob(jobs,&count,j7);
printf("\nTEST 8:Status transition\n");
updateJobStatus(jobs,count,101,RUNNING);
displayJobs(jobs,count);
updateJobStatus(jobs,count,101,COMPLETED);
displayJobs(jobs,count);
printf("\nFINAL JOB LIST:\n");
displayJobs(jobs,count);
return 0;
}
