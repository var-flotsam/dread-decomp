// CPlayerInfo's unit (tools/tu_map.py unit 2592): adds a flag entry (a counted reference to the weak handle of
// `source`, a value and two cleared flags) at the end of the inline list at +0x90.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    UnkHandleRef_lf0d640(const UnkHandleRef_lf0d640& other) : handle(nullptr) { AssignRef(&handle, other.handle); }
    ~UnkHandleRef_lf0d640() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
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
    u8 state[sizeof(UnkFlagState_lf0d640)];  // 0x8: room for the entry's state, built in place

    explicit UnkFlagItem_lf0d640(const UnkHandleRef_lf0d640& other) : ref(other) {}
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
    new (storage + index * sizeof(UnkFlagItem_lf0d640)) UnkFlagItem_lf0d640(held);
    UnkFlagItem_lf0d640& added = reinterpret_cast<UnkFlagItem_lf0d640*>(storage)[index];
    new (added.state) UnkFlagState_lf0d640{value, false, false};
    ++self->flags.count;
}
