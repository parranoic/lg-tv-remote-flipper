#include "ui.h"
#include "generated/art.h"

void remote_draw(Canvas* c, const RemoteState* s) {
    canvas_clear(c);
    canvas_set_color(c, ColorBlack);
    canvas_set_bitmap_mode(c, false);
    canvas_draw_xbm(c, 0, 0, 64, 128, faces[s->page]);
    if(s->page == 3)
        canvas_draw_xbm(c, 2, 106, 60, 9, captions[s->selected[3]]);
    int focus = s->page >= 2 ? s->selected[s->page] : s->active;
    if(s->page < 2 && s->ok_down && s->ok_armed) focus = 4;
    if(focus >= 0) {
        FaceRect r = keys[s->page][focus];
        canvas_set_color(c, ColorXOR);
        canvas_draw_box(c, r.x+2, r.y+2, r.w-4, r.h-4);
        if(s->active >= 0 && s->page >= 2)
            canvas_draw_frame(c, r.x+3, r.y+3, r.w-6, r.h-6);
    }
    if(s->active >= 0) {
        canvas_set_color(c, ColorWhite);
        canvas_draw_dot(c, 53, 10);
        canvas_draw_line(c, 55, 7, 55, 10);
        canvas_draw_line(c, 57, 5, 57, 10);
    }
    canvas_set_color(c, ColorBlack);
}
