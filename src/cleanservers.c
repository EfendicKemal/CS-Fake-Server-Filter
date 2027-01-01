/* CleanServers: removes fake servers from the CS 1.6 in-game server browser.
 * The game's sound library (Mss32.dll) loads every *.asi file in the game folder, which is how this gets in.
 * It hooks Steam's server list interface and drops fakes before the browser sees them.
 * Without -insecure it unloads at once, so it never runs in a VAC-protected session. */
#define WIN32_LEAN_AND_MEAN
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define FLOOD_LIMIT 40   /* servers on one IP; real hosts rarely go past this */
#define MAX_SLOTS 33     /* the engine allows 32, a few real servers report 33 */
#define EXCLUDE_MAX 16   /* IPs Steam reliably accepts in one exclusion filter */
#define TABLE 8192       /* hash slots, power of two */
#define DIR "cstrike\\addons\\cleanservers\\"

typedef struct { uint16_t port, query; uint32_t ip; int ping; uint8_t ok, norefresh; char gamedir[32], map[32], desc[64];
    uint32_t app; int players, maxplayers, bots; } Item;             /* start of gameserveritem_t */
typedef struct { char key[256], value[256]; } Filter;                 /* MatchMakingKeyValuePair_t */
typedef struct { uint32_t ip; int n; } Slot;

/* thiscall is written as fastcall with an unused edx */
typedef void *(__fastcall *RequestFn)(void *, void *, uint32_t, Filter **, uint32_t, void *);
typedef void (__fastcall *ServerFn)(void *, void *, void *, int);
typedef Item *(__fastcall *DetailsFn)(void *, void *, void *, int);
typedef int (__fastcall *CountFn)(void *, void *, void *);

typedef struct Wrap { void **vtbl; void *target; int internet, counted, shown, hidden; Slot ips[TABLE]; } Wrap;

static RequestFn realInternet, realSpectate;
static void *steamServers;
static uint32_t block[TABLE], allow[TABLE], worst[EXCLUDE_MAX];
static int nBlock, nAllow, nWorst;
static char base[MAX_PATH];

static void Log(const char *fmt, ...)
{
    char p[MAX_PATH + 64]; FILE *f; va_list a;
    _snprintf(p, sizeof p, "%s" DIR "log.txt", base); p[sizeof p - 1] = 0;
    if (!(f = fopen(p, "a"))) return;
    va_start(a, fmt); vfprintf(f, fmt, a); va_end(a); fputc('\n', f); fclose(f);
}

static int ParseIp(const char *s, uint32_t *ip)
{
    unsigned a, b, c, d; if (sscanf(s, "%u.%u.%u.%u", &a, &b, &c, &d) != 4 || a > 255 || b > 255 || c > 255 || d > 255) return 0;
    *ip = a << 24 | b << 16 | c << 8 | d; return 1;
}
static int LoadIps(const char *name, uint32_t *out, int max)
{
    char p[MAX_PATH + 64], line[256]; int n = 0; FILE *f;
    _snprintf(p, sizeof p, "%s" DIR "%s", base, name); p[sizeof p - 1] = 0;
    if (!(f = fopen(p, "r"))) return 0;
    while (n < max && fgets(line, sizeof line, f)) if (ParseIp(line, &out[n])) n++;
    fclose(f); return n;
}
static int Has(const uint32_t *l, int n, uint32_t ip) { while (n--) if (l[n] == ip) return 1; return 0; }

static Slot *Find(Wrap *w, uint32_t ip)
{
    uint32_t h = (ip * 2654435761u) & (TABLE - 1); int k;
    for (k = 0; k < TABLE; k++, h = (h + 1) & (TABLE - 1)) if (!w->ips[h].n || w->ips[h].ip == ip) return &w->ips[h];
    return NULL;
}
static Item *Details(void *req, int i) { void **v = *(void ***)steamServers; return ((DetailsFn)v[7])(steamServers, 0, req, i); }

/* Steam delivers every address before the first answer, so the servers per IP can be counted up front. */
static void CountIps(Wrap *w, void *req)
{
    void **v = *(void ***)steamServers; int i, k, n = ((CountFn)v[11])(steamServers, 0, req);
    if (n == w->counted) return;
    memset(w->ips, 0, sizeof w->ips);
    for (i = 0; i < n; i++) { Item *s = Details(req, i); Slot *t = s ? Find(w, s->ip) : NULL; if (t) { t->ip = s->ip; t->n++; } }
    w->counted = n;
    for (i = 0; i < TABLE; i++) /* remember the biggest flooders for the next refresh */
        if (w->ips[i].n > FLOOD_LIMIT && !Has(allow, nAllow, w->ips[i].ip) && !Has(worst, nWorst, w->ips[i].ip))
        {
            if (nWorst < EXCLUDE_MAX) { worst[nWorst++] = w->ips[i].ip; continue; }
            for (k = 0; k < nWorst; k++) { Slot *o = Find(w, worst[k]); if (o && o->n && o->n < w->ips[i].n) { worst[k] = w->ips[i].ip; break; } }
        }
}
static int Fake(Wrap *w, void *req, int i)
{
    Item *s = Details(req, i); Slot *t; if (!s) return 0;
    if (Has(allow, nAllow, s->ip)) return 0;
    if (Has(block, nBlock, s->ip)) return 1;
    CountIps(w, req);
    t = Find(w, s->ip); if (t && t->n > FLOOD_LIMIT) return 1;
    return w->internet && s->ok && s->maxplayers > MAX_SLOTS; /* HLTV may have more, so not on the Spectate tab */
}
static void __fastcall Responded(Wrap *w, void *edx, void *req, int i)
{
    if (Fake(w, req, i)) { w->hidden++; return; }
    w->shown++; ((ServerFn)(*(void ***)w->target)[0])(w->target, 0, req, i);
}
static void __fastcall Failed(Wrap *w, void *edx, void *req, int i)
{
    if (Fake(w, req, i)) { w->hidden++; return; }
    ((ServerFn)(*(void ***)w->target)[1])(w->target, 0, req, i);
}
static void __fastcall Complete(Wrap *w, void *edx, void *req, int r)
{
    Log("refresh done: %d listed, %d shown, %d hidden", w->counted, w->shown, w->hidden);
    ((ServerFn)(*(void ***)w->target)[2])(w->target, 0, req, r);
}
static void *wrapVtbl[3] = { (void *)Responded, (void *)Failed, (void *)Complete };

static void *Request(RequestFn real, int internet, void *self, uint32_t app, Filter **f, uint32_t n, void *resp)
{
    static Wrap *pool[8]; static int next; /* Steam may call back late, so a wrapper lives for 8 more refreshes */
    Wrap *w; Filter *all, *p; uint32_t k, x = nWorst; void *r;
    if (!resp || !(w = calloc(1, sizeof *w))) return real(self, 0, app, f, n, resp);
    free(pool[next]); pool[next] = w; next = (next + 1) & 7;
    w->vtbl = wrapVtbl; w->target = resp; w->internet = internet; w->counted = -1;
    if (!x || !(all = calloc(n + x + 1, sizeof *all))) return real(self, 0, app, f, n, w);
    /* Steam sends at most 10,000 servers. Leaving out the worst IPs makes room for real ones. */
    if (n && f) memcpy(all, *f, n * sizeof *all);
    strcpy(all[n].key, "nor"); sprintf(all[n].value, "%u", x);
    for (k = 0; k < x; k++) { uint32_t ip = worst[k]; strcpy(all[n + 1 + k].key, "gameaddr"); sprintf(all[n + 1 + k].value, "%u.%u.%u.%u", ip >> 24, ip >> 16 & 255, ip >> 8 & 255, ip & 255); }
    p = all; r = real(self, 0, app, &p, n + x + 1, w);
    free(all); return r;
}
static void *__fastcall Internet(void *s, void *edx, uint32_t a, Filter **f, uint32_t n, void *r) { return Request(realInternet, 1, s, a, f, n, r); }
static void *__fastcall Spectate(void *s, void *edx, uint32_t a, Filter **f, uint32_t n, void *r) { return Request(realSpectate, 0, s, a, f, n, r); }

static void Patch(void **slot, void *fn, void **old)
{
    DWORD prot; if (!VirtualProtect(slot, sizeof *slot, PAGE_EXECUTE_READWRITE, &prot)) return;
    *old = *slot; InterlockedExchangePointer(slot, fn); VirtualProtect(slot, sizeof *slot, prot, &prot);
}

static DWORD WINAPI Start(LPVOID arg)
{
    int i;
    nBlock = LoadIps("blocklist.txt", block, TABLE); nAllow = LoadIps("allow.txt", allow, TABLE);
    nWorst = LoadIps("exclude.txt", worst, EXCLUDE_MAX);
    for (i = 0; i < 1200; i++, Sleep(100)) /* wait for the game to connect to Steam */
    {
        HMODULE m = GetModuleHandleA("steam_api.dll"); void **v;
        int (__cdecl *user)(void) = m ? (void *)GetProcAddress(m, "SteamAPI_GetHSteamUser") : NULL;
        void *(__cdecl *get)(int, const char *) = m ? (void *)GetProcAddress(m, "SteamInternal_FindOrCreateUserInterface") : NULL;
        if (!user || !get || !user() || !(steamServers = get(user(), "SteamMatchMakingServers002"))) continue;
        v = *(void ***)steamServers;
        Patch(&v[5], (void *)Spectate, (void **)&realSpectate); Patch(&v[0], (void *)Internet, (void **)&realInternet);
        Log("active: %d blocked IPs, %d allowed, %d left out of requests", nBlock, nAllow, nWorst);
        return 0;
    }
    Log("gave up: the game never connected to Steam"); return 0;
}

static int Insecure(void)
{
    const char *c = GetCommandLineA(), *p = c;
    while ((p = strstr(p, "-insecure"))) { char e = p[9]; if (p > c && (p[-1] == ' ' || p[-1] == '"' || p[-1] == '\t') && (!e || e == ' ' || e == '"' || e == '\t')) return 1; p += 9; }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD why, LPVOID r)
{
    HMODULE pin; HANDLE t; char *s;
    if (why != DLL_PROCESS_ATTACH) return TRUE;
    if (!Insecure()) return FALSE; /* Windows unloads us right away */
    GetModuleFileNameA(h, base, MAX_PATH); if ((s = strrchr(base, '\\'))) s[1] = 0;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCSTR)DllMain, &pin); /* Mss32 drops files that are not codecs */
    DisableThreadLibraryCalls(h);
    if ((t = CreateThread(NULL, 0, Start, NULL, 0, NULL))) CloseHandle(t);
    return TRUE;
}
