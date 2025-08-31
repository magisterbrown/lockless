#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <assert.h>

typedef struct {
    int key;
    int value;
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

int set(Hmap* map, int key, int value) {
    int idx = key%map->size;
    pthread_spin_trylock(&map->lock);
    Element *el = &(map->elements[idx]);
    //if(el->taken && el->key != key)
    //    return -1;
    el->taken = 1;
    el->key = key;
    el->value = value;
    pthread_spin_unlock(&map->lock);
    return value;
}

int get(Hmap* map, int key) {
    int idx = key%map->size;
    pthread_spin_trylock(&map->lock);
    Element *el = &(map->elements[idx]);
    int res = el->taken ? el->value : -1;
    pthread_spin_unlock(&map->lock);
    return res;
}

#define A 1664525
#define C 1013904223

struct Input {
    Hmap *map;
    int seed;
    int* stop;
};

void* fill_map(void* inp_gen) {
    struct Input* inp = inp_gen;
    Hmap* conc = inp->map;
    do {
        int idx = 0;
        for(int i=0;i<40;i++) {
            idx = inp->seed+A*idx+C;
            set(conc, idx, i);
        }
    } while(!*inp->stop);
    printf("On it\n");
    //pthread_exit(0);
    return NULL;
}
void print_map(Hmap* map) {

    for(int i=0;i<map->size;i++) {
        Element* el = &(map->elements[i]);
        if(el->taken) {
            printf("%d: %d==%d\n", el->key, el->value, get(map, el->key));
        }
    }

}
#define SZ 20
int main(void) 
{
    pthread_t t1;
    pthread_t t2;
    int stop = 0;
    Hmap* conc = create_hmap(SZ);
    Hmap* map_s1 = create_hmap(SZ);
    Hmap* map_s2 = create_hmap(SZ);
    int imms = 1;
    fill_map(&(struct Input){.map=map_s1, .seed=1, .stop=&imms});
    fill_map(&(struct Input){.map=map_s2, .seed=2, .stop=&imms});
    pthread_create(&t1, NULL, fill_map, &(struct Input){.map=conc, .seed=1, .stop=&stop});
    pthread_create(&t2, NULL, fill_map, &(struct Input){.map=conc, .seed=2, .stop=&stop});
    usleep(100 * 1000);
    __asm__ __volatile__("dsb sy" ::: "memory");

        for(int i=0;i<conc->size;i++) {
            Element* el = &(conc->elements[i]);
            if(el->taken) {
                int v1 = get(map_s1, el->key);
                int v2 = get(map_s2, el->key);
                if(el->value != v1 && el->value!=v2)
                    printf("Collision %d: %d map1:%d map2:%d\n", el->key, el->value, v1, v2);
            }
        }
    __asm__ __volatile__("dsb sy" ::: "memory");
    stop = 1;
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);


    return 0;
}
