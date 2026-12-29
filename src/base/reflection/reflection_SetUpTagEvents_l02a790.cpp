// Unit 36 of tools/tu_map.py (the NFP worker): the state handler that waits for the worker's scan.
// On an error it releases the request's tag events and moves the machine to 0x17 (or 2); otherwise it
// builds one pair of events per tag, attaches them through the worker and moves to state 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include <nn/os.h>

#include "../../../src/base/UnkUnit36/UnkUnit36_Nfp.h"
#include "../../../src/base/UnkUnit36/UnkUnit36_ScanRequest.h"
#include "base/reflection/UnkUnit36Result.h"
#include "game/UnkTU36.h"
#include "types.h"

// Room for nine events each.
extern char g_unk_7101d4f8d0[];
extern char g_unk_7101d4fa80[];

void fn_710002cccc(UnkUnit36Static* self, u32* id, UnkUnit36SystemEvent* activate,
                   UnkUnit36SystemEvent* deactivate, UnkUnit36TagWord* word);

static inline void SetState(UnkUnit36Machine& machine, s32 state) {
    machine.state = state;
    machine.field_0x218 = 0;
    machine.field_0x21c = 0;
}

static inline void SetError(UnkUnit36Machine& machine, u32 error) {
    machine.field_0x8 = error;
    SetState(machine, 0x17);
}

// Builds one event per tag in the given storage.
static inline UnkUnit36SystemEvent* BuildEvents(char* storage, u64 count) {
    return new (storage) UnkUnit36SystemEvent[count];
}

static inline UnkUnit36Result LastResult(UnkUnit36Static* worker) {
    return reinterpret_cast<UnkUnit36Result (*)(UnkUnit36Static*)>(fn_710002d320)(worker);
}

void fn_710002a790() {
    UnkUnit36Machine& machine = UnkUnit36GetMachine();
    machine.field_0x218 = 6;
    UnkUnit36ScanRequest& request = reinterpret_cast<UnkUnit36ScanRequest&>(g_unk_7101d4f508);
    if (!nn::os::TryWaitEvent(UnkUnit36RequestEvent(g_unk_7101d4f508))) {
        if (machine.field_0x21c == 2)
            request.field_0x40 = true;
        return;
    }

    UnkUnit36Static* worker = fn_710002cc34();
    u32 result = LastResult(worker).value;
    if (result != 0) {
        const u64 error = result;
        if ((error & 0x3fe1ff) == 0x8073) {
            SetError(machine, 0x8073);
            ReleaseTags(request);
        } else if ((error & 0x3fffff) == 0xa073) {
            SetError(machine, 0xa073);
            ReleaseTags(request);
        } else {
            SetState(machine, 2);
            ReleaseTags(request);
        }
        return;
    }
    s32 next;
    if (request.field_0x40) {
        next = 0x16;
    } else if (request.tags.count >= 1) {
        UnkUnit36SystemEvent* activateEvents = BuildEvents(g_unk_7101d4f8d0, request.tags.count);
        const s32 count = request.tags.count;
        request.activate = activateEvents;
        request.deactivate = BuildEvents(g_unk_7101d4fa80, count);
        memset(request.tags.ids, 0, sizeof(request.tags.ids));
        for (s32 i = 0; i < request.tags.count; i++) {
            UnkUnit36SystemEvent* activate = &request.activate[i];
            UnkUnit36SystemEvent* deactivate = &request.deactivate[i];
            UnkUnit36TagWord* word = &request.tags.words[i];
            fn_710002cccc(worker, &request.tags.ids[i], activate, deactivate, word);
        }
        fn_710002d3e0(reinterpret_cast<UnkUnit36Object*>(worker),
                      UnkUnit36RequestEvent(g_unk_7101d4f508));
        next = 4;
    } else {
        SetState(machine, 2);
        ReleaseTags(request);
        return;
    }
    SetState(machine, next);
}
