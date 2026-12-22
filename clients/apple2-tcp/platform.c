/* Retro Game Battle - Apple II client: screen, keyboard and joystick (see platform.h) */
#include <conio.h>
#include <joystick.h>
#include <string.h>
#include "fujinet-network.h"
#include "rgb_platform.h"

static unsigned char have_joystick, was_fire;

unsigned char plat_init(void)
{
    if (network_init() != FN_ERR_OK)
        return 0;
    have_joystick = joy_install(a2e_stdjoy_joy) == JOY_ERR_OK;
    return 1;
}

void plat_clear(void)
{
    clrscr();
}

/* cc65's conio does not scroll: past the last line it goes back to the top line (libsrc/apple2/
   cputc.s, newline), so a full end screen overwrote the title (hands-free test, 2026-12-22). The
   lines are moved here by hand. Text page 1 is not linear: row y starts at $400 + (y & 7) * $80 +
   (y / 8) * $28 (Apple IIe Technical Reference Manual p.66); a space in normal text is $A0.
   The monitor ROM's SCROLL ($FC70, p.396) was tried first and did nothing in the kit's emulator. */
static unsigned char *text_line(unsigned char y)
{
    return (unsigned char *)(0x400 + (y & 7) * 0x80 + (y >> 3) * 0x28);
}

static void scroll_up(void)
{
    unsigned char y;

    for (y = 0; y < 23; ++y)
        memcpy(text_line(y), text_line(y + 1), 40);
    memset(text_line(23), 0xA0, 40);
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
    unsigned char now = 0, j;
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
    j = have_joystick ? joy_read(JOY_1) : 0;
    if (JOY_UP(j)) now = 1;
    else if (JOY_DOWN(j)) now = 2;
    else if (JOY_LEFT(j)) now = 3;
    else if (JOY_RIGHT(j)) now = 4;
    if (JOY_BTN_1(j) && !was_fire)      /* once per press */
        *fire = 1;
    was_fire = JOY_BTN_1(j);
    return now;
}
