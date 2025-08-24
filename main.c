#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int vl;
    void* next;
} Node;

typedef struct {
    int size;
    Node* head;
    Node* tail;
} LList;

LList* create_list() {
    return malloc(sizeof(LList));
}

void append(LList *container, int value) {
    Node *pt = malloc(sizeof(Node));
    pt->vl = value;
    if(container->tail == NULL)
        container->head=pt;
    else
        container->tail->next = pt;
    container->tail=pt;
    container->size+=1;
}


int main(void) 
{
    LList* conc = create_list();
    for(int i=0;i<20;i++) {
        append(conc, i);
    }
    printf("Size %d\n", conc->size);
    Node* pt = conc->head;
    for(int i=0;i<conc->size;i++) {
        printf("%d ", pt->vl);
        pt = pt->next;
    }
    printf("\n");
        

    return 0;
}
