/* pqi2img - turn a PowerQuest Drive Image file (.PQI) into a raw disk image.
 *
 *   gcc -O2 -o pqi2img pqi2img.c -lz
 *   ./pqi2img EMU-DELL.PQI disk.img      then: 7z l disk.img
 *
 * Reads the .PQI only. The result is a sparse file: unused sectors are empty.
 * Tested with the two images of 2002 on the JSM-5610LV disc (one FAT16
 * partition each). Images with several partitions or files are not supported.
 *
 * Format, worked out from these two files:
 *   10000h  volume header. +20h: number of sectors. +48h: sectors stored.
 *   10200h  zlib stream: one bit per sector, lowest bit first, 1 = stored.
 *   then    blocks, each for 32768 bytes of the stored sectors, up to the end.
 * A block is a bit stream of 16-bit words, low byte first, highest bit first:
 *   81 00, then min (3 bits), max (5 bits), then max-min+7 lengths of 4 bits.
 *   These give a prefix code for the 336 lengths of the main code:
 *     0 = unused, n = length min+n, then six run codes:
 *     2 or 3 zeros; more zeros: 3 bits+4, if 7 then 7-bit groups from 11 on;
 *     previous length 2 or 3 times; more: 3 bits+4, then 3-bit groups.
 *   Main code: 0-255 byte. 256-318 match of 3, 4 or 5 bytes in 21 distance
 *   classes. 319-333 match of 6 to 20 bytes. 334 longer match. 335 end.
 *   After the end code the block is filled up to a full word.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <zlib.h>
#define BLOCK 32768
static const uint8_t *D; static size_t N, base; static uint64_t bp; static int bad;
static unsigned bit(void)
{
    size_t w = base + (bp >> 4) * 2;
    if (w + 1 >= N) { bad = 1; return 0; }
    unsigned b = (D[w] | D[w + 1] << 8) >> (15 - (bp & 15)) & 1; bp++; return b;
}
static unsigned get(int n) { unsigned v = 0; while (n--) v = v << 1 | bit(); return v; }
typedef struct { int count[33], symbol[400]; } Code;
static int make(Code *c, const int *len, int n)      /* 1 if the code is complete */
{
    int k = 0; double sum = 0; memset(c->count, 0, sizeof c->count);
    for (int l = 1; l <= 32; l++) for (int i = 0; i < n; i++)
        if (len[i] == l) { c->symbol[k++] = i; c->count[l]++; sum += 1.0 / (double)(1ull << l); }
    return sum == 1.0;
}
static int next(Code *c)
{
    int code = 0, first = 0, index = 0;
    for (int l = 1; l <= 32; l++) {
        code |= bit(); int n = c->count[l];
        if (code - n < first) return c->symbol[index + code - first];
        index += n; first = (first + n) << 1; code <<= 1;
    }
    bad = 1; return 0;
}
static unsigned distance(void)
{ static const int b[4] = {0, 32, 160, 672}; int c = get(2); return get(5 + 2 * c) + b[c] + 1; }
static unsigned longlen(void)
{
    unsigned v = get(4); if (v < 15) return 21 + v;
    v = get(8); if (v < 255) return 36 + v;
    v = get(12); if (v < 4095) return 291 + v;
    return 4386 + get(16);
}
static size_t block(size_t at, uint8_t *out, int *outlen)   /* bytes used, 0 = error */
{
    static const int extra[21] = {0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9};
    int start[21], x = 1, L[64] = {0}, M[336], k = 0, prev = 0, w = 0; Code p, m;
    for (int i = 0; i < 21; i++) { start[i] = x; x += 1 << extra[i]; }
    base = at; bp = 0; bad = 0;
    if (get(16) != 0x0081) return 0;
    int mn = get(3), mx = get(5), n = mx - mn + 7;
    if (n < 7 || n > 40) return 0;
    for (int i = 0; i < n; i++) L[i] = get(4);
    if (!make(&p, L, n)) return 0;
    while (k < 336) {
        int s = next(&p), run = 1; if (bad) return 0;
        if (mn + s > mx) {
            int q = mn + s - mx - 1;
            if (q % 3 < 2) run = 2 + q % 3;
            else if ((run = get(3)) < 7) run += 4;
            else { int b = q >= 3 ? 3 : 7, all = (1 << b) - 1, v; run = 11;
                   do { v = get(b); run += v; } while (v == all && !bad); }
            if (q < 3) prev = 0;
        } else prev = s ? mn + s : 0;
        if (k + run > 336) return 0;
        while (run--) M[k++] = prev;
    }
    if (!make(&m, M, 336)) return 0;
    for (;;) {
        int s = next(&m); unsigned d, l; if (bad) return 0;
        if (s == 335) break;
        if (s < 256) { if (w >= BLOCK) return 0; out[w++] = s; continue; }
        if (s == 334) { d = distance(); l = longlen(); }
        else if (s >= 319) { d = distance(); l = s - 313; }
        else { int q = (s - 256) / 3; l = 3 + (s - 256) % 3; d = start[q] + get(extra[q]); }
        if (bad || d > (unsigned)w || w + l > BLOCK) return 0;
        while (l--) { out[w] = out[w - d]; w++; }
    }
    *outlen = w; return ((bp + 15) >> 4) * 2;
}
static uint32_t u32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
int main(int argc, char **argv)
{
    if (argc != 3) { fprintf(stderr, "usage: pqi2img in.PQI out.img\n"); return 2; }
    FILE *f = fopen(argv[1], "rb"); if (!f) { perror(argv[1]); return 1; }
    fseek(f, 0, SEEK_END); N = ftell(f); rewind(f);
    uint8_t *d = malloc(N); if (!d || fread(d, 1, N, f) != N || N < 0x10400) return 1; fclose(f); D = d;
    uint32_t sectors = u32(d + 0x10014), stored = u32(d + 0x10048);
    if (u32(d + 0x10020)) sectors = u32(d + 0x10020);
    size_t mapsize = sectors / 8 + 4096; uint8_t *map = calloc(1, mapsize);
    z_stream z = {0}; inflateInit(&z);
    z.next_in = d + 0x10200; z.avail_in = N - 0x10200; z.next_out = map; z.avail_out = mapsize;
    if (inflate(&z, Z_FINISH) != Z_STREAM_END) { fprintf(stderr, "no sector map\n"); return 1; }
    size_t at = z.next_in - d; inflateEnd(&z);
    f = fopen(argv[2], "wbx"); if (!f) { perror(argv[2]); return 1; }
    uint8_t out[BLOCK]; int len; uint32_t s = 0; uint64_t done = 0; size_t used;
    while (at < N) {
        if (!(used = block(at, out, &len))) { fprintf(stderr, "bad block at %zx\n", at); return 1; }
        for (int i = 0; i + 512 <= len; i += 512, s++, done++) {
            while (s < sectors && !(map[s >> 3] >> (s & 7) & 1)) s++;
            if (s >= sectors) { fprintf(stderr, "more data than sectors\n"); return 1; }
            fseeko(f, (off_t)s * 512, SEEK_SET); fwrite(out + i, 1, 512, f);
        }
        at += used;
    }
    fseeko(f, (off_t)sectors * 512 - 1, SEEK_SET); fputc(0, f); fclose(f);
    printf("%u sectors, %llu stored, header says %u\n", sectors, (unsigned long long)done, stored);
    return 0;
}
