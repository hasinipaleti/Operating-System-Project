#include<stdio.h>
#include "job.h"
#include "scheduling.h"
int main()
{
Job jobs[3]={
{101,0,5,2,WAITING},
{102,1,3,1,WAITING},
{103,2,2,3,WAITING}
};
printf("ROUND ROBIN TEST\n");
roundRobinScheduling(jobs,3,2);
return 0;
}
