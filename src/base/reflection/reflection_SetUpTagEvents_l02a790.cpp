// Unit 36 of tools/tu_map.py (the NFP worker): the state handler that waits for the worker's scan.
// On an error it releases the request's tag events and moves the machine to 0x17 (or 2); otherwise it
// builds one pair of events per tag, attaches them through the worker and moves to state 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include <nn/os.h>

#include "../../../src/base/UnkUnit36/UnkUnit36_Nfp.h"
#include "game/UnkTU36.h"
#include "types.h"

namespace nn::os {
void DestroySystemEvent(SystemEventType* event);
}

// A system event that is destroyed with its object when it was created.
struct UnkUnit36SystemEvent {
    nn::os::SystemEventType event;

    UnkUnit36SystemEvent() { event.state = nn::os::SystemEventType::State_NotInitialized; }
    ~UnkUnit36SystemEvent() {
        if (event.state != nn::os::SystemEventType::State_NotInitialized)
            nn::os::DestroySystemEvent(&event);
    }
};

struct UnkUnit36TagWord {
    u32 field_0x0;
    u32 field_0x4;
};

// The tags of one scan: a word pair and an id per tag, and how many there are.
struct UnkUnit36TagTable {
    UnkUnit36TagWord words[9];  // 0x0
    u32 ids[9];  // 0x48
    s32 count;  // 0x6c
};

// The words of the request block g_unk_7101d4f508 this handler uses.
struct UnkUnit36ScanRequest {
    u8 answer[0x28];  // nn::os::EventType
    u8 unk_0x28[0x18];
    bool cancelled;  // 0x40
    u8 unk_0x41[3];
    UnkUnit36TagTable tags;  // 0x44
    s32 slot;  // 0xb4
    UnkUnit36SystemEvent* activate;  // 0xb8
    UnkUnit36SystemEvent* deactivate;  // 0xc0
};
static_assert(__builtin_offsetof(UnkUnit36ScanRequest, deactivate) == 0xc0, "");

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

// The number of events is read again after each one destroyed.
static inline void DestroyEvents(UnkUnit36SystemEvent*& events, const s32& count) {
    if (events) {
        for (s32 i = 0; i < count; i++)
            events[i].~UnkUnit36SystemEvent();
        events = nullptr;
    }
}

// Destroys the events of both arrays and forgets the tags.
static inline void ReleaseTags(UnkUnit36ScanRequest& request) {
    DestroyEvents(request.activate, request.tags.count);
    DestroyEvents(request.deactivate, request.tags.count);
    request.slot = 0;
    memset(&request.tags, 0, sizeof(request.tags));
}

// Builds one event per tag in the given storage.
static inline UnkUnit36SystemEvent* BuildEvents(char* storage, u64 count) {
    return new (storage) UnkUnit36SystemEvent[count];
}

// The worker's last result (an nn::Result) as a plain struct.
struct UnkUnit36Result {
    u32 value;
};

static inline UnkUnit36Result LastResult(UnkUnit36Static* worker) {
    return reinterpret_cast<UnkUnit36Result (*)(UnkUnit36Static*)>(fn_710002d320)(worker);
}

void fn_710002a790() {
    UnkUnit36Machine& machine = UnkUnit36GetMachine();
    machine.field_0x218 = 6;
    UnkUnit36ScanRequest& request = reinterpret_cast<UnkUnit36ScanRequest&>(g_unk_7101d4f508);
    if (!nn::os::TryWaitEvent(UnkUnit36RequestEvent(g_unk_7101d4f508))) {
        if (machine.field_0x21c == 2)
            request.cancelled = true;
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
    if (request.cancelled) {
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
