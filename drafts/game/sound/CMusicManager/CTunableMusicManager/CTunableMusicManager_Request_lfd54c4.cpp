// sound::CMusicManager::CTunableMusicManager's unit: takes a music request for a slot, either replacing the slot's
// entry (kept in the slot's list or not, as the kind's bits say) or adding the request to the list under it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkMusicRequest_b0019.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CStrId;

struct UnkMgr_0xf18;
struct UnkRequest_7100fd16ec;
struct UnkMusicSlots_b0019;
struct UnkMusicMgr_lfd5ecc;

void fn_7100fd4544(UnkMgr_0xf18*, u32, UnkRequest_7100fd16ec*, __attribute__((noescape)) const UnkMask* kind);
// The mask is passed by address and not kept (the unit defines it, so the original can tail-call after
// passing it).
void fn_7100fd5a90(UnkMusicSlots_b0019* self, u32 index, __attribute__((noescape)) const UnkMask* mask);
void fn_7100fd5c10(UnkMusicSlots_b0019* self, u32 index, UnkMusicRequest_b0019* request, u32 unused, bool replace);
void fn_7100fd613c(UnkMusicSlots_b0019* self, u32 index, bool immediate);
void fn_7100fd5ecc(UnkMusicMgr_lfd5ecc* self, u32 index, bool hold, f32 time);
UnkPathVec_b0019* fn_7100fdd4fc(UnkPathVec_b0019* self, const UnkPathVec_b0019* other);

static inline const UnkMask* AddressOf(const UnkMask& kind) { return &kind; }

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

// A request's list of file paths, assigned out of line.
struct UnkMusicPaths_lfd54c4 : UnkPathVec_b0019 {
    UnkMusicPaths_lfd54c4& operator=(const UnkMusicPaths_lfd54c4& other) {
        fn_7100fdd4fc(this, &other);
        return *this;
    }
};

// The list's first record.
inline UnkPathRecord_b0019& FirstPath_lfd54c4(UnkPathVec_b0019& paths) { return PathAt(paths, 0); }

static inline bool SamePath_lfd54c4(const UnkPathRecord_b0019& a, const UnkPathRecord_b0019& b) {
    return a.id.data == b.id.data;
}

// A music request (0x60 bytes).
struct UnkMusicRequest_lfd54c4 {
    s32 channel;
    u32 field_0x4;
    f32 volume;  // 0x8
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    s32 field_0x1c;
    s32 field_0x20;
    u8 field_0x24;
    bool field_0x25;
    bool field_0x26;
    UnkMusicPaths_lfd54c4 paths;          // 0x28
    void (*on_silent)(const char* path);  // 0x50
    CStrId name;                          // 0x58
};
static_assert(sizeof(UnkMusicRequest_lfd54c4) == 0x60, "UnkMusicRequest_lfd54c4 layout");

// The slots' requests, grown to hold an index past the end.
struct UnkMusicRequests_lfd54c4 {
    UnkMusicRequest_lfd54c4* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    inline UnkMusicRequest_lfd54c4& operator[](u32 i) {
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

struct UnkSlotArray_b0019 {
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

struct UnkMusicMgr_lfd54c4 {
    u8 pad_0x0[0xb8];
    UnkMusicRequests_lfd54c4 requests;  // 0xb8
    u8 pad_0xd0[0x10];
    UnkSlotArray_b0019 slots;  // 0xe0
    u8 pad_0xf8[0xe10];
    bool field_0xf08;
};
static_assert(__builtin_offsetof(UnkMusicMgr_lfd54c4, field_0xf08) == 0xf08, "UnkMusicMgr_lfd54c4 layout");

void fn_7100fd54c4(void* manager, s32 slot, const UnkMusicRequest_l08cdc0* new_request, UnkMusicKind_l08cdc0 kind) {
    auto* self = static_cast<UnkMusicMgr_lfd54c4*>(manager);
    auto* lists = static_cast<UnkMusicSlots_b0019*>(manager);
    auto* request = reinterpret_cast<UnkMusicRequest_lfd54c4*>(const_cast<UnkMusicRequest_l08cdc0*>(new_request));
    if (request->paths.count == 0)
        return;

    UnkMusicRequest_lfd54c4& current = self->requests[slot];
    bool named = current.name.data != &g_string_pool->empty;
    if (named && current.paths.count != 0 &&
        (SamePath_lfd54c4(FirstPath_lfd54c4(current.paths), FirstPath_lfd54c4(request->paths)) ||
         current.name == request->name)) {
        if (current.channel > request->channel) {
            fn_7100fd5c10(lists, slot, reinterpret_cast<UnkMusicRequest_b0019*>(request), 0, true);
            return;
        }
        self->requests[slot] = *request;
        if (current.channel < request->channel)
            fn_7100fd5a90(lists, slot, AddressOf(UnkMask(1u << request->channel)));
        fn_7100fd4544(static_cast<UnkMgr_0xf18*>(manager), slot, reinterpret_cast<UnkRequest_7100fd16ec*>(request),
                      reinterpret_cast<const UnkMask*>(&kind));
        return;
    }
    if (self->field_0xf08 && !(kind.value & 2) && request->channel != 8) {
        fn_7100fd5c10(lists, slot, reinterpret_cast<UnkMusicRequest_b0019*>(request), 0, true);
        return;
    }
    if (named) {
        if (!(kind.value & 2) && request->channel < current.channel) {
            fn_7100fd5c10(lists, slot, reinterpret_cast<UnkMusicRequest_b0019*>(request), 0, true);
            return;
        }
        if ((!(kind.value & 0x20) && request->channel < current.channel) || (kind.value & 0x14))
            fn_7100fd5d7c(lists, slot, reinterpret_cast<const u64*>(&current.name));
        else
            fn_7100fd5c10(lists, slot, reinterpret_cast<UnkMusicRequest_b0019*>(&current), 0, false);
        f32 time = request->field_0x10;
        fn_7100fd5ecc(static_cast<UnkMusicMgr_lfd5ecc*>(manager), slot, (kind.value & 0x34) == 0x20, time);
    }
    if (self->slots[slot].count != 0 &&
        static_cast<UnkMusicRequest_lfd54c4*>(self->slots[slot].tail)->name.data == request->name.data) {
        fn_7100fd613c(lists, slot, true);
        return;
    }
    fn_7100fd4544(static_cast<UnkMgr_0xf18*>(manager), slot, reinterpret_cast<UnkRequest_7100fd16ec*>(request),
                  reinterpret_cast<const UnkMask*>(&kind));
}
