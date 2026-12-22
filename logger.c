#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include "logger.h"

#define MAX_LOGS 100
#define MAX_LENGTH 256

char logs[MAX_LOGS][MAX_LENGTH];

int front = 0, rear = 0, count = 0;
int logger_running = 0;
int logger_started = 0;

pthread_t logger_thread;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

void *loggerFunction(void *arg)
{
    (void)arg;

    while (1)
    {
        pthread_mutex_lock(&lock);

        while (count == 0 && logger_running)
            pthread_cond_wait(&condition, &lock);

        if (count == 0 && !logger_running)
        {
            pthread_mutex_unlock(&lock);
            break;
        }

        char message[MAX_LENGTH];

        strcpy(message, logs[front]);

        front = (front + 1) % MAX_LOGS;
        count--;

        pthread_mutex_unlock(&lock);

        printf("[LOGGER] %s\n", message);
    }

    return NULL;
}

void startLogger(void)
{
    pthread_mutex_lock(&lock);
    logger_running = 1;
    pthread_mutex_unlock(&lock);

    if (pthread_create(&logger_thread, NULL, loggerFunction, NULL) != 0)
    {
        printf("Logger thread creation failed!\n");

        pthread_mutex_lock(&lock);
        logger_running = 0;
        pthread_mutex_unlock(&lock);
        return;
    }

    logger_started = 1;
    printf("Logger thread started successfully!\n");
}

void logActivity(const char *message)
{
    if (!logger_started || message == NULL)
        return;

    pthread_mutex_lock(&lock);

    if (count < MAX_LOGS && logger_running)
    {
        snprintf(logs[rear], MAX_LENGTH, "%s", message);

        rear = (rear + 1) % MAX_LOGS;
        count++;

        pthread_cond_signal(&condition);
    }
    else
    {
        printf("Logger queue full. Activity dropped.\n");
    }

    pthread_mutex_unlock(&lock);
}

void stopLogger(void)
{
    if (!logger_started)
        return;

    pthread_mutex_lock(&lock);

    logger_running = 0;
    pthread_cond_broadcast(&condition);

    pthread_mutex_unlock(&lock);

    pthread_join(logger_thread, NULL);

    logger_started = 0;

    printf("Logger thread stopped successfully!\n");
}
