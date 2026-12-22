
#include <stdio.h>
#include "scheduling.h"
void fcfsScheduling(Job jobs[], int count)
{
if(count<=0 || count>MAX_JOBS)
{
printf("No valid jobs available.\n");
return;
}
for (int i = 0; i < count; i++)
{
    jobs[i].status = WAITING;
}
int order[MAX_JOBS];
int completion[MAX_JOBS];
int turnaround[MAX_JOBS];
int waiting[MAX_JOBS];
for (int i=0;i<count;i++)
{
order[i]=i;
}
for(int i=0;i<count-1;i++)
{
for(int j=0;j<count-i-1;j++)
{
int a=order[j];
int b=order[j+1];
if(jobs[a].arrival_time > jobs[b].arrival_time || (jobs[a].arrival_time == jobs[b].arrival_time && jobs[a].job_id > jobs[b].job_id))
{
int temp = order[j];
order[j] = order[j+1];
order[j+1] = temp;
}
}
}
int current_time = 0;
float total_waiting = 0;
float total_turnaround = 0;
printf("\n======FCFS SCHEDULING======\n");
printf("\nGANTT CHART:\n");
for(int i=0;i<count;i++)
{
int index=order[i];
if(current_time < jobs[index].arrival_time)
{
printf("| IDLE");
current_time=jobs[index].arrival_time;
}
jobs[index].status = RUNNING;
printf("| J%d ", jobs[index].job_id);
current_time += jobs[index].cpu_burst;
completion[index] = current_time;
turnaround[index] = completion[index] - jobs[index].arrival_time;
waiting[index] = turnaround[index] - jobs[index].cpu_burst;
total_waiting += waiting[index];
total_turnaround += turnaround[index];
}
printf("|\n");
printf("\n=====SCHEDULING RESULTS=====\n");
printf("%-10s %-10s %-10s %-10s %-10s\n","Job ID","CT","TAT","WT","Burst");
for(int i=0; i<count; i++)
{
int index=order[i];
printf("%-10d %-10d %-10d %-10d %-10d\n", jobs[index].job_id, completion[index],turnaround[index],waiting[index],jobs[index].cpu_burst);
}
printf("\nAverage Waiting Time: %.2f\n", total_waiting / count);
printf("Average Turnaround Time: %.2f\n", total_turnaround / count);
printf("\n===================\n");
}
void roundRobinScheduling(Job jobs[], int count, int quantum)
{
if(count<=0 || count>MAX_JOBS || quantum<=0)
{
printf("Invalid jobs or time quantum.\n");
return;
}
int remaining[MAX_JOBS];
int completion[MAX_JOBS];
int turnaround[MAX_JOBS];
int waiting[MAX_JOBS];
int added[MAX_JOBS] = {0};
int queue[MAX_JOBS + 1];
int front =0,rear=0,qcount=0;
int current_time=0;
for (int i = 0; i < count; i++)
{
    jobs[i].status = WAITING;
}
int completed=0;
float total_waiting=0;
float total_turnaround=0;
for(int i=0; i<count; i++)
{
remaining[i]=jobs[i].cpu_burst;
jobs[i].status=WAITING;
}
printf("\n=====ROUND ROBIN SCHEDULING=====\n");
printf("Time Quantum: %d\n",quantum);
printf("\nGANTT CHART:\n");
while(completed<count)
{
while(1)
{
int next=-1;
for (int i=0;i<count;i++)
{
if(!added[i] && jobs[i].arrival_time <= current_time)
{
if(next==-1 || jobs[i].arrival_time < jobs[next].arrival_time)
{
next=i;
}
}
}
if(next==-1)
break;
queue[rear]=next;
rear=(rear+1)%(MAX_JOBS + 1);
qcount++;
added[next]=1;
}
if(qcount==0)
{
int next=-1;
for(int i=0;i<count;i++)
{
if(!added[i] && (next == -1 || jobs[i].arrival_time < jobs[next].arrival_time))
{
next=i;
}
}
if(next != -1)
current_time = jobs[next].arrival_time;
continue;
}
int index=queue[front];
front=(front+1)%(MAX_JOBS + 1);
qcount--;
jobs[index].status = RUNNING;
int start = current_time;
int execution;
if(remaining[index] > quantum)
execution=quantum;
else
execution=remaining[index];
current_time += execution;
remaining[index] -= execution;
printf("| J%d (%d-%d)", jobs[index].job_id,start,current_time);
while(1)
{
int next = -1;
for(int i=0; i<count;i++)
{if(!added[i] && jobs[i].arrival_time <= current_time)
{
if(next == -1 || jobs[i].arrival_time < jobs[next].arrival_time)
{
next=i;
}
}
}
if(next==-1)
break;
queue[rear] = next;
rear = (rear+1) % (MAX_JOBS + 1);
qcount++;
added[next]=1;
}
if(remaining[index]>0)
{
jobs[index].status=WAITING;
queue[rear]=index;
rear=(rear+1)%(MAX_JOBS + 1);
qcount++;
}
else
{
jobs[index].status=COMPLETED;
completion[index]=current_time;
completed++;
}
}
printf("|\n");
printf("\n===== SCHEDULING RESULTS =====\n");
printf("%-10s %-10s %-10s %-10s\n","Job ID","CT","TAT","WT");
for(int i=0; i<count; i++)
{
turnaround[i] = completion[i]-jobs[i].arrival_time;
waiting[i] = turnaround[i]-jobs[i].cpu_burst;
total_waiting += waiting[i];
total_turnaround += turnaround[i];
printf("%-10d %-10d %-10d %-10d\n",jobs[i].job_id,completion[i],turnaround[i],waiting[i]);
}
printf("\nAverage Waiting Time: %.2f\n", total_waiting/count);
printf("Average Turnaround Time: %.2f\n", total_turnaround / count);
}

void priorityScheduling(Job jobs[], int count)
{
    if(count <= 0 || count > MAX_JOBS)
    {
        printf("No valid jobs available.\n");
        return;
    }

    int completed[MAX_JOBS] = {0};
    int completion[MAX_JOBS];
    int turnaround[MAX_JOBS];
    int waiting[MAX_JOBS];

    int current_time = 0;
    int finished = 0;

    float total_waiting = 0;
    float total_turnaround = 0;

    printf("\n===== PRIORITY SCHEDULING =====\n");
    printf("\nGANTT CHART:\n");

    while(finished < count)
    {
        int index = -1;

        for(int i = 0; i < count; i++)
        {
            if(!completed[i] && jobs[i].arrival_time <= current_time)
            {
                if(index == -1 ||
                   jobs[i].priority < jobs[index].priority ||
                   (jobs[i].priority == jobs[index].priority &&
                    jobs[i].arrival_time < jobs[index].arrival_time))
                {
                    index = i;
                }
            }
        }

        if(index == -1)
        {
            printf("| IDLE ");
            current_time++;
            continue;
        }

        int start = current_time;

        current_time += jobs[index].cpu_burst;
jobs[index].status = COMPLETED;

        completion[index] = current_time;
        turnaround[index] = completion[index] - jobs[index].arrival_time;
        waiting[index] = turnaround[index] - jobs[index].cpu_burst;

        completed[index] = 1;
        finished++;

        total_waiting += waiting[index];
        total_turnaround += turnaround[index];

        printf("| J%d (%d-%d) ",
               jobs[index].job_id, start, current_time);
    }

    printf("|\n");

    printf("\n===== SCHEDULING RESULTS =====\n");
    printf("%-10s %-10s %-10s %-10s\n",
           "Job ID", "CT", "TAT", "WT");

    for(int i = 0; i < count; i++)
    {
        printf("%-10d %-10d %-10d %-10d\n",
               jobs[i].job_id,
               completion[i],
               turnaround[i],
               waiting[i]);
    }

    printf("\nAverage Waiting Time: %.2f\n",
           total_waiting / count);

    printf("Average Turnaround Time: %.2f\n",
           total_turnaround / count);
}



