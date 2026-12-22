#ifndef SCHEDULING_H
#define SCHEDULING_H
#include "job.h"
void fcfsScheduling(Job jobs[], int count);
void roundRobinScheduling(Job jobs[], int count, int quantum);
void priorityScheduling(Job jobs[], int count);
#endif
