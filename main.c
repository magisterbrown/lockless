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

struct Refcounter {
    Element *el;
    int version;
};

typedef struct {
    size_t size;
    struct Refcounter elements[];
} Hmap;

extern Element* load_exclusive(Element** pt);
extern int store_exclusive(Element* val, Element** addr);

Hmap* create_hmap(size_t size) {
    Hmap* pt = malloc(sizeof(Hmap)+sizeof(struct Refcounter)*size);
    for(int i=0;i<size;i++) {
        pt->elements[i].el = malloc(sizeof(Element));
        pt->elements[i].el->key = 9;
    }
    pt->size = size;
    return pt;
}

int set_inmap(Hmap* map, int key, char* value) {
    int idx = key%map->size;
    Element *new = malloc(sizeof(Element));
    Element *curr = load_exclusive(&map->elements[idx].el);
    int ct1, ct0;
    do {
        ct0 = map->elements[idx].version;
        int dummy = ct0;
        for(int i=0;i<sizeof(Element);i++) {
            unsigned char byte = ((unsigned char*)curr)[i+ct1^ct1];
            dummy ^= byte;
            ((unsigned char*)new)[i] = byte;
        }
        ct1 = map->elements[idx+dummy^dummy].version;
    } while(ct0!=ct1);
    // TODO edit
    unsigned char dummy = 0;
    for(int i=0;i<sizeof(Element);i++) 
        dummy ^= ((unsigned char*)new)[i];
    int res = store_exclusive(new, &map->elements[idx+dummy^dummy].el);

defer:
    free(new);
    int res = 0;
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

#define SZ 20

#define NTH 4

int main(void) 
{
    conc = create_hmap(SZ);
    char* aaa = "aaaaaaa";
    set_inmap(conc, 0, aaa);

    return 0;
}
