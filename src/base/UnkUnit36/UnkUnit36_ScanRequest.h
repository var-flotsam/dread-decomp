// Unit 36 of tools/tu_map.py (the NFP worker): the request block's tags and their events, shared by the
// state handlers that release them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once

#include <string.h>

#include <nn/os.h>

#include "UnkUnit36_Nfp.h"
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

// The request block g_unk_7101d4f508 with the tags of a scan.
struct UnkUnit36ScanRequest {
    u8 field_0x0[0x28];  // nn::os::EventType
    u8 unk_0x28[0x18];
    bool field_0x40;
    u8 unk_0x41[3];
    UnkUnit36TagTable tags;  // 0x44
    s32 field_0xb4;
    UnkUnit36SystemEvent* activate;  // 0xb8
    UnkUnit36SystemEvent* deactivate;  // 0xc0
    UnkUnit36SystemEvent* buffer;  // 0xc8
};
static_assert(__builtin_offsetof(UnkUnit36ScanRequest, buffer) == 0xc8, "");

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
    request.field_0xb4 = 0;
    memset(&request.tags, 0, sizeof(request.tags));
}

inline UnkUnit36ScanRequest& UnkUnit36GetScanRequest(UnkUnit36Request& request) {
    return reinterpret_cast<UnkUnit36ScanRequest&>(request);
}
