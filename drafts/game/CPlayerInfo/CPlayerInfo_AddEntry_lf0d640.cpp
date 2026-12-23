// CPlayerInfo's unit (tools/tu_map.py unit 2592): adds a flag entry (a counted reference to the weak handle of
// `source`, a value and two cleared flags) at the end of the inline list at +0x90. Names and layouts are
// placeholders.
#include <new>

#include "base/UnkCountedArray.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace {

#pragma pack(push, 4)
// A counted reference to a weak handle.
struct UnkHandleRef_lf0d640 {
    WeakHandle* handle;

    explicit UnkHandleRef_lf0d640(WeakHandle* other) : handle(nullptr) { AssignRef(&handle, other); }
    ~UnkHandleRef_lf0d640() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

struct UnkFlagState_lf0d640 {
    u32 value;
    bool flag;
    bool field_0x5;
};

struct UnkFlagItem_lf0d640 {
    UnkHandleRef_lf0d640 ref;
    UnkFlagState_lf0d640 state;  // 0x8

    explicit UnkFlagItem_lf0d640(WeakHandle* handle) : ref(handle) {}
};
#pragma pack(pop)

}  // namespace

using UnkFlagList_lf0d640 = base::UnkCountedArray<UnkFlagItem_lf0d640, 4>;

struct UnkPlayerInfo_lf0d640 {
    u8 pad_0x0[0x90];
    UnkFlagList_lf0d640 flags;  // 0x90
};

void fn_7100f0d640(UnkPlayerInfo_lf0d640* self, UnkWeakTarget* source, u32 value) {
    UnkHandleRef_lf0d640 held(GetWeakHandle(source));
    u8* storage = self->flags.storage;
    u32 index = self->flags.count;
    new (storage + index * sizeof(UnkFlagItem_lf0d640)) UnkFlagItem_lf0d640(held.handle);
    UnkFlagItem_lf0d640& added = reinterpret_cast<UnkFlagItem_lf0d640*>(storage)[index];
    added.state.value = value;
    added.state.flag = false;
    added.state.field_0x5 = false;
    ++self->flags.count;
}
