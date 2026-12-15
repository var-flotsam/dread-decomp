// Unit 2506: builds a takumaku request from a source's settings with its two position triples
// exchanged where the flags say so (each exchange sets the other triple's flag). Names and layouts
// are placeholders.

#include "base/UnkNoArg.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTakumakuSettings {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 flags;
};

struct UnkTakumakuRequest;
void fn_71006d4d4c(UnkTakumakuRequest* self, UnkWeakTarget* owner, const UnkTakumakuSettings* src,
                   UnkWeakTarget* other);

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
    bool swap_first = in.flags & 0x10;
    UnkTakumakuSettings settings;
    settings.field_0x0 = 0xffffffffu;
    settings.field_0x4 = in.field_0x4;
    settings.field_0x8 = in.field_0x8;
    settings.field_0xc = in.field_0xc;
    settings.field_0x10 = swap_first ? in.field_0x1c : in.field_0x10;
    settings.field_0x14 = swap_first ? in.field_0x20 : in.field_0x14;
    settings.field_0x18 = swap_first ? in.field_0x24 : in.field_0x18;
    settings.field_0x1c = in.field_0x1c;
    settings.field_0x20 = in.field_0x20;
    settings.field_0x24 = in.field_0x24;
    settings.field_0x28 = in.field_0x28;
    settings.flags = swap_first ? in.flags | 0x20 : in.flags;
    if (in.flags & 0x20) {
        settings.field_0x1c = in.field_0x10;
        settings.field_0x20 = in.field_0x14;
        settings.field_0x24 = in.field_0x18;
        settings.flags |= 0x10;
    }
    settings.flags |= in.flags & 0x200;
    if (in.flags & 1) {
        settings.flags |= 1;
        settings.field_0x0 = in.field_0x0;
    }
    UnkWeakTarget* owner = src->owner ? src->owner->target : nullptr;
    UnkWeakTarget* other = src->other ? src->other->target : nullptr;
    UnkTakumakuRequest request;
    fn_71006d4d4c(&request, owner, &settings, other);
    return request;
}
