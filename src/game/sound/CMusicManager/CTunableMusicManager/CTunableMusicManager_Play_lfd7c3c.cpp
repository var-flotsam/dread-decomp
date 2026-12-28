// sound::CMusicManager::CTunableMusicManager's unit: plays a request on a track, restarting the track's
// entry when the request names another path and stopping the track's queued requests when asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkMask.h"
#include "game/UnkNodeList_b0019.h"
#include "game/UnkTU23.h"
#include "game/UnkTU99.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

struct UnkMusicMgr_lfd5ecc;
struct UnkMusicSlots_b0019;

void fn_7100fd5ecc(UnkMusicMgr_lfd5ecc* self, u32 index, bool hold, f32 time);
// The mask is passed by address and not kept (the unit defines it, so the original can tail-call after
// passing it).
void fn_7100fd5a90(UnkMusicSlots_b0019* self, u32 index, __attribute__((noescape)) const UnkMask* mask);
void fn_7100fd613c(UnkMusicSlots_b0019* self, u32 index, bool immediate);

// A request (and a queued node of a track's list): its file paths at +0x28.
struct UnkMusicRequest_lfd7c3c {
    u8 pad_0x0[0x28];
    UnkPathVec_b0019 paths;  // 0x28
};

// A track's entry in the request array at +0xb8.
struct UnkMusicEntry_lfd7c3c {
    u32 kind;  // 0x0: the entry's bit in a mask
    u8 pad_0x4[0x21];
    bool keep;  // 0x25
    u8 pad_0x26[0x2];
    UnkPathVec_b0019 paths;  // 0x28
    u8 pad_0x50[0x10];
};
static_assert(sizeof(UnkMusicEntry_lfd7c3c) == 0x60, "UnkMusicEntry_lfd7c3c layout");

struct UnkEntryArray_lfd7c3c {
    UnkMusicEntry_lfd7c3c* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    UnkMusicEntry_lfd7c3c& operator[](u32 i) {
        if (autoGrow && count <= i) {
            u32 n = capacity;
            if (capacity <= i && step != 0)
                n = (i / step + 1) * step;
            fn_7100fddcb4(reinterpret_cast<base::global::CRntVector<UnkMusicEntry_0x60>*>(this), n);
            fn_7100fde4d8(reinterpret_cast<UnkArray_fdd2b4*>(this), i + 1);
        }
        return data[i];
    }
};

struct UnkSlotArray_lfd7c3c {
    UnkMusicSlot_0x38* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    inline UnkMusicSlot_0x38& operator[](u32 index) {
        if (autoGrow && count <= index) {
            u32 n = capacity;
            if (capacity <= index && step != 0)
                n = (index / step + 1) * step;
            auto* v = reinterpret_cast<base::global::CRntVector<UnkMusicSlot_0x38>*>(this);
            fn_7100fde040(v, n);
            fn_7100fde040(v, index + 1);
            for (u32 i = count; i < index + 1; ++i)
                new (&data[i]) UnkMusicSlot_0x38();
            count = index + 1;
        }
        return data[index];
    }
};

struct UnkMusicMgr_lfd7c3c {
    u8 pad_0x0[0xb8];
    UnkEntryArray_lfd7c3c entries;  // 0xb8
    u8 pad_0xd0[0x10];
    UnkSlotArray_lfd7c3c slots;  // 0xe0
    u8 pad_0xf8[0x158];
    u32 track_count;  // 0x250
};
static_assert(__builtin_offsetof(UnkMusicMgr_lfd7c3c, track_count) == 0x250, "UnkMusicMgr_lfd7c3c layout");

struct UnkSoundTunable_lfd7c3c {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
};

struct UnkSoundManager_lfd7c3c {
    u8 pad_0x0[0x8];
    u8 ramps[1];  // 0x8: the ramp table
};

// What the walks of a track's list end at (fn_7100fd8720 indexes the track again for it too).
static inline UnkMusicRequest_lfd7c3c* End(const UnkNodeList_b0019&) { return nullptr; }

static inline UnkNodeList_b0019& List(UnkMusicSlot_0x38& slot) { return reinterpret_cast<UnkNodeList_b0019&>(slot); }

static inline bool SamePath(const UnkPathRecord_b0019& a, const UnkPathRecord_b0019& b) {
    return a.id.data == b.id.data;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100fd7c3c(UnkMgr_0xf18* manager, u32 index, UnkRequest_7100fd16ec* request, f32 time, UnkMask kind,
                   UnkMask mask) {
    UnkMusicMgr_lfd7c3c* self = reinterpret_cast<UnkMusicMgr_lfd7c3c*>(manager);
    UnkMusicRequest_lfd7c3c* req = reinterpret_cast<UnkMusicRequest_lfd7c3c*>(request);
    if (index >= self->track_count)
        return;
    if (index < self->entries.count && (kind.bits & 4))
        fn_7100fd8720(reinterpret_cast<UnkMusicSlotOwner_fd8720*>(self), index);

    UnkMusicEntry_lfd7c3c& entry = self->entries[index];
    u32 count = self->entries.count;
    u32 bit = 1u << entry.kind;
    bool hasPaths = entry.paths.count != 0;
    bool masked = (mask.bits & bit) != 0;

    bool same = true;
    if (req->paths.count != 0)
        same = SamePath(req->paths.data[0], PathAt(entry.paths, 0));

    bool wanted = index < count && hasPaths && masked && same;
    bool immediate = !entry.keep;
    if (wanted) {
        if (!(kind.bits & 2) || self->slots[index].count == 0)
            fn_7100fd5ecc(reinterpret_cast<UnkMusicMgr_lfd5ecc*>(self), index, false, time);
    }
    if (kind.bits & 8) {
        UnkMask copy(mask);
        fn_7100fd5a90(reinterpret_cast<UnkMusicSlots_b0019*>(self), index, &copy);
    }
    if (!wanted)
        return;

    if (kind.bits & 2) {
        auto* last = reinterpret_cast<UnkMusicRequest_lfd7c3c*>(List(self->slots[index]).tail);
        if (last != End(List(self->slots[index]))) {
            if (!SamePath(PathAt(entry.paths, 0), last->paths.data[0]))
                fn_7100fd5ecc(reinterpret_cast<UnkMusicMgr_lfd5ecc*>(self), index, false, time);
        }
        fn_7100fd613c(reinterpret_cast<UnkMusicSlots_b0019*>(self), index, immediate);
    } else {
        auto* sound = reinterpret_cast<UnkSoundManager_lfd7c3c*>(g_unk_7101d4d820);
        const f32 volume = reinterpret_cast<const UnkSoundTunable_lfd7c3c&>(g_tunable_sound_system_atk).field_0x3c;
        fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(sound->ramps), 5, volume,
                      time >= 0.0f ? time : 1.0f);
    }
}
