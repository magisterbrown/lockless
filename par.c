#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define SZ 20
int arr[SZ];
int stop;

void* fill_map(void* inp)
{
    int* a = inp;
    int i = 0;
    for(;;) {
       arr[i] = *a; 
       i = (i+1)%SZ;
       if(stop)
           pthread_exit(0);
    }
}
int main(void) 
{
    pthread_t t1;
    pthread_t t2;
    int a=1;
    int b=2;
    pthread_create(&t2, NULL, fill_map, &a);
    pthread_create(&t1, NULL, fill_map, &b);
    usleep(1000);
    stop = 1;
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    for(int i=0;i<SZ;i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
