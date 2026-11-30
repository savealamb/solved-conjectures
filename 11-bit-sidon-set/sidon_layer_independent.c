/* Independently enumerate one layer in a nine-space. Anchor a point at zero,
   enumerate increasing coordinates, and test its new differences directly.
   Translation duplicates can be removed after a complete layer is found. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { N=512, W=8, MAX_K=16 };
static int target, all, inside_count, selected[MAX_K], cap_count, bounds[N], inverse[N];
static unsigned char par[N][N];
static uint64_t adj[N][W], internal[W];
static int get(const uint64_t *s,int d) { return (s[d/64]>>(d%64))&1; }
static void toggle(uint64_t *s,int d) { s[d/64]^=UINT64_C(1)<<(d%64); }

static int emit(void) {
    for (int u=0;u<cap_count;++u) {
        int ones=0;
        for (int i=0;i<target;++i) ones+=par[u][selected[i]];
        if (ones>bounds[u] || target-ones>bounds[u]) return 0;
    }
    for (int i=0;i<target;++i) printf("%d%c",inverse[selected[i]],i+1==target?'\n':' ');
    return !all;
}
static int canonical_inside(void) {
    /* Only the lexicographically least translate through zero is needed. */
    uint64_t s[W]={0};
    for (int i=0;i<inside_count;++i) toggle(s,selected[i]);
    for (int j=1;j<inside_count;++j) {
        uint64_t translated[W]={0};
        for (int i=0;i<inside_count;++i) toggle(translated,selected[i]^selected[j]);
        for (int w=0;w<W;++w) {
            uint64_t diff=s[w]^translated[w];
            if (!diff) continue;
            if (translated[w] & (diff & -diff)) return 0;
            break;
        }
    }
    return 1;
}
static int extend(int depth, uint64_t choices[W], int count) {
    if (depth==inside_count && !canonical_inside()) return 0;
    if (depth==target) return emit();
    int start=depth<inside_count ? 0 : W/2;
    int end=depth<inside_count ? W/2 : W;
    for (int w=start;w<end;++w) {
        while (choices[w]) {
            if (count<target-depth) return 0;
            int x=64*w+__builtin_ctzll(choices[w]);
            choices[w]&=choices[w]-1;
            --count;
            int i=0;
            while (i<depth && !get(internal,x^selected[i])) ++i;
            if (i!=depth) continue;
            uint64_t next[W]={0};
            int n=0;
            for (int v=w;v<W;++v) {
                next[v]=choices[v]&adj[x][v];
                n+=__builtin_popcountll(next[v]);
            }
            if (n<target-depth-1) continue;
            for (i=0;i<depth;++i) toggle(internal,x^selected[i]);
            selected[depth]=x;
            if (extend(depth+1,next,n)) return 1;
            for (i=0;i<depth;++i) toggle(internal,x^selected[i]);
        }
    }
    return 0;
}
int main(int argc,char **argv) {
    if (argc<3 || strcmp(argv[2],"9")) return 2;
    target=atoi(argv[1]);
    if (target<2 || target>MAX_K) return 2;
    int cap=0;
    for (int i=3;i<argc;++i) {
        if (!strcmp(argv[i],"--all")) all=1;
        else if (!strcmp(argv[i],"--cap") && i+1<argc) cap=atoi(argv[++i]);
        else return 2;
    }
    int base[N],n=0,x;
    uint64_t forbidden[W]={1};
    while (scanf("%d",&x)==1) {
        if (x<0 || x>=N || n==N) return 2;
        for (int j=0;j<n;++j) {
            int d=x^base[j];
            if (get(forbidden,d)) return 3;
            toggle(forbidden,d);
        }
        base[n++]=x;
    }
    if (!feof(stdin) || !n) return 2;
    int split=1, bias=-1;
    for (int u=1;u<N;++u) {
        int ones=0;
        for (int i=0;i<n;++i) ones+=__builtin_parity(u&base[i]);
        int b=abs(n-2*ones);
        if (b>bias) { bias=b; split=u; }
    }
    int pivot=split & -split, forward[N];
    for (int v=0;v<N;++v) {
        int image=(v&(pivot-1)) | ((v>>1)&~(pivot-1)) | (__builtin_parity(v&split)<<8);
        forward[v]=image;
        inverse[image]=v;
    }
    memset(forbidden,0,sizeof forbidden);
    toggle(forbidden,0);
    for (int i=0;i<n;++i) {
        base[i]=forward[base[i]];
        for (int j=0;j<i;++j) toggle(forbidden,base[i]^base[j]);
    }
    if (cap) {
        for (int limit=0;limit<target;++limit) for (int u=1;u<N;++u) {
            int ones=0;
            for (int j=0;j<n;++j) ones+=__builtin_parity(base[j]&u);
            int b=cap-(ones>n-ones?ones:n-ones);
            if (2*b<target) { puts("exhausted"); return 0; }
            if (b!=limit) continue;
            bounds[cap_count]=b;
            for (int v=0;v<N;++v) par[cap_count][v]=__builtin_parity(u&v);
            ++cap_count;
        }
    }
    for (int i=0;i<N;++i) for (int j=i+1;j<N;++j)
        if (!get(forbidden,i^j)) toggle(adj[i],j);
    for (inside_count=(target+1)/2;inside_count<=target;++inside_count) {
        if (cap && inside_count > cap-(n+bias)/2) continue;
        uint64_t choices[W];
        int count=0;
        for (int w=0;w<W;++w) {
            choices[w]=adj[0][w];
            count+=__builtin_popcountll(choices[w]);
        }
        selected[0]=0;
        if (extend(1,choices,count)) return 0;
    }
    puts("exhausted");
    return 0;
}
