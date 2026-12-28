// Queries up to 64 objects around a point and switches each one (by its kind) to state 2 or 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkRefCounted_aaac80 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 ref_count;
};

struct UnkRef_aaac80 {
    UnkRefCounted_aaac80* ptr = nullptr;

    ~UnkRef_aaac80() {
        if (auto* held = ptr; held && --held->ref_count == 0)
            held->Delete();
    }
};

struct UnkQueryObj;

struct UnkHit {
    UnkQueryObj* obj;
    UnkRef_aaac80 field_0x8;
    UnkRef_aaac80 field_0x10;
    s32 field_0x18 = -1;
    f32 field_0x1c[12] = {};
};

bool fn_7100ca257c(void* where, void* filter, bool each_contact, u32 max, UnkHit* hits, u32* count, f32 f);

struct UnkSwitcher {
    virtual void vf_0x0();
    bool vf_0x300(u32 kind) {
        return reinterpret_cast<bool (*)(UnkSwitcher*, u32)>((*reinterpret_cast<void***>(this))[0x300 / 8])(this,
                                                                                                         kind);
    }
};

// `f` (s0) reaches the query untouched in the original, which computes with it (tools/forwarded_args.py).
void fn_7100aaac80(UnkSwitcher* self, void* where, void* filter, f32 f) {
    if (g_unk_7101d47310->field_0x1af8->field_0xdc)
        return;
    u32 count = 0;
    UnkHit hits[64];
    fn_7100ca257c(where, filter, false, 64, hits, &count, f);
    for (u32 i = 0; i < count; ++i) {
        UnkQueryObj* obj = hits[i].obj;
        if (!obj)
            continue;
        u32 kind = fn_7100c9e960(obj);
        if (kind == 8)
            continue;
        if (self->vf_0x300(kind)) {
            fn_7100c9ea08(obj);
            fn_7100c9e6ac(obj, 2, false, false);
        } else {
            fn_7100c9e6ac(obj, 1, false, false);
        }
    }
}
