#include<stdio.h>
#include "scheduling.h"
int main()
{
Job jobs[3]={
{101,0,5,2,WAITING},
{102,1,3,1,WAITING},
{103,2,2,3,WAITING}
};
printf("FCFS SCHEDULING TEST\n");
fcfsScheduling(jobs,3);
return 0;
}
