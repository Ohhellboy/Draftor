#pragma once
// TEST_ONLY. Written and read only by the synchronous client worker.
// No observations from the notify path. Missing status is never success.
struct DraftorHidIo {
    static constexpr int unknown = -32768;
    int submit = unknown, complete = unknown, local = unknown, bytes = -1;
    void sent(int rc) { submit=rc; complete=local=unknown; bytes=-1; }
    int status() const {
        if (local != unknown) return local;
        if (submit != 0) return submit;
        return complete;
    }
};
