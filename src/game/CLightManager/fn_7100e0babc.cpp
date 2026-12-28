// Three functions that move an object from one pointer list to another: its flag (at 0x20 or
// 0x28) is cleared, then every entry equal to it is erased from the second list and the object
// appended to the first (once per entry). The index moves on after an erase, as in the
// original. The two lists sit at `Offset` + 8 and `Offset` + 0x30. Three more take the last
// object off the first list, set its flag and append it to the second.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CLightManager.h"
#include "game/UnkTU290.h"
#include "types.h"

struct UnkListedObj;

// Erasing moves the later entries down with memcpy.
struct UnkPtrList_e0babc : base::global::CRntVector<UnkListedObj*> {
    void EraseAt(u64 index) {
        if (index < count) {
            __builtin_memcpy(&data[index], &data[index + 1], (u64)(u32)(count - 1 - (u32)index) * 8);
            --count;
        }
    }
};

struct UnkListPair {
    u8 unk_0x0[0x8];
    base::global::CRntVector<UnkListedObj*> active;
    UnkPtrList_e0babc pending;
};

template <u32 Offset, u32 Flag, UnkListedObj** (*Get)(UnkPtrList_e0babc*, u32)>
static inline void Activate(char* self, UnkListedObj* obj) {
    if (!obj)
        return;
    UnkListPair* lists = reinterpret_cast<UnkListPair*>(self + Offset);
    fn_710020c8ac(reinterpret_cast<char*>(obj) + Flag, false);
    for (u64 i = 0; i < lists->pending.count; ++i) {
        if (*Get(&lists->pending, i) == obj) {
            lists->pending.EraseAt(i);
            lists->active.PushBack(obj);
        }
    }
}

UnkListedObj** fn_7100e0a49c(UnkPtrList_e0babc* list, u32 index);
UnkListedObj** fn_7100e0a73c(UnkPtrList_e0babc* list, u32 index);

void fn_7100e0babc(char* self, UnkListedObj* obj) { Activate<0x0, 0x20, fn_7100e0a49c>(self, obj); }
void fn_7100e0bc40(char* self, UnkListedObj* obj) { Activate<0x50, 0x28, fn_7100e0a5ec>(self, obj); }
void fn_7100e0bdc4(char* self, UnkListedObj* obj) { Activate<0xa0, 0x20, fn_7100e0a73c>(self, obj); }

template <u32 Offset, u32 Flag>
static inline UnkListedObj* Deactivate(char* self) {
    UnkListPair* lists = reinterpret_cast<UnkListPair*>(self + Offset);
    if (lists->active.count == 0)
        return nullptr;
    UnkListedObj* obj = *(lists->active.data + lists->active.count - 1);
    fn_710020c8ac(reinterpret_cast<char*>(obj) + Flag, true);
    --lists->active.count;
    lists->pending.PushBack(obj);
    return obj;
}

UnkListedObj* fn_7100e0b658(char* self) { return Deactivate<0x0, 0x20>(self); }
UnkListedObj* fn_7100e0b770(char* self) { return Deactivate<0x50, 0x28>(self); }
UnkListedObj* fn_7100e0b888(char* self) { return Deactivate<0xa0, 0x20>(self); }
