/* Read a ten-bit Sidon layer on stdin. Find a compatible layer of the given size. */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { space = 1024 };
static int layer_size = space;
static bool emit_all;
static int checks, cap_row[space], cap_value[space];
static unsigned char parity[space][space];
static bool blocked[space], used[space];
static int chosen[space], target, smallest;

static bool search(int depth, const int *candidates, int count)
{
    if (depth == target) {
        for (int j = 0; j < checks; ++j) {
            int ones = 0;
            const unsigned char *row = parity[cap_row[j]];
            for (int i = 0; i < target; ++i) ones += row[chosen[i]];
            if (ones > cap_value[j] || target-ones > cap_value[j]) return false;
        }
        for (int i = 0; i < depth; ++i)
            printf("%d%c", chosen[i], i + 1 == depth ? '\n' : ' ');
        return !emit_all;
    }
    for (int pos = 0; count - pos >= target - depth; ++pos) {
        int x = candidates[pos];
        /* Translation by smallest exchanges the first two points.
           Choose the orientation with the smaller possible third point. */
        if (depth == 2 && x > (x ^ smallest))
            continue;

        int next[space], remaining = 0;
        for (int j = pos + 1; j < count; ++j) {
            int d = x ^ candidates[j];
            if (d > smallest && !blocked[d] && !used[d])
                next[remaining++] = candidates[j];
        }
        if (remaining < target - depth - 1)
            continue;
        for (int i = 0; i < depth; ++i)
            used[x ^ chosen[i]] = true;
        chosen[depth] = x;
        if (search(depth + 1, next, remaining))
            return true;
        for (int i = 0; i < depth; ++i)
            used[x ^ chosen[i]] = false;
    }
    return false;
}

int main(int argc, char **argv)
{
    if (argc >= 3 && strcmp(argv[argc-1], "--all") == 0) {
        emit_all = true;
        --argc;
    }
    int cap = 0;
    if (argc == 5 && strcmp(argv[3], "--cap") == 0) {
        cap = atoi(argv[4]);
        if (cap <= 0) return 2;
        argc -= 2;
    }
    if (argc == 3 && strcmp(argv[2], "9") == 0)
        layer_size = 512;
    else if (argc != 2)
        return 2;
    if ((target = atoi(argv[1])) < 2 || target > 46)
        return 2;
    int layer[space], size = 0, x;
    while (scanf("%d", &x) == 1) {
        if (x < 0 || x >= layer_size || size == layer_size)
            return 2;
        for (int i = 0; i < size; ++i) {
            int d = x ^ layer[i];
            if (d == 0 || blocked[d])
                return 2;
            blocked[d] = true;
        }
        layer[size++] = x;
    }
    if (!feof(stdin) || size == 0)
        return 2;
    if (cap) {
        /* Each nonzero character has two extensions to the union of
           the layers, allowing their larger halves to be aligned. */
        int limits[space] = {0};
        for (int u = 1; u < layer_size; ++u) {
            int ones = 0;
            for (int i = 0; i < size; ++i) ones += __builtin_parity(u & layer[i]);
            limits[u] = cap - (ones > size-ones ? ones : size-ones);
            if (2*limits[u] < target) {
                puts("exhausted");
                return 0;
            }
        }
        for (int limit = 0; limit < target; ++limit)
            for (int u = 1; u < layer_size; ++u) {
                if (limits[u] != limit) continue;
                cap_row[checks] = u;
                cap_value[checks++] = limit;
                for (int v = 0; v < layer_size; ++v)
                    parity[u][v] = __builtin_parity(u & v);
            }
    }
    int bucket = 1;
    while (layer_size / bucket >= target)
        bucket *= 2;
    for (smallest = 1; smallest < bucket; ++smallest) {
        if (blocked[smallest])
            continue;
        int candidates[space], count = 0;
        for (int y = smallest + 1; y < layer_size; ++y)
            if ((y ^ smallest) > smallest && !blocked[y] && !blocked[y ^ smallest])
                candidates[count++] = y;
        chosen[0] = 0;
        chosen[1] = smallest;
        used[smallest] = true;
        if (search(2, candidates, count))
            return 0;
        used[smallest] = false;
    }
    puts("exhausted");
    return 0;
}
