#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

double total = 0.0, product = 1.0;
int running = 1;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *input_runner(void *param)
{
    (void)param;
    char line[128], *end;
    double number;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strcmp(line, "q\n") == 0 || strcmp(line, "q") == 0)
            break;
        errno = 0;
        number = strtod(line, &end);
        if (end == line) {
            puts("Invalid input. Enter a number or q.");
            continue;
        }
        while (isspace((unsigned char)*end)) end++;
        if (*end != '\0' || errno == ERANGE || !isfinite(number)) {
            puts("Invalid input. Enter a finite number or q.");
            continue;
        }
        pthread_mutex_lock(&lock);
        if (isfinite(total + number) && isfinite(product * number)) {
            total += number;
            product *= number;
            printf("Accepted: %g\n", number);
        } else {
            puts("Number rejected: result exceeds numeric range.");
        }
        pthread_mutex_unlock(&lock);
    }
    pthread_mutex_lock(&lock);
    running = 0;
    pthread_mutex_unlock(&lock);
    return NULL;
}
void *sum_runner(void *param)
{
    (void)param;
    while (1) {
        sleep(2);
        pthread_mutex_lock(&lock);
        if (!running) {
            pthread_mutex_unlock(&lock);
            break;
        }
        printf("Total = %g\n", total);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
void *product_runner(void *param)
{
    (void)param;
    while (1) {
        sleep(3);
        pthread_mutex_lock(&lock);
        if (!running) {
            pthread_mutex_unlock(&lock);
            break;
        }
        printf("Product = %g\n", product);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
int main(void)
{
    pthread_t tid[3];
    void *(*tasks[3])(void *) = {
        input_runner, sum_runner, product_runner
    };
    setvbuf(stdout, NULL, _IONBF, 0);
    puts("Enter numbers one per line. Enter q to quit.");
    for (int i = 0; i < 3; i++) {
        int error = pthread_create(&tid[i], NULL, tasks[i], NULL);
        if (error != 0) {
            fprintf(stderr, "Thread creation failed: %s\n", strerror(error));
            exit(EXIT_FAILURE);
        }
    }
    for (int i = 0; i < 3; i++) pthread_join(tid[i], NULL);
    pthread_mutex_destroy(&lock);
    puts("Program finished.");
    return 0;
}
