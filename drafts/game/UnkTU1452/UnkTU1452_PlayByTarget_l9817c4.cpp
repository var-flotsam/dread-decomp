// Unit 1452: asks the object of fn_710097f198 for a target message; a target closer than 42 plays one
// animation on the owner, else the id table's (+0x1da0) one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU363.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern base::global::timeline::TLayers g_unk_7101d57cc8;  // no timeline layer, built on first use
extern u64 g_unk_7101d57cd0;                              // its guard

// NoLayers() and AllLayers() with their guards named, so that they and the id table's can be told apart.
inline const base::global::timeline::TLayers& NoLayers_l9817c4() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cd0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cd0)) {
            g_unk_7101d57cc8.bits = 0;
            __cxa_guard_release(&g_unk_7101d57cd0);
        }
    }
    return g_unk_7101d57cc8;
}

extern base::global::timeline::TLayers g_unk_7101d57cb8;  // every timeline layer, built on first use
extern u64 g_unk_7101d57cc0;                              // its guard

inline const base::global::timeline::TLayers& AllLayers_l9817c4() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cc0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cc0)) {
            g_unk_7101d57cb8.bits = u8(~NoLayers_l9817c4().bits);
            __cxa_guard_release(&g_unk_7101d57cc0);
        }
    }
    return g_unk_7101d57cb8;
}

extern UnkGameManagerIdTable g_unk_7101d552d0;  // the game's table of string ids, built on first use
extern u64 g_unk_7101d57848;                    // its guard
void DestroyIdTable_l9817c4(void* table) asm("_ZN21UnkGameManagerIdTableD1Ev");  // its destructor, as a function

// GameManagerIdTable() with its guard named, so that it can be told from the other guards here.
inline UnkGameManagerIdTable& IdTable_l9817c4() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57848), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57848)) {
            new (&g_unk_7101d552d0) UnkGameManagerIdTable();
            __cxa_atexit(DestroyIdTable_l9817c4, &g_unk_7101d552d0, g_unk_7101a19000);
            __cxa_guard_release(&g_unk_7101d57848);
        }
    }
    return g_unk_7101d552d0;
}

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

struct UnkMsg_b152 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;
};

struct UnkMsgSource_l9817c4 {
    void** vtable;

    void vf_0x2e8(UnkMsg_b152* msg, u64 a, u64 b, u64 c) {
        reinterpret_cast<void (*)(UnkMsgSource_l9817c4*, UnkMsg_b152*, u64, u64, u64)>(vtable[0x2e8 / 8])(this, msg, a,
                                                                                                        b, c);
    }
};

// The id table's string id at +0x1da0, which UnkGameManagerIdTable does not name yet.
struct UnkIdTable_l9817c4 {
    u8 pad_0x0[0x1da0];
    base::global::CStrId field_0x1da0;
};

struct UnkAnimOwner_l9817c4 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

static inline UnkStruct_7101176ea8* AnimationOf(UnkUnit1452_b56* self) {
    return reinterpret_cast<UnkAnimOwner_l9817c4*>(fn_710097f1b8(self))->animation;
}

// Sends the request to the animation's main track.
static inline void Send(UnkStruct_7101176ea8* animation, ActionInsertRequest request) {
    CAnimationComponent_SendActionRequestRecordToTrack(
        animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}

// Plays the animation for a target close by.
static void PlayNear(UnkUnit1452_b56* self, bool flag) {
    ActionBlendTime time = ActionInsertRequest::DefaultTime();
    AnimTimeRef start = ActionInsertRequest::DefaultStart();
    u32 mask = AllLayers_l9817c4().bits;
    UnkStruct_7101176ea8* animation = AnimationOf(self);
    ActionInsertRequest request(time, start, mask);
    request.action = 0x8efe16c30efce215;
    request.insertFlags.bits = flag ? 0x11 : 0x10;
    CAnimationComponent_SendActionRequestRecordToTrack(
        animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}

// Plays the id table's animation ("relaxshot2drag").
static void PlayRelaxed(UnkUnit1452_b56* self, bool flag) {
    s64 action = reinterpret_cast<const UnkIdTable_l9817c4&>(IdTable_l9817c4()).field_0x1da0.data->Key();
    ActionBlendTime time = ActionInsertRequest::DefaultTime();
    AnimTimeRef start = ActionInsertRequest::DefaultStart();
    u32 mask = AllLayers_l9817c4().bits;
    Send(AnimationOf(self), ActionInsertRequest(action, time, start, flag ? 0x11 : 0x10, mask));
}

// NON_MATCHING(minor): x22 and x23 are swapped for the two words of the blend time in the first branch.
void fn_71009817c4(UnkUnit1452_b56* self, bool flag) {
    UnkMsgSource_l9817c4* source =
        reinterpret_cast<UnkMsgSource_l9817c4*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
    UnkMsg_b152 msg;
    fn_71002878dc(&msg);
    source->vf_0x2e8(&msg, 0, 0, 0);
    if (msg.id != -1 && msg.field_0x2 != 0xff && msg.field_0xc < 42.0f) {
        PlayNear(self, flag);
    } else {
        PlayRelaxed(self, flag);
    }
    fn_7100287954(&msg);
}
