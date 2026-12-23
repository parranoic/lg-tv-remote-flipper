#pragma once
#include "remote.h"
typedef struct RemoteTx RemoteTx;
RemoteTx* remote_tx_alloc(void);
void remote_tx_apply(RemoteTx* tx, Action action);
void remote_tx_free(RemoteTx* tx);
