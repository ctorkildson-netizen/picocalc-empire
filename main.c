#include <string.h>

#include <drivers/audio.h>
#include <drivers/filesystem.h>
#include <drivers/font.h>
#include <drivers/lcd.h>
#include <drivers/southbridge.h>

#include <curses.h>

#include "picocalc_shell.h"
#include "picocalc_clock.h"

extern int empire_main(int argc, char *argv[]);
extern void save_game(void);    /* empire/game.c */

static char *empire_argv[] = { "empire" };

/* Leave Empire for the PicoCalc shell (or a plain restart if there's no
   shell on the card). Empire's own quit and end of game come here. */
void emp_exit(int status)
{
    (void)status;
    lcd_enable_cursor(false);
    lcd_clear_screen();
    picocalc_shell_exit();
}

/* Ctrl+Esc, from pdckbd.c: save the game, so nothing is lost, and leave.
   Empire picks it up again from empsave.dat next time. */
void PDC_picocalc_quit(void)
{
    save_game();
    emp_exit(0);
}

int main(void)
{
    // Initialise PicoCalc hardware
    sb_init();
    audio_init();
    lcd_init();
    fs_init();

    // Empire's files (empsave.dat) live in /empire, not the card's top folder
    f_mkdir("/empire");
    f_chdir("/empire");

    picocalc_clock_load();      // the shell's clock and time zone, if set

    lcd_enable_cursor(false);
    lcd_set_font(&font_8x10);
    lcd_clear_screen();

    lcd_set_bold(true);
    lcd_putstr(1, 2, "Empire: Wargame of the Century");
    lcd_set_bold(false);
    lcd_putstr(1, 4, "PicoCalc port -- Chris Torkildson, 2026");

    // Empire never returns from a normal game (empend() calls emp_exit()),
    // but if it somehow does, make sure we still shut down cleanly.
    empire_main(1, empire_argv);
    emp_exit(0);
}
