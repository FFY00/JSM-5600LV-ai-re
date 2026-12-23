/* wnaspi32.dll that sends every SCSI command to a program on TCP port 5600 (127.0.0.1) or the port in the environment variable VSEM_PORT, instead of a SCSI card.
   JEOL's software then runs without a microscope: see README.md. Build: build.sh
   Request:  'S', target, CDB length, direction (0 none, 1 in, 2 out), data length (4 bytes, low first), CDB, data if out
   Answer:   SCSI status (FF = no such device), sense length, data length (4 bytes, low first), sense, data */
#include <winsock2.h>
#include <windows.h>
typedef unsigned char u8;
static SOCKET s = INVALID_SOCKET; static CRITICAL_SECTION cs; static int up;
void *__cdecl memset(void *d, int c, size_t n) { u8 *p = d; while (n--) *p++ = c; return d; }
void *__cdecl memcpy(void *d, const void *a, size_t n) { u8 *p = d; const u8 *q = a; while (n--) *p++ = *q++; return d; }
static int tx(const void *b, int n) { const char *p = b; while (n > 0) { int k = send(s, p, n, 0); if (k <= 0) return 0; p += k; n -= k; } return 1; }
static int rx(void *b, int n) { char *p = b; while (n > 0) { int k = recv(s, p, n, 0); if (k <= 0) return 0; p += k; n -= k; } return 1; }
static int link_up(void) {
    WSADATA w; struct sockaddr_in a; int one = 1, port = 0; char e[8]; DWORD k = GetEnvironmentVariableA("VSEM_PORT", e, sizeof e);
    if (s != INVALID_SOCKET) return 1;
    if (k && k < sizeof e) for (const char *p = e; *p >= '0' && *p <= '9'; p++) port = port * 10 + *p - '0';
    WSAStartup(0x101, &w); s = socket(AF_INET, SOCK_STREAM, 0);
    memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(port ? port : 5600); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(s, (void *)&a, sizeof a)) { closesocket(s); s = INVALID_SOCKET; return 0; }
    setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (char *)&one, sizeof one); return 1;
}
__declspec(dllexport) DWORD __cdecl GetASPI32SupportInfo(void) { return 0x0101; }      /* ready, one adapter */
static int run(int tgt, const u8 *cdb, int cl, int dir, u8 *buf, DWORD n, u8 *sense, int room) {
    u8 h[8] = {'S', tgt, cl, dir}, r[6], x[256]; DWORD got; int st = 0xFF;
    memcpy(h + 4, &n, 4); EnterCriticalSection(&cs);
    if (link_up()) {
        if (tx(h, 8) && tx(cdb, cl) && (dir != 2 || tx(buf, n)) && rx(r, 6)) {
            st = r[0]; memcpy(&got, r + 2, 4);
            if (r[1] && rx(x, r[1])) for (int i = 0; i < r[1] && i < room; i++) sense[i] = x[i];
            while (got) { DWORD k = got > 256 ? 256 : got; if (!rx(x, k)) break; for (DWORD i = 0; i < k; i++) if (n) { *buf++ = x[i]; n--; } got -= k; }
        } else { closesocket(s); s = INVALID_SOCKET; }
    }
    LeaveCriticalSection(&cs); return st;
}
__declspec(dllexport) DWORD __cdecl SendASPI32Command(u8 *b) {
    int st = 4; u8 no[1];
    if (b[0] == 0) { memset(b + 8, 0, 50); b[8] = 1; b[9] = 7; memcpy(b + 10, "ASPI for WIN32  ", 16); memcpy(b + 26, "VIRTUAL SEM     ", 16); b[0x2A + 3] = 8; return b[1] = 1; }
    if (b[0] == 1) { u8 q[36] = {0}, c[6] = {0x12, 0, 0, 0, 36, 0}; st = run(b[8], c, 6, 1, q, 36, no, 0); b[10] = q[0]; return b[1] = st == 0xFF ? 0x82 : 1; }
    if (b[0] != 2) return b[1] = 1;
    st = run(b[8], b + 0x30, b[21], b[3] & 8 ? 1 : b[3] & 16 ? 2 : 0, *(u8 **)(b + 16), *(DWORD *)(b + 12), b + 0x40, b[20]);
    b[22] = st == 0xFF ? 0x11 : 0; b[23] = st == 0xFF ? 0 : st; b[1] = st ? 4 : 1;
    if ((b[3] & 0x40) && *(HANDLE *)(b + 0x18)) SetEvent(*(HANDLE *)(b + 0x18));
    else if (b[3] & 1) (*(void(__cdecl **)(void *))(b + 0x18))(b);
    return b[1];
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD why, void *x) { if (why == DLL_PROCESS_ATTACH) InitializeCriticalSection(&cs); return TRUE; }
