#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>

#define CH 10

typedef struct {
    int key;
    char value[CH];
    unsigned char taken;
} Element;

typedef struct {
    size_t size;
    pthread_spinlock_t lock;
    Element elements[];
} Hmap;

Hmap* create_hmap(size_t size) {
    Hmap* pt = malloc(sizeof(Hmap)+sizeof(Element)*size);
    pt->size = size;
    return pt;
}

int set(Hmap* map, int key, char* value) {
    int idx = key%map->size;
    //pthread_spin_trylock(&map->lock);
    Element *el = &(map->elements[idx]);
    if((el->taken && el->key != key) || strlen(value)>CH)
        return -1;
    el->taken = 1;
    el->key = key;
    //for(int i=0;i<CH && value[i] != NULL; i++) {
    //    el->value[i] = value[i];
    //}
    strcpy(el->value, value);
    //pthread_spin_unlock(&map->lock);
    //
    return 0;
}

char* get(Hmap* map, int key) {
    int idx = key%map->size;
    //pthread_spin_trylock(&map->lock);
    Element* el = &(map->elements[idx]);
    char* res = el->taken ? el->value : 0;
    //pthread_spin_unlock(&map->lock);
    return res;
}

#define A 1664525
#define C 1013904223

struct Input {
    Hmap *map;
    int seed;
    int* stop;
};

int stop;
Hmap* conc;

void* fill_map(void* inp) {
    char* val = inp;
    do {
        set(conc, 0, val);
    } while(!stop);
    return NULL;
}
#define SZ 20
int main(void) 
{
    pthread_t t1;
    pthread_t t2;
    stop = 0;
    conc = create_hmap(SZ);
    pthread_create(&t1, NULL, fill_map, "aaaaaaa");
    pthread_create(&t2, NULL, fill_map, "bbbbbbb");
    printf("%s\n", get(conc, 0));
    __asm__ __volatile__("dsb sy" ::: "memory");
    stop = 1;
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);


    return 0;
}
