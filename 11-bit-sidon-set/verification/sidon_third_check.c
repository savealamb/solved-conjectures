/* Independent check for the last of four cosets. Read the same shape lists
   as sidon_two_cosets.c. Use direct translated-set membership and enumerate
   cliques in a fixed graph, then check the candidate's internal differences. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { N=512, MAX_K=16 };
typedef struct { int x[MAX_K]; uint64_t diff[8]; } Shape;
typedef struct { size_t count; Shape *list; } Group;
static Group group[MAX_K+1];
static int base[64], nb, target=49, path[MAX_K];
static uint64_t fixed[8], blocked[8];
static unsigned long long pairs, by_count, by_graph;

static int read_int(int limit) {
    int x;
    if (scanf("%d",&x)!=1 || x<0 || x>=limit) exit(2);
    return x;
}
static void mark(uint64_t bits[8], int d) {
    uint64_t bit=UINT64_C(1)<<(d%64);
    if (!d || (bits[d/64]&bit)) exit(3);
    bits[d/64]|=bit;
}
static int available(int d) { return !(blocked[d/64] & (UINT64_C(1)<<(d%64))); }

static int clique(int depth, const int *choices, int n, int need) {
    if (depth==need) {
        unsigned char seen[N]={0};
        for (int i=0;i<depth;++i) for (int j=0;j<i;++j) {
            int d=path[i]^path[j];
            if (seen[d]) return 0;
            seen[d]=1;
        }
        return 1;
    }
    for (int i=0;n-i>=need-depth;++i) {
        int next[N], size=0;
        for (int j=i+1;j<n;++j)
            if (available(choices[j]^choices[i])) next[size++]=choices[j];
        path[depth]=choices[i];
        if (clique(depth+1,next,size,need)) return 1;
    }
    return 0;
}
int main(int argc, char **argv) {
    if (argc==2) target=atoi(argv[1]);
    if (argc>2 || target<48 || target>64) return 2;
    nb=read_int(target);
    for (int i=0;i<nb;++i) {
        base[i]=read_int(N);
        for (int j=0;j<i;++j) mark(fixed,base[i]^base[j]);
    }
    for (;;) {
        int k=read_int(MAX_K+1);
        if (!k) break;
        Group *g=&group[k];
        if (g->list || scanf("%zu",&g->count)!=1) return 2;
        g->list=calloc(g->count,sizeof(Shape));
        if (g->count && !g->list) return 2;
        for (size_t i=0;i<g->count;++i) for (int j=0;j<k;++j) {
            Shape *p=&g->list[i];
            p->x[j]=read_int(N);
            for (int h=0;h<j;++h) mark(p->diff,p->x[j]^p->x[h]);
        }
    }
    for (int k=1;k<=MAX_K;++k) for (size_t i=0;i<group[k].count;++i) {
        Shape *p=&group[k].list[i];
        unsigned char ab[N]={0};
        for (int j=0;j<nb;++j) for (int h=0;h<k;++h) ab[base[j]^p->x[h]]=1;
        for (int l=1;l<=k;++l) {
            int need=target-nb-k-l;
            if (need<0 || need>l) continue;
            for (size_t j=(k==l ? i+1 : 0);j<group[l].count;++j) {
                Shape *q=&group[l].list[j];
                int w=0;
                while (w<8 && !(p->diff[w]&q->diff[w])) ++w;
                if (w<8) continue;
                ++pairs;
                for (w=0;w<8;++w) blocked[w]=fixed[w]|p->diff[w]|q->diff[w];
                int options[N], count=0;
                for (int y=0;y<N;++y) {
                    int h=0;
                    while (h<l && !ab[y^q->x[h]]) ++h;
                    if (h==l) options[count++]=y;
                }
                if (count<need) { ++by_count; continue; }
                if (clique(0,options,count,need)) {
                    printf("solution");
                    for (int h=0;h<nb;++h) printf(" %d",base[h]);
                    for (int h=0;h<k;++h) printf(" %d",512+p->x[h]);
                    for (int h=0;h<l;++h) printf(" %d",1024+q->x[h]);
                    for (int h=0;h<need;++h) printf(" %d",1536+path[h]);
                    puts("");
                    return 0;
                }
                ++by_graph;
            }
        }
    }
    fprintf(stderr,"certificates %llu %llu\n",by_count,by_graph);
    printf("exhausted %llu\n",pairs);
    return 0;
}
