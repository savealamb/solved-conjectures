/* Join independently normalized layers over two quotient bits.
   Input is the fixed low layer, then groups of shapes supplied by the
   exhaustive one-layer generator. Each group's number of rows is explicit. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { DIM_SPACE=512, WORDS=8, MAX_SHAPE=16, MAX_TARGET=64 };
typedef struct {
    uint64_t differences[WORDS];
    int p[MAX_SHAPE];
} Shape;
typedef struct {
    Shape *shapes;
    size_t count, words;
    uint64_t *incidence;
} Group;

static Group groups[MAX_SHAPE+1];
static int base[MAX_TARGET], nbase, found[MAX_SHAPE], target=49;
static uint64_t base_diff[WORDS], blocked[WORDS];
static unsigned long long joins;

static int has(const uint64_t *s, int x) { return (s[x/64] >> (x%64)) & 1; }
static void toggle(uint64_t *s, int x) { s[x/64] ^= UINT64_C(1) << (x%64); }

static int point(void) {
    int x;
    if (scanf("%d",&x)!=1 || x<0 || x>=DIM_SPACE) exit(2);
    return x;
}

static void new_diff(uint64_t *s, int x) {
    if (!x || has(s,x)) exit(3);
    toggle(s,x);
}

static void read_groups(void) {
    int k=-1;
    while (scanf("%d",&k)==1 && k!=0) {
        if (k<2 || k>MAX_SHAPE || groups[k].shapes) exit(2);
        Group *g=&groups[k];
        if (scanf("%zu",&g->count)!=1) exit(2);
        g->words=(g->count+63)/64;
        if (!g->count) continue;
        g->shapes=calloc(g->count,sizeof(Shape));
        g->incidence=calloc(DIM_SPACE*g->words,sizeof(uint64_t));
        if (!g->shapes || !g->incidence) exit(3);
        for (size_t i=0;i<g->count;++i) {
            Shape *q=&g->shapes[i];
            for (int j=0;j<k;++j) {
                q->p[j]=point();
                for (int h=0;h<j;++h) {
                    int d=q->p[j]^q->p[h];
                    if (has(base_diff,d)) exit(3);
                    new_diff(q->differences,d);
                    g->incidence[d*g->words+i/64] |= UINT64_C(1) << (i%64);
                }
            }
        }
    }
    if (k!=0 || ferror(stdin)) exit(2);
}

static int extend(int n, const int *choices, int count, int target) {
    if (n==target) return 1;
    for (int i=0;count-i>=target-n;++i) {
        int x=choices[i], next[DIM_SPACE], size=0;
        for (int j=i+1;j<count;++j)
            if (!has(blocked,x^choices[j])) next[size++]=choices[j];
        if (size<target-n-1) continue;
        for (int j=0;j<n;++j) toggle(blocked,x^found[j]);
        found[n]=x;
        if (extend(n+1,next,size,target)) return 1;
        for (int j=0;j<n;++j) toggle(blocked,x^found[j]);
    }
    return 0;
}

static void shifts(const Shape *b, int k, uint64_t allowed[64][WORDS]) {
    static const uint64_t low[6] = {
        UINT64_C(0x5555555555555555), UINT64_C(0x3333333333333333),
        UINT64_C(0x0f0f0f0f0f0f0f0f), UINT64_C(0x00ff00ff00ff00ff),
        UINT64_C(0x0000ffff0000ffff), UINT64_C(0x00000000ffffffff)
    };
    for (int w=0;w<WORDS;++w) allowed[0][w]=UINT64_MAX;
    for (int i=0;i<nbase;++i)
        for (int j=0;j<k;++j) {
            int d=base[i]^b->p[j];
            allowed[0][d/64] &= ~(UINT64_C(1) << (d%64));
        }
    /* Indexing by XOR of a low bit exchanges the two halves of each block. */
    for (int bit=0;bit<6;++bit) {
        int step=1<<bit;
        for (int s=0;s<step;++s)
            for (int w=0;w<WORDS;++w) {
                uint64_t v=allowed[s][w], m=low[bit];
                allowed[s+step][w]=((v&m)<<step) | ((v>>step)&m);
            }
    }
}

static void check_pair(const Shape *b, int k, const Shape *c, int l,
                       uint64_t allowed[64][WORDS], int need) {
    ++joins;
    uint64_t words[WORDS];
    int count=0;
    for (int w=0;w<WORDS;++w) {
        uint64_t v=UINT64_MAX;
        for (int i=0;i<l;++i) {
            int x=c->p[i];
            v &= allowed[x%64][w^(x/64)];
        }
        words[w]=v;
        count+=__builtin_popcountll(v);
    }
    if (count<need) return;
    int options[DIM_SPACE], size=0;
    for (int w=0;w<WORDS;++w) {
        blocked[w]=base_diff[w]|b->differences[w]|c->differences[w];
        while (words[w]) {
            options[size++]=64*w+__builtin_ctzll(words[w]);
            words[w]&=words[w]-1;
        }
    }
    if (extend(0,options,size,need)) {
        int result[MAX_TARGET], n=0;
        for (int j=0;j<nbase;++j) result[n++]=base[j];
        for (int j=0;j<k;++j) result[n++]=512+b->p[j];
        for (int j=0;j<l;++j) result[n++]=1024+c->p[j];
        for (int j=0;j<need;++j) result[n++]=1536+found[j];
        unsigned char checked[2048]={0};
        if (n!=target) exit(3);
        for (int i=0;i<n;++i)
            for (int j=0;j<i;++j) {
                int d=result[i]^result[j];
                if (!d || checked[d]) exit(3);
                checked[d]=1;
            }
        printf("solution");
        for (int i=0;i<n;++i) printf(" %d",result[i]);
        puts("");
        exit(0);
    }
}

int main(int argc, char **argv) {
    if (argc==2) target=atoi(argv[1]);
    if (argc>2 || target<48 || target>MAX_TARGET) return 2;
    if (scanf("%d",&nbase)!=1 || nbase<1 || nbase>=target) return 2;
    for (int i=0;i<nbase;++i) {
        base[i]=point();
        for (int j=0;j<i;++j) new_diff(base_diff,base[i]^base[j]);
    }
    read_groups();
    int remainder=target-nbase;
    for (int k=(remainder+2)/3;k<=MAX_SHAPE;++k) {
        for (size_t i=0;i<groups[k].count;++i) {
            Shape *b=&groups[k].shapes[i];
            uint64_t allowed[64][WORDS];
            shifts(b,k,allowed);
            int ds[MAX_SHAPE*(MAX_SHAPE-1)/2], nd=0;
            for (int j=0;j<k;++j)
                for (int h=0;h<j;++h) ds[nd++]=b->p[h]^b->p[j];
            for (int l=(remainder-k+1)/2;l<=k;++l) {
                Group *g=&groups[l];
                int need=remainder-k-l;
                if (need<0 || need>MAX_SHAPE || !g->count) continue;
                for (size_t w=(k==l ? i/64 : 0);w<g->words;++w) {
                    uint64_t ok=UINT64_MAX;
                    for (int j=0;j<nd;++j) ok &= ~g->incidence[ds[j]*g->words+w];
                    while (ok) {
                        size_t t=64*w+__builtin_ctzll(ok);
                        ok &= ok-1;
                        if (t<g->count && (k!=l || t>i))
                            check_pair(b,k,&g->shapes[t],l,allowed,need);
                    }
                }
            }
        }
    }
    printf("exhausted %llu\n",joins);
    return 0;
}
