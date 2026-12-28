// CAnimationComponent's unit (tools/tu_map.py): an event starting. Adds its key to the key lists it
// names, tells the queued listeners (kind 3), then copies or re-anchors the owner's transform and
// restarts the owner's effect as the event's flags ask.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU127.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

struct UnkAnimEventData_a190;
void fn_7100d7c5c0(void* owner, UnkAnimEventData_a190* data);

struct UnkAnimEffect;

__attribute__((visibility("hidden"))) extern u32 g_unk_7172a0ae60;  // flag bits a new matrix clears

void fn_710117ecb0(base::UnkCountedDeferredWalk<void>* walk);
void fn_710117eb1c(base::UnkCountedDeferredSet<void>* self, void* value);

// A walk over the component's listeners (+0x438); ending the last one applies the changes made
// meanwhile (fn_710117ecb0).
struct UnkAnimListenersWalk_a190 : base::UnkCountedDeferredWalk<void> {
    using UnkCountedDeferredWalk::UnkCountedDeferredWalk;
    ~UnkAnimListenersWalk_a190() { fn_710117ecb0(this); }
};
struct UnkPairOwner;
struct UnkValueSource;
UnkValueSource** fn_71002dba48(UnkPairOwner* self);

// What the listeners are told: kind 3, the event's data and the source's name.
struct UnkAnimEventMsg_a190 {
    u32 kind;
    UnkAnimEventData_a190* info;
    base::global::CStrId name;

    UnkAnimEventMsg_a190(UnkAnimEventData_a190* info_, const CStrId& name_)
        : kind(3), info(info_), name(name_) {}
};

struct UnkAnimListener_a190 {
    u8 pad_0x0[8];
    void* context;
    bool (*callback)(void* context, UnkAnimEventMsg_a190* msg);
};

struct UnkAnimEventInfo_a190 {
    u8 pad_0x0[0x34];
    u32 keys;  // bit 0: the first key list, bit 1: the second
    CStrId key;
};

struct UnkAnimEventData_a190 {
    u8 pad_0x0[0x10];
    UnkAnimEventInfo_a190* info;
};

enum : u32 {
    kEventRestartEffect = 1u << 7,
    kEventCopyXform = 1u << 11,
    kEventKeepPosition = 1u << 12,
};

struct UnkAnimEvent_a190 {
    u32 flags;
    u8 pad_0x4[0xc];
    UnkAnimEventData_a190* data;  // 0x10
};

struct UnkAnimSource_a190 {
    u8 pad_0x0[0x7e];
    bool adds_keys;
};

struct UnkAnimEffectHolder_a190 {
    u8 pad_0x0[0x50];
    UnkAnimEffect* effect;
};

struct UnkAnimOwner_a190 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkAnimEffectHolder_a190* effects;  // 0x228
};

struct UnkAnimComponent_a190 {
    u8 pad_0x0[0x30];
    UnkAnimOwner_a190* owner;  // 0x30
    u8 pad_0x38[0x258 - 0x38];
    Transform xform;  // 0x258
    u8 pad_0x2b4[0x2d0 - 0x2b4];
    UnkGuiKeyList keys_0x2d0;
    u8 pad_0x300[0x80];
    UnkGuiKeyList keys_0x380;
    u8 pad_0x3b0[0x88];
    base::UnkCountedDeferredSet<void> listeners;  // 0x438
};
static_assert(__builtin_offsetof(UnkAnimComponent_a190, listeners) == 0x438, "layout");

// A matrix as four rows, each a pair and two more floats.
struct UnkRowPair_a190 {
    f32 x, y;
};
struct UnkRow_a190 {
    UnkRowPair_a190 xy;
    f32 z;
    f32 w;

    UnkRow_a190(const UnkRow_a190& other) : xy(other.xy), z(other.z), w(other.w) {}
    UnkRow_a190& operator=(const UnkRow_a190& other) {
        xy = other.xy;
        z = other.z;
        w = other.w;
        return *this;
    }
};
struct UnkRowMatrix_a190 {
    UnkRow_a190 rows[4];
};

// Sends the message to every listener and drops those that are done.
static inline void TellListeners(base::UnkCountedDeferredSet<void>* listeners, UnkAnimEventMsg_a190* msg) {
    UnkAnimListenersWalk_a190 walk(listeners);
    void** end = listeners->items.data + listeners->items.count;
    for (void** it = listeners->items.data; it != end; ++it) {
        UnkAnimListener_a190* listener = static_cast<UnkAnimListener_a190*>(*it);
        if (!listener || !listener->callback || !listener->callback(listener->context, msg))
            fn_710117eb1c(listeners, listener);
    }
}

// Word-by-word assignment of a whole transform.
static inline void AssignXform(const Transform& src, Transform* dst) {
    if (&src == dst)
        return;
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(dst->m), *reinterpret_cast<const base::math::Matrix44*>(src.m));
    dst->angle = src.angle;
    dst->scale = src.scale;
    dst->flags = src.flags;
}

void fn_710117a190(UnkAnimComponent_a190* self, UnkAnimSource_a190* source, UnkAnimEvent_a190* event) {
    fn_7100d7c5c0(self->owner, event->data);
    {
        UnkAnimEventMsg_a190 msg(
            event->data, *reinterpret_cast<CStrId*>(fn_71002dba48(reinterpret_cast<UnkPairOwner*>(source))));
        TellListeners(&self->listeners, &msg);
    }

    if (source->adds_keys) {
        if (event->data->info->keys & 1)
            fn_710002fd10(&self->keys_0x2d0, &event->data->info->key);
        if (event->data->info->keys & 2)
            fn_710002fd10(&self->keys_0x380, &event->data->info->key);
    }

    if (event->flags & kEventCopyXform) {
        AssignXform(self->owner->xform, &self->xform);
    } else if (event->flags & kEventKeepPosition) {
        // The component's own matrix, moved to the owner's position.
        const base::math::Matrix44& from = self->owner->xform.GetMatrix();
        f32 x = from.m[3];
        f32 y = from.m[7];
        f32 z = from.m[11];
        UnkRowMatrix_a190 m = reinterpret_cast<const UnkRowMatrix_a190&>(self->xform.GetMatrix());
        m.rows[0].w = x;
        m.rows[1].w = y;
        m.rows[2].w = z;
        reinterpret_cast<UnkRowMatrix_a190&>(self->xform.m) = m;
        self->xform.flags = (self->xform.flags | 8) & ~g_unk_7172a0ae60;
    }

    if (event->flags & kEventRestartEffect) {
        UnkAnimEffectHolder_a190* effects = self->owner->effects;
        if (effects && effects->effect)
            fn_7100143618(effects->effect, true, 0.0f);
    }
}
