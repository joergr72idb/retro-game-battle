/* Retro Game Battle - Atari XL/XE client: screen, keyboard and joystick (see platform.h) */
#include <conio.h>
#include <atari.h>
#include <string.h>
#include "fujinet-network.h"
#include "rgb_platform.h"

static unsigned char was_fire;

unsigned char plat_init(void)
{
    OS.soundr = 0;                      /* quiet SIO: the client polls the FujiNet all the time */
    return network_init() == FN_ERR_OK;
}

void plat_clear(void)
{
    clrscr();
}

/* cc65's conio does not scroll: past row 23 it goes back to row 0 (libsrc/atari/cputc.s, newline),
   so a full end screen overwrote the title (the same as on the Apple II, 2026-12-22). The text
   screen is 40 x 24 bytes from SAVMSC; conio keeps the character under its cursor in OLDCHR at
   OLDADR (Das ATARI Profibuch p.24-25): put it back before moving the lines, read it again after. */
#define SAVMSC  (*(unsigned char **)0x58)
#define OLDCHR  (*(unsigned char *)0x5D)
#define OLDADR  (*(unsigned char **)0x5E)

static void scroll_up(void)
{
    unsigned char *s = SAVMSC;

    *OLDADR = OLDCHR;
    memmove(s, s + 40, 23 * 40);
    memset(s + 23 * 40, 0, 40);         /* screen code 0 = space */
    OLDCHR = *OLDADR;
}
static void next_line(void)
{
    if (wherey() >= 23) {
        scroll_up();
        gotoxy(0, 23);
    } else
        gotoxy(0, wherey() + 1);
}

void plat_putc(char c)
{
    if (c == '\n') {
        next_line();
        return;
    }
    if (wherex() == 39 && wherey() >= 23) {     /* the last cell: print it, then scroll instead of wrapping */
        cputc(c);
        scroll_up();
        gotoxy(0, 23);
        return;
    }
    cputc(c);
}

void plat_print(const char *s)
{
    while (*s)
        plat_putc(*s++);
}

void plat_cursor(unsigned char on)
{
    cursor(on);
}

unsigned char plat_getkey(void)
{
    char k = cgetc();

    if (k == CH_ENTER)
        return RGB_KEY_ENTER;
    if (k == CH_DEL || k == CH_CURS_LEFT)
        return RGB_KEY_DEL;
    return k;
}

unsigned char plat_input(unsigned char *fire)
{
    unsigned char now = 0, j, trig;
    char k;

    *fire = 0;
    while (kbhit()) {
        k = cgetc();
        if (k == ' ') *fire = 1;
        else if (k == CH_CURS_UP) now = 1;
        else if (k == CH_CURS_DOWN) now = 2;
        else if (k == CH_CURS_LEFT) now = 3;
        else if (k == CH_CURS_RIGHT) now = 4;
    }
    /* the hardware, not the OS copies STICK0/STRIG0: the OS skips updating them while SIO
       runs (CRITIC), and this client talks to the FujiNet nearly all the time */
    j = ~PIA.porta & 0x0F;              /* joystick 1: bits 0-3 up/down/left/right, active low */
    if (j & 1) now = 1;
    else if (j & 2) now = 2;
    else if (j & 4) now = 3;
    else if (j & 8) now = 4;
    trig = GTIA_READ.trig0 == 0;        /* 0 = pressed */
    if (trig && !was_fire)              /* once per press */
        *fire = 1;
    was_fire = trig;
    return now;
}
