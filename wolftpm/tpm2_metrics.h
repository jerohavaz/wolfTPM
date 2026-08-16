#ifndef WOLFTPM_TPM2_METRICS_H
#define WOLFTPM_TPM2_METRICS_H

#include <wolftpm/tpm2_types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct WOLFTPM2_TRANSPORT_METRIC {
    UINT64 sequence;
    TPM_CC commandCode;
    TPM_RC responseCode;
    UINT32 requestBytes;
    UINT32 responseBytes;
    UINT64 roundTripNs;
} WOLFTPM2_TRANSPORT_METRIC;

typedef void (*TPM2TransportMetricCallback)(
    const WOLFTPM2_TRANSPORT_METRIC *metric,
    void *userCtx);

/* Process-global hook intended for single-process benchmarking. Passing NULL
 * disables collection. The callback runs after the transport transaction has
 * completed, so callback work is outside roundTripNs. */
void TPM2_SetTransportMetricCallback(
    TPM2TransportMetricCallback callback,
    void *userCtx);

#ifdef __cplusplus
}
#endif

#endif
