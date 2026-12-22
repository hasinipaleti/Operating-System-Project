#include<stdio.h>
#include "job.h"
int validateJob(Job jobs[], int count,Job new_job)
{
if(new_job.job_id<=0)
{
printf("Error: Job ID must be positive.\n");
return 0;
}
if(new_job.arrival_time<0)
{
printf("Error: Arrival time cannot be negative.\n");
return 0;
}
if(new_job.cpu_burst<=0)
{
printf("Error: CPU burst must be positive.\n");
return 0;
}
if(new_job.priority<0)
{
printf("Error:Priority cannot be negative.\n");
return 0;
}
for(int i=0;i<count;i++)
{
if(jobs[i].job_id==new_job.job_id)
{
printf("Error:Duplicate Job ID.\n");
return 0;
}
}
return 1;
}
int addJob(Job jobs[], int *count, Job new_job)
{
if(*count >= MAX_JOBS)
{
printf("Error:Job storage is full.\n");
return 0;
}
if(!validateJob(jobs, *count, new_job))
{
return 0;
}
new_job.status = WAITING;
jobs[*count]=new_job;
(*count)++;
printf("Job added successfully!\n");
return 1;
}
const char *getStatusName(JobStatus status)
{
switch(status)
{
case WAITING:
return "Waiting";
case RUNNING:
return "Running";
case COMPLETED:
return "Completed";
default:
return "Unknown";
}
}
void displayJobs(Job jobs[], int count)
{
if(count==0)
{
printf("No jobs available.\n");
return;
}
printf("\n====JOB DETAILS====\n");
printf("%-10s %-10s %-10s %-10s %-12s\n","Job ID","Arrival","Burst","Priority","Status");
for(int i=0; i<count; i++)
{
printf("%-10d %-10d %-10d %-10d %-12s\n",jobs[i].job_id,jobs[i].arrival_time,jobs[i].cpu_burst,jobs[i].priority,getStatusName(jobs[i].status));
}
printf("================\n");
}
int updateJobStatus(Job jobs[], int count, int job_id,JobStatus new_status)
{
if(new_status < WAITING || new_status > COMPLETED)
{
printf("Error: Invalid job status.\n");
return 0;
}
for(int i=0;i<count;i++)
{
if(jobs[i].job_id == job_id)
{
if(jobs[i].status == WAITING && new_status == RUNNING)
{
jobs[i].status=RUNNING;
return 1;
}
if(jobs[i].status == RUNNING && new_status == WAITING)
{
jobs[i].status=WAITING;
return 1;
}
if(jobs[i].status == RUNNING && new_status == COMPLETED)
{jobs[i].status=COMPLETED;
return 1;
}
printf("Error: invalid status transition.\n");
return 0;
}
}
printf("error: job not found.\n");
return 0;
}

