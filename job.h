#ifndef JOB_H
#define JOB_H
#define MAX_JOBS 100
typedef enum {
WAITING,
RUNNING,
COMPLETED,
}JobStatus;
typedef struct{
int job_id;
int arrival_time;
int cpu_burst;
int priority;
JobStatus status;
}Job;
int validateJob(Job jobs[], int count, Job new_job);
int addJob(Job jobs[], int*count, Job new_job);
void displayJobs(Job jobs[], int count);
const char *getStatusName(JobStatus status);
int updateJobStatus(Job jobs[], int count, int job_id, JobStatus new_status);
#endif
