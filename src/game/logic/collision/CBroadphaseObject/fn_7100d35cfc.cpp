// Dispatches an event to a chain of handlers (one of three handler functions, vf_0x0 to
// vf_0x10): while dispatching, the owner is marked busy; a handler is called when the owner's
// mask matches the event's first mask and the handler's mask its second. Stops at the first
// handler that returns 1; the result is the last handler's result (0 when none ran).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/UnkElement_7100d35be4.h"
#include "types.h"

struct UnkEvent_d35cfc {
    u8 unk_0x0[0x58];
    u32 mask_0x58;
    u32 mask_0x5c;
};

struct UnkHandler {
    virtual s32 vf_0x0(UnkEvent_d35cfc* event);
    virtual s32 vf_0x8(UnkEvent_d35cfc* event);
    virtual s32 vf_0x10(UnkEvent_d35cfc* event);
};

struct UnkDispatcher {
    u8 unk_0x0[0x64];
    u32 mask;
    u8 unk_0x68[0x98];
    UnkElement_7100d35be4* head;
    u8 unk_0x108[0x18];
    bool busy;
};

template <s32 (UnkHandler::*Handle)(UnkEvent_d35cfc*)>
static inline s32 Dispatch(UnkDispatcher* self, UnkEvent_d35cfc* event) {
    self->busy = true;
    s32 result = 0;
    for (UnkElement_7100d35be4* node = self->head; node; node = node->next) {
        if ((self->mask & event->mask_0x58) && (node->mask & event->mask_0x5c)) {
            result = (static_cast<UnkHandler*>(node->field_0x0)->*Handle)(event);
            if (result == 1)
                break;
        }
    }
    self->busy = false;
    return result;
}

s32 fn_7100d35cfc(UnkDispatcher* self, UnkEvent_d35cfc* event) { return Dispatch<&UnkHandler::vf_0x0>(self, event); }
s32 fn_7100d35d98(UnkDispatcher* self, UnkEvent_d35cfc* event) { return Dispatch<&UnkHandler::vf_0x8>(self, event); }
s32 fn_7100d35e34(UnkDispatcher* self, UnkEvent_d35cfc* event) { return Dispatch<&UnkHandler::vf_0x10>(self, event); }
