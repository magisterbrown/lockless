#include <stdio.h>
extern void* load_exclusive(void *pt);
extern int store_exclusive(void* val, void *addr);
#define SZ 5
int main() {
    int *arrp[SZ];
    int arr[SZ];
    for(int i=0;i<SZ;i++) {
        arrp[i] = &arr[i];
    }
    int *pt = load_exclusive(&arrp[3]);
    arrp[3] = &arr[1];
    int res = store_exclusive(&arr[0], &arrp[3]);

   printf("hehehe %d\n", res); 
}
