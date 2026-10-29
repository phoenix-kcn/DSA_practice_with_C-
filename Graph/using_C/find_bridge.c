#include <stdio.h>
#include <stdlib.h>

struct Node {
    int nodeid;
    int ns[100];
    int ncount;
};

struct Graph{
    struct Node *nodes[100];
    int nodecount;
} g;

void createnode(int n){
    int i=0;
    for(i=0; i<g.nodecount; i++){
        if(g.nodes[i]->nodeid == n) {
            return;
        }
    }

    struct Node *newnode = (struct Node *)malloc(sizeof(struct Node));
    g.nodes[i] = newnode;
    newnode->nodeid = n;
    newnode->ncount = 0;
    g.nodecount++; 
}

struct Node *getnode(int n){

    for(int i=0; i < g.nodecount; i++){
        if(g.nodes[i]->nodeid == n) {
            return g.nodes[i];
        }
    }

    return NULL;
}

void addneighbour(int nodeid, int nei){
    struct Node *p = getnode(nodeid);
    int i=0;

    for(i=0; i<p->ncount; i++){
        if(p->ns[i] == nei) return;
    }

    p->ns[i] = nei;
    p->ncount++;
}

void printgraph(){
    struct Node *p;

    for(int i=0; i<g.nodecount; i++){
        p = g.nodes[i];
        printf("\nNode %d: ", p->nodeid);
        
        for(int j=0; j<p->ncount; j++){
            printf("%d ",p->ns[j]);
        }
    }
}

int isinpath(int *path, int pncount, int n){
    for(int i=0; i<pncount; i++){
        if(path[i] == n) return 1;
    }
    return 0;
}

int cnt = 0;

void printpath(int *path, int pncount){
    cnt++;
}

void findpath(int s, int d, int *path, int pncount){
    if(s == d){
        path[pncount] = s;
        pncount = pncount + 1;
        printpath(path, pncount);
        return;
    } else {
        int ip = isinpath(path, pncount, s); // path = [1, 2], pncount = 2, s = 1; ip = 1;
        if(ip == 1) return;

        else {
            path[pncount] = s; // path = [1, 2]
            pncount = pncount + 1; // pncount = 2

            struct Node *p = getnode(s);
            for(int i=0; i<p->ncount; i++){
                int nei = p->ns[i];
                findpath(nei, d, path, pncount); // findpath(4, 5, [1, 2], 2)
            }
        }
    }
}

int main(){
    g.nodecount = 0;
    int edgecount, n1, n2;
    int path[100];

    scanf("%d", &edgecount);
    for(int i=0; i<edgecount; i++){
        scanf("%d%d", &n1, &n2);

        createnode(n1);
        createnode(n2);
        addneighbour(n1, n2);
        addneighbour(n2, n1);
    }
    
    for(int i=0; i<g.nodecount; i++){ // nodecount = 5, g.nodes[] = {1add, 2add, 3add, 4add, 5add}
        for(int j=0; j<g.nodes[i]->ncount; j++){ //
            cnt = 0;
            int s = g.nodes[i]->nodeid; // 1
            int d = g.nodes[i]->ns[j]; // 2
            findpath(s, d, path, 0);
            if(cnt==1){
                printf("from %d to %d\n", s, d);
            }
        }
    }
    return 0;
}

/*
6
1 2
1 3
2 4
2 5
3 4
4 5

10
1 2
1 3
2 3
2 4
3 4
5 3
5 6
5 7
6 7
7 8
*/