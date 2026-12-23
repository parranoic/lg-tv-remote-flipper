#include <furi.h>
#include <gui/gui.h>
#include "ui.h"
#include "tx.h"

typedef struct {
    RemoteState state;
    FuriMutex* lock;
    FuriMessageQueue* input;
} App;

static void draw(Canvas* canvas, void* context) {
    App* app = context;
    furi_mutex_acquire(app->lock, FuriWaitForever);
    RemoteState snapshot = app->state;
    furi_mutex_release(app->lock);
    remote_draw(canvas, &snapshot);
}

static void enqueue(InputEvent* e, void* context) {
    App* app = context;
    if(furi_message_queue_put(app->input, e, 0) != FuriStatusOk) {
        // Discard an incomplete gesture stream and release any IR hold.
        furi_message_queue_reset(app->input);
        InputEvent reset = {.type = InputTypeMAX};
        furi_message_queue_put(app->input, &reset, 0);
    }
}

int32_t lg_tv_remote_app(void* arg) {
    UNUSED(arg);
    App app = {.state = {.active = -1, .held_key = -1}};
    app.input = furi_message_queue_alloc(64, sizeof(InputEvent));
    app.lock = furi_mutex_alloc(FuriMutexTypeNormal);
    RemoteTx* tx = remote_tx_alloc();
    ViewPort* port = view_port_alloc();
    view_port_set_orientation(port, ViewPortOrientationVertical);
    view_port_draw_callback_set(port, draw, &app);
    view_port_input_callback_set(port, enqueue, &app);
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, port, GuiLayerFullscreen);
    uint32_t pulse_end = 0;
    uint32_t wait = FuriWaitForever;
    for(;;) {
        InputEvent e;
        bool got = furi_message_queue_get(app.input, &e, wait) == FuriStatusOk;
        furi_mutex_acquire(app.lock, FuriWaitForever);
        Action a = {0};
        if(got) a = remote_input(&app.state, e.key, e.type);
        uint32_t now = furi_get_tick();
        if(a.send || a.stop) pulse_end = now + furi_ms_to_ticks(100);
        wait = FuriWaitForever;
        if(app.state.active >= 0 && app.state.held_key < 0) {
            int32_t left = (int32_t)(pulse_end - now);
            if(left > 0) wait = (uint32_t)left;
            else app.state.active = -1;
        }
        furi_mutex_release(app.lock);
        if(a.exit) break;
        remote_tx_apply(tx, a);
        view_port_update(port);
    }
    view_port_enabled_set(port, false);
    gui_remove_view_port(gui, port);
    remote_tx_free(tx);
    view_port_free(port);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(app.input);
    furi_mutex_free(app.lock);
    return 0;
}
