// Unit 176 (no reliable name): the unit's static initialiser. It builds two string ids, the two memory pools,
// the 66 blend states (the 64 of the stack, the base and the current one) and two pairs of handle sets.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkBlendStack.h"
#include "game/UnkTU170.h"
#include "types.h"

using base::global::CStrId;

struct UnkHandle {
    u8 pad_0x0[0x8];
    void* field_0x8;
};

// Up to 16 handles (stored 4-byte aligned) and an owner.
typedef UnkHandle* UnkHandlePtr __attribute__((aligned(4)));
struct UnkHandleSet {
    u32 count;
    UnkHandlePtr items[16];
    UnkHandle* owner;

    UnkHandleSet() {}
    UnkHandleSet(UnkHandle* const& item, UnkHandle* owner_) : count(1), owner(owner_) { items[0] = item; }
    // Keeps the non-null handles of a list.
    UnkHandleSet(UnkHandle* const* list, u32 n, UnkHandle* owner_) : count(0), owner(owner_) {
        for (u32 i = 0; i < n; i++) {
            if (list[i])
                items[count++] = list[i];
        }
    }
    UnkHandleSet& operator=(const UnkHandleSet& other) {
        __builtin_memcpy(items, other.items, (u32)(other.count * sizeof(UnkHandlePtr)));
        count = other.count;
        owner = other.owner;
        return *this;
    }
};
static_assert(sizeof(UnkHandleSet) == 0x90, "");

struct UnkPool_1587f0 {
    u8 pad_0x0[0x120];
};

extern UnkPool_1587f0 g_unk_716e29bcd0[];
extern UnkHandleSet g_unk_716e29bf30[2];
extern UnkHandleSet g_unk_716e29c050[2];

// The destructors of the three arrays above.
__attribute__((visibility("hidden"))) void fn_71001580c0(void*);
__attribute__((visibility("hidden"))) void fn_71001580f0(void*);
__attribute__((visibility("hidden"))) void fn_7100158110(void*);

// The unit's own statics: together they are what game/UnkBlendStack.h declares as g_unk_716e29c6d0. The
// compiler sorts them by size into one block.
namespace {
u8 g_unk_716e29c6d0_applied;
u32 g_unk_716e29c6d4 asm("g_unk_716e29c6d4");
u32 g_unk_716e29c6d8;
alignas(CStrId) u8 g_unk_716e29c6e0[sizeof(CStrId)];
alignas(CStrId) u8 g_unk_716e29c6e8[sizeof(CStrId)];
u64 g_unk_716e29c6f0;
u64 g_unk_716e29c6f8;
UnkBlendState g_unk_716e29c700;
UnkBlendState g_unk_716e29c71c;
UnkBlendState g_unk_716e29c738[64];
}  // namespace

// CLEANUP(steering): padding: the uses of the unit's statics in its other functions, which keep them in the block
void refl_UnkStaticsUse_7100158130(void** out) {
    out[0] = &g_unk_716e29c6d0_applied;
    out[1] = &g_unk_716e29c6d4;
    out[2] = &g_unk_716e29c6d8;
    out[3] = g_unk_716e29c6e0;
    out[4] = g_unk_716e29c6e8;
    out[5] = &g_unk_716e29c6f0;
    out[6] = &g_unk_716e29c6f8;
    out[7] = &g_unk_716e29c700;
    out[8] = &g_unk_716e29c71c;
    out[9] = g_unk_716e29c738;
}

static inline void Clear(UnkBlendState& state) {
    state.field_0x0 = 0;
    state.field_0x4 = 0;
    state.field_0x8 = 0;
    state.mode = 0;
    state.field_0x10 = 0;
    state.field_0x14 = 0;
    state.enable = false;
    state.field_0x19 = true;
}

static inline void Clear(UnkHandleSet& set) {
    set.count = 0;
    set.owner = nullptr;
}

// CLEANUP(steering): padding: the uses of the unit's statics in its other functions, which keep them in the block
void fn_7100158130() {
    g_unk_716e29c6d4 = 6;
    new (g_unk_716e29c6e0) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, g_unk_716e29c6e0, g_unk_7101a19000);
    new (g_unk_716e29c6e8) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, g_unk_716e29c6e8, g_unk_7101a19000);
    fn_71001537c0(&g_unk_716e29bcd0[0]);
    fn_71001537c0(&g_unk_716e29bcd0[1]);
    fn_7100000250(fn_71001580c0, nullptr, g_unk_7101a19000);
    for (UnkBlendState& state : g_unk_716e29c738)
        Clear(state);
    Clear(g_unk_716e29c700);
    Clear(g_unk_716e29c71c);
    for (UnkHandleSet& set : g_unk_716e29bf30)
        Clear(set);
    fn_7100000250(fn_71001580f0, nullptr, g_unk_7101a19000);
    for (UnkHandleSet& set : g_unk_716e29c050)
        Clear(set);
    fn_7100000250(fn_7100158110, nullptr, g_unk_7101a19000);
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
