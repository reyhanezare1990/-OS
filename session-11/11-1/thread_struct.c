#include <stdio.h>
#include <pthread.h>

struct Data
{
    int a;
    int b;
};

void *calculate_sum(void *arg)
{
    struct Data *data = (struct Data *)arg;

    int sum = data->a + data->b;

    printf("First number: %d\n", data->a);
    printf("Second number: %d\n", data->b);
    printf("Sum: %d\n", sum);

    return NULL;
}

int main()
{
    pthread_t thread;

    struct Data numbers = {10, 20};

    if (pthread_create(&thread, NULL, calculate_sum, &numbers) != 0)
    {
        printf("Thread creation failed.\n");
        return 1;
    }

    pthread_join(thread, NULL);

    return 0;
}