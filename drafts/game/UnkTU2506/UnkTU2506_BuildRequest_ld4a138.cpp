// Unit 2506: builds a takumaku request from a source's settings, taking each position triple from the
// other one where the flags say so. Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTakumakuRequest;
struct UnkTakumakuSettings;
void fn_71006d4d4c(UnkTakumakuRequest* self, UnkWeakTarget* owner, const UnkTakumakuSettings* src,
                   UnkWeakTarget* other);

struct UnkTriple_d4a138 {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkTakumakuSettings {
    u32 id;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    UnkTriple_d4a138 first;   // 0x10
    UnkTriple_d4a138 second;  // 0x1c
    u32 field_0x28;
    u32 flags;
};

struct UnkTakumakuRequest {
    WeakHandle* owner;
    WeakHandle* other;
    u8 settings[0x38];
};

struct UnkTakumakuHolder_d4a138 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkTakumakuSource_d4a138 {
    UnkTakumakuHolder_d4a138* other;  // 0x0
    UnkTakumakuHolder_d4a138* owner;  // 0x8
    UnkTakumakuSettings settings;     // 0x10
};

UnkTakumakuRequest fn_7100d4a138(UnkNoArg, const UnkTakumakuSource_d4a138* src) {
    const UnkTakumakuSettings& in = src->settings;
    UnkTakumakuSettings settings = in;
    settings.id = 0xffffffffu;
    if (in.flags & 0x10) {
        settings.first = in.second;
        settings.flags |= 0x20;
    }
    if (in.flags & 0x20) {
        settings.second = in.first;
        settings.flags |= 0x10;
    }
    settings.flags |= in.flags & 0x200;
    if (in.flags & 1) {
        settings.flags |= 1;
        settings.id = in.id;
    }
    UnkTakumakuRequest request;
    fn_71006d4d4c(&request, src->owner ? src->owner->target : nullptr, &settings,
                  src->other ? src->other->target : nullptr);
    return request;
}
