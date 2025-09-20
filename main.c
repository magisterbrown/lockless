#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>
#include <stdint.h>
#include <stdatomic.h>

#define CH 10

typedef struct {
    int key;
    char value[CH];
    unsigned char taken;
} Element;

typedef struct {
    Element* el;
    int check0;
    int check1;
} SubElement;

typedef struct {
    size_t size;
    Element *elements[];
} Hmap;

Hmap* create_hmap(size_t size) {
    Hmap* pt = malloc(sizeof(Hmap)+sizeof(Element*)*size);
    pt->size = size;
    return pt;
}

int set_inmap(Hmap* map, int key, char* value) {
    if(strlen(value)>CH) return -1;
    int res; 
    int idx = key%map->size;
    Element *new = malloc(sizeof(Element));
    new->taken = 1;
    new->key = key;
    strcpy(new->value, value);
    Element reader;
    for(;;) {
        Element *el = map->elements[idx];
        if(el != NULL && el->taken && el->key != key){
            res = -1;
            goto defer;
        }
        atomic_compare_exchange_weak(&map->elements[idx], &el, new);
    }
    res = 0;
defer:
    free(new);
    return res;
}

char* get(Hmap* map, int key) {
    int idx = key%map->size;
    Element* el = map->elements[idx];
    char* res = el->taken ? el->value : 0;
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
        set_inmap(conc, 0, val);
    } while(!stop);
    return NULL;
}
#define SZ 20

#define NTH 4

int main(void) 
{
    pthread_t th[NTH];
    struct timeval end, begin;
    stop = 0;
    conc = create_hmap(SZ);
    char* eee = "eeeeeee";
    char* aaa = "aaaaaaa";
    set_inmap(conc, 0, aaa);
    for(int i=0;i<NTH;i++) {
        if(i%2)
            pthread_create(&th[i], NULL, fill_map, eee);
        else
            pthread_create(&th[i], NULL, fill_map, aaa);
    }
    char res[CH];
    gettimeofday(&begin, NULL);
    int total = 0;
    __asm__ __volatile__("dsb sy" ::: "memory");
    for(;;) {
        //strcpy(res, get(conc, 0));
        //if(strcmp(res, aaa)!=0 && strcmp(res, eee)!=0)
        //    printf("%s\n", res);

        gettimeofday(&end, NULL);
        uint64_t dur = (end.tv_sec - begin.tv_sec) * 1000000 + end.tv_usec - begin.tv_usec;
        total++;
        if(dur>100*1000)
            break;
    }

    __asm__ __volatile__("dsb sy" ::: "memory");
    stop = 1;
    for(int i=0;i<NTH;i++)
        pthread_join(th[i], NULL);
    printf("N reads %d\n", total);

    return 0;
}
