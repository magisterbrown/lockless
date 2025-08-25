#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int key;
    int value;
    unsigned char taken;
} Element;

typedef struct {
    size_t size;
    Element elements[];
} Hmap;

Hmap* create_hmap(size_t size) {
    Hmap* pt = malloc(sizeof(Hmap)+sizeof(Element)*size);
    pt->size = size;
    return pt;
}

int set(Hmap* map, int key, int value) {
    int idx = key%map->size;
    Element *el = &(map->elements[idx]);
    if(el->taken && el->key != key)
        return -1;
    el->taken = 1;
    el->key = key;
    el->value = value;
    return value;
}

#define A 1664525
#define C 1013904223


int main(void) 
{
    Hmap* conc = create_hmap(50);
    int idx = 0;
    for(int i=0;i<20;i++) {
        idx = A*idx+C;
        set(conc, idx, i);
    }
    printf("\n");
    for(int i=0;i<conc->size;i++) {
        Element* el = &(conc->elements[i]);
        if(el->taken) {
            printf("%d: %d\n", el->key, el->value);
        }
    }
        

    return 0;
}
