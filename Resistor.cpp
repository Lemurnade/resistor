#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 600
#define TB_IMPL
#define TB_OPT_ATTR_W 32
#include "termbox2.h"
#include <vector>
#include <string>
#include <cstdlib>
#include <chrono>
#include <iostream>

std::vector<int> history= {};
double pow(double base, double exp) {
    double res = 1.0;
    long long n = exp;
    if (n<0) {
        base = 1.0 / base;
        n=-n;
    }
    while (n>0) {
        if (n&1) res*=base;
        base *= base;
        n>>=1;
    }
    return res;
}
std::string trimZeros(std::string str) {
    if (str.find('.') != std::string::npos) {
        str.erase(str.find_last_not_of('0') + 1, std::string::npos);
        if (str.back() == '.') {
            str.pop_back();
        }
    }
    return str;
}
int bands[5];
int bandvals[5];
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

const std::vector<std::vector<std::string>> BAND_DISPLAY_VALS = {
    {
        "This should never happen","1","2","3","4","5","6","7","8","9"
    },
    {
        "0","1","2","3","4","5","6","7","8","9"
    },
    {
        "0","1","2","3","4","5","6","7","8","9"
    },
    {
        "0.01","0.1","1","10","100","1,000","10,000","100,000","1,000,000","10,000,000","100,000,000","1,000,000,000"
    },
    {
        "1%","2%","5%","10%"
    }
};
std::string parser() {
    if (bandvals[1]==0 && bandvals[2]<=0) {
        return "┃ " + trimZeros(std::to_string(bandvals[0] * pow(10.0,(bandvals[3]-2.0)))) + " ± " + BAND_DISPLAY_VALS[4][bandvals[4]];
    } else if (bandvals[2]<=0) {
        return "┃ " + trimZeros(std::to_string((bandvals[0]*10+bandvals[1]) * pow(10.0,(bandvals[3]-2.0)))) + " ± " + BAND_DISPLAY_VALS[4][bandvals[4]];
    } else {
        return "┃ " + trimZeros(std::to_string((bandvals[0]*100+bandvals[1]*10+bandvals[2]) * pow(10.0,(bandvals[3]-2.0)))) + " ± " + BAND_DISPLAY_VALS[4][bandvals[4]];
    }
}
void submit(int& intermission, int& pass, int& fail) {
    if (bandvals[0]==bands[0] && bandvals[1]==bands[1] && (bandvals[2]==bands[2] || (bandvals[2]==-1 && bands[2]>9)) && bandvals[3]-2==bands[3] && bandvals[4]+1==bands[4]) {
        history.push_back(1);
        pass+=1;
    }
    else {
        history.push_back(0);
        fail+=1;
    }
    intermission=1;
}
void value_up(int select) {
    if (select==0) {
        if (bandvals[0]==9) {
            bandvals[0]=1;
        } else {
            bandvals[0]++;
        }
    } else if (select==1) {
        if (bandvals[1]==9) {
            bandvals[1]=0;
        } else {
            bandvals[1]++;
        }
    } else if (select==2) {
        if (bandvals[2]==9) {
            bandvals[2]=0;
        } else {
            bandvals[2]++;
        }
    } else if (select==3) {
        if (bandvals[3]==11) {
            bandvals[3]=0;
        } else {
            bandvals[3]++;
        }
    } else if (select==4) {
        if (bandvals[4]==3) {
            bandvals[4]=0;
        } else {
            bandvals[4]++;
        }
    }
}
void value_down(int select) {
    if (select==0) {
        if (bandvals[0]==1) {
            bandvals[0]=9;
        } else {
            bandvals[0]--;
        }
    } else if (select==1) {
        if (bandvals[1]==0) {
            bandvals[1]=9;
        } else {
            bandvals[1]--;
        }
    } else if (select==2) {
        if (bandvals[2]==0) {
            bandvals[2]=9;
        } else {
            bandvals[2]--;
        }
    } else if (select==3) {
        if (bandvals[3]==0) {
            bandvals[3]=11;
        } else {
            bandvals[3]--;
        }
    } else if (select==4) {
        if (bandvals[4]==0) {
            bandvals[4]=3;
        } else {
            bandvals[4]--;
        }
    }
}

void draw(int selected) {
    tb_clear();
    int w = tb_width();
    int h = tb_height();
    int center_h=(h-1)/2;
    int quartile_1=(center_h-1)/2;
    int quartile_3=3*(h-1)/4;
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
        int hist_idx = static_cast<int>(history.size()) -1;
        for (int i= w-3; i>=2;--i) {
            if (i>=(w-2)-history.size()) {
                int color = (history[hist_idx]==1) ? 7 : 4;
                tb_set_cell(i,1,L'▀', palette[color],BG_COLOR);
                --hist_idx;
            } else {
                tb_set_cell(i,1,L' ', BG_COLOR,BG_COLOR);
            }
        }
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
                tb_printf(4, quartile_1+b-2, TB_DEFAULT,BG_COLOR, "Band %d: ", b+1);
            }
        } else {
            for (int b=0;b<5;b++) {
                tb_printf(4, quartile_1+b-2, TB_DEFAULT,BG_COLOR, "Band %d:", b+1);
            }
            }
        //band0
        tb_print(12,quartile_1-2,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[0][bandvals[0]].c_str());
        tb_print(12,quartile_1-1,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[1][bandvals[1]].c_str());
        if (bands[2]<=9) {
            tb_print(12,quartile_1,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[2][bandvals[2]].c_str());
            tb_print(12,quartile_1+1,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[3][bandvals[3]].c_str());
            tb_print(12,quartile_1+2,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[4][bandvals[4]].c_str());
        }
        else {
            tb_print(12,quartile_1,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[3][bandvals[3]].c_str());
            tb_print(12,quartile_1+1,TB_DEFAULT,BG_COLOR, BAND_DISPLAY_VALS[4][bandvals[4]].c_str());
        }
        if (bands[2]>9 && selected>=3) {
            tb_print(2, quartile_1+selected-3, TB_DEFAULT,BG_COLOR,"▶");
        } else {
            tb_print(2, quartile_1+selected-2, TB_DEFAULT,BG_COLOR,"▶");
        }

        tb_print(4, quartile_3-3,TB_DEFAULT,BG_COLOR,"So your answer is:");
        tb_print(4, quartile_3-1,TB_DEFAULT,BG_COLOR, "┏━━━━━━━━━━━━━━━━━━━━━━┓");
        tb_set_cell(27,quartile_3,L'┃',TB_DEFAULT,BG_COLOR);
        tb_print(4, quartile_3,TB_DEFAULT,BG_COLOR, parser().c_str());
        tb_print(4, quartile_3+1,TB_DEFAULT,BG_COLOR, "┗━━━━━━━━━━━━━━━━━━━━━━┛");

        tb_print(2,h-2,TB_DEFAULT, 0x1a1a1a,"(q): Quit | (⏎): Submit | (↑↓): Change value | (Scroll/←→): Change parameter");
    } else {
        tb_print(0, 0, TB_DEFAULT,BG_COLOR,"Terminal too small!");
    }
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
    int pass=0;
    int fail=0;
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
            bandvals[0]=1;
            bandvals[1]=0;
            if (bands[2]>9) {
                bandvals[2]=-1;
            }
            else {
                bandvals[2]=0;
            }
            bandvals[3]=2;
            bandvals[4]=0;
            intermission=0;
        }

        draw(selected);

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
            else if (ev.key== TB_KEY_ARROW_UP) {
                if (selected==0) {
                    selected=4;
                } else if (selected==3 && bands[2]>9) {
                    selected=1;
                } else {
                    selected--;
                }
            }
            else if (ev.key==TB_KEY_ARROW_DOWN) {
                if (selected==4) {
                    selected=0;
                } else if (selected==1 && bands[2]>9) {
                    selected=3;
                } else {
                    selected++;
                }
            }
            else if (ev.key==TB_KEY_ARROW_LEFT) {
                value_down(selected);
            }
            else if (ev.key==TB_KEY_ARROW_RIGHT) {
                value_up(selected);
            }
            else if (ev.key==TB_KEY_ENTER) {
                submit(intermission, pass, fail);
            }
        }
        else if (ev.type==TB_EVENT_MOUSE) {
                if (ev.key == TB_KEY_MOUSE_WHEEL_UP) {
                    value_up(selected);
                } else if (ev.key == TB_KEY_MOUSE_WHEEL_DOWN) {
                    value_down(selected);
                }
            }
        }

    tb_shutdown();
    std::cout << "You ended this session with " << pass << " correct and " << fail << " incorrect.\n";
    return 0;
}
