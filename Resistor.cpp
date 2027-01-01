#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 600
#define TB_IMPL
#define TB_OPT_ATTR_W 32
#include "termbox2.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <chrono>

int bands[5];
uintattr_t bandcolors[5];
const uintattr_t BG_COLOR = 0x1A1A1A;
const uintattr_t palette[] = {
    0xbababa, //-2: silver
    0xeddd66, //-1: gold
    0x1d2021, // 0: black
    0xa65e2e, // 1: brown
    0xcc241d, // 2: red
    0xd65d0e, // 3: orange
    0xd79921, // 4: yellow
    0x98971a, // 5: green
    0x458588, // 6: blue
    0xb16286, // 7: purple
    0x4d4d4d, // 8: gray
    0xffffeb,  // 9: white
};
const uintattr_t palette_mult[] = {
    0x000000, // placeholder
    0xa65e2e, // 1: brown
    0xcc241d, // 2: red
    0xeddd66, // 3: gold
    0xbababa, //  4: silver
};



void draw() {
    tb_clear();
    int w = tb_width();
    int h = tb_height();
    int center_h=(h-1)/2;
    int quartile_1=(center_h-1)/2;
    int quartile_3=((h-1)/2)+center_h;
    for (int i=0;i<=w;i++) {
        for (int j=0;j<=h;j++) {
            tb_set_cell(i,j,L' ',TB_DEFAULT, BG_COLOR);
        }
    }
    if (w>=80 && h>=24) {
        for (int i=1; i<w-1; i++) {
            tb_set_cell(i,0,9552,TB_DEFAULT,BG_COLOR);
            tb_set_cell(i,h-1,9552,TB_DEFAULT,BG_COLOR);
        }
        for (int i=1; i<h-1;i++) {
            tb_set_cell(0,i,L'║',TB_DEFAULT,BG_COLOR);
            tb_set_cell(w-1,i,L'║',TB_DEFAULT,BG_COLOR);
        }
        tb_set_cell(0, 0,L'╔',TB_DEFAULT,BG_COLOR);
        tb_set_cell(w-1, 0,L'╗',TB_DEFAULT,BG_COLOR);
        tb_set_cell(0, h-1,L'╚',TB_DEFAULT,BG_COLOR);
        tb_set_cell(w-1,h-1,L'╝',TB_DEFAULT,BG_COLOR);
        tb_printf(1,center_h-2,TB_DEFAULT,BG_COLOR,"     ▟██▙                    ▟██▙");
        tb_printf(1,center_h-1,TB_DEFAULT,BG_COLOR,"     ████████████████████████████");
        tb_printf(0,center_h,TB_DEFAULT,BG_COLOR,"╠═════████████████████████████████");
        for (int i=34; i<w-1;i++) {
            tb_set_cell(i,center_h,L'═',TB_DEFAULT,BG_COLOR);
        }
        tb_set_cell(w-1,center_h,L'╣',TB_DEFAULT,BG_COLOR);
        tb_printf(1,center_h+1,TB_DEFAULT,BG_COLOR,"     ████████████████████████████");
        tb_printf(1,center_h+2,TB_DEFAULT,BG_COLOR,"     ▜██▛                    ▜██▛");
        //BAND 1
        for (int i=0;i<5; i++) {
            tb_printf(7,center_h-2+i,bandcolors[0],BG_COLOR,"██");
        }
        //BAND 2,3,4
        for (int i=0;i<3; i++) {
            tb_printf(13,center_h-1+i,bandcolors[1],BG_COLOR,"██");
        }
        for (int i=0;i<3; i++) {
            tb_printf(19,center_h-1+i,bandcolors[2],BG_COLOR,"██");
        }
        if (bandcolors[2]==TB_DEFAULT) {
            for (int i=0;i<3; i++) {
                tb_printf(19,center_h-1+i,bandcolors[3],BG_COLOR,"██");
            }
        } else {
            for (int i=0;i<3; i++) {
                tb_printf(25,center_h-1+i,bandcolors[3],BG_COLOR,"██");
            }
        }
        //BAND 5
        for (int i=0;i<5; i++) {
            tb_printf(31,center_h-2+i,bandcolors[4],BG_COLOR,"██");
        }
        if (bands[2]>9) {
            for (int b=0;b<4;b++) {
                tb_printf(3, quartile_1+b-2, TB_DEFAULT,BG_COLOR, "Band %d", b+1);
            }
        } else {
            for (int b=0;b<5;b++) {
                tb_printf(3, quartile_1+b-2, TB_DEFAULT,BG_COLOR, "Band %d", b+1);
            }
        }
    } else {
        tb_print(0, 0, TB_DEFAULT,BG_COLOR,"Terminal too small!");
    }
    tb_print(2,h-2,TB_DEFAULT, 0x1a1a1a,"(q): Quit | (⏎): Submit | (←→): Change value | (Scroll, j/k): Change parameter");
    tb_hide_cursor();
    tb_present();
}

int main(void) {
    int rc = tb_init();
    if (rc != TB_OK) {
        fprintf(stderr, "tb_init failed: %s\n", tb_strerror(rc));
        return 1;
    }
    tb_set_output_mode(TB_OUTPUT_TRUECOLOR);
    tb_set_input_mode(TB_INPUT_ESC | TB_INPUT_MOUSE);

    int running = 1;
    int intermission = 1;
    int selected=0;
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    std::srand(static_cast<unsigned int>(seed));
    struct tb_event ev;

    while (running) {
        if (intermission==1) {
            bands[0]=(rand() % (9 - 1 + 1)) + 1;
            bands[1]=(rand() % (9 - 0 + 1)) + 0;
            bands[2]=(rand() % (19 - 0 + 1)) + 0;
            bands[3]=(rand() % (9 - (-2) + 1)) + (-2);
            bands[4]=(rand() % (4 - 1 + 1)) + 1;

            for (int band = 0; band <= 4; band++) {
                if (band == 2 && bands[2] >= 10) {
                    bandcolors[band] = TB_DEFAULT;
                } else if (band == 4) {
                    bandcolors[band] = palette_mult[bands[4]];
                } else {
                    bandcolors[band] = palette[bands[band] + 2];
                }
            }
            intermission=0;
        }

        draw();

        rc = tb_poll_event(&ev);
        if (rc != TB_OK) {
            if (rc == TB_ERR_POLL && tb_last_errno() == EINTR) {
                continue;
            }
            break;
        }

        if (ev.type == TB_EVENT_KEY) {
            if (ev.key == TB_KEY_ESC || ev.key == TB_KEY_CTRL_C || ev.ch == 'q') {
                running = 0;
            }
            /* else if (ev.key == TB_KEY_ARROW_DOWN || ev.ch == 'j') {
                scroll++;
            } else if (ev.key == TB_KEY_ARROW_UP || ev.ch == 'k') {
                if (scroll > 0) scroll--;
            }
        } else if (ev.type == TB_EVENT_MOUSE) {
            if (ev.key == TB_KEY_MOUSE_WHEEL_DOWN) param_up();
            if (ev.key == TB_KEY_MOUSE_WHEEL_UP) param_down();*/
            }
        }

    tb_shutdown();
    return 0;
}
