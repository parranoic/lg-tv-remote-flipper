#include "tx.h"
#include <infrared_worker.h>
#include <infrared_transmit.h>
#include <furi.h>

struct RemoteTx {
    FuriMessageQueue* queue;
    FuriThread* thread;
};

static int32_t transmit(void* context) {
    RemoteTx* tx = context;
    InfraredWorker* worker = infrared_worker_alloc();
    infrared_worker_tx_set_get_signal_callback(
        worker, infrared_worker_tx_get_signal_steady_callback, NULL);
    furi_hal_infrared_set_tx_output(FuriHalInfraredTxPinInternal);
    bool holding = false;
    for(;;) {
        Action a;
        furi_message_queue_get(tx->queue, &a, FuriWaitForever);
        if(holding) {
            infrared_worker_tx_stop(worker);
            holding = false;
        }
        if(a.exit) break;
        if(!a.send) continue;
        const InfraredMessage* msg = &lg_signals[a.command];
        if(a.hold) {
            infrared_worker_set_decoded_signal(worker, msg);
            infrared_worker_tx_start(worker);
            holding = true;
        } else {
            infrared_send(msg, 1);
        }
    }
    infrared_worker_free(worker);
    return 0;
}

RemoteTx* remote_tx_alloc(void) {
    RemoteTx* tx = malloc(sizeof(RemoteTx));
    tx->queue = furi_message_queue_alloc(32, sizeof(Action));
    tx->thread = furi_thread_alloc_ex("LgIr", 2048, transmit, tx);
    furi_thread_start(tx->thread);
    return tx;
}

void remote_tx_apply(RemoteTx* tx, Action a) {
    if(a.stop || a.send) furi_message_queue_put(tx->queue, &a, FuriWaitForever);
}

void remote_tx_free(RemoteTx* tx) {
    furi_message_queue_reset(tx->queue);
    Action quit = {.exit = true};
    furi_message_queue_put(tx->queue, &quit, FuriWaitForever);
    furi_thread_join(tx->thread);
    furi_thread_free(tx->thread);
    furi_message_queue_free(tx->queue);
    free(tx);
}
