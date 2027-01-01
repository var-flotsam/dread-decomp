// Unit 1036: clips a 2D segment around the other registered actors: for each actor of the manager's list
// (other than the owner's) that falls within the segment, the segment keeps the longer of the two pieces
// left on either side of it, twice the owner's radius away.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU852.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCountedList_b260;
void fn_71006a15c8(UnkCountedList_b260* self, const UnkCountedList_b260* other);
f32 fn_71001261ac(const UnkSegment2D* seg, UnkVec2Result point);

// A position returned in memory (x8): 16 bytes, not trivially copyable.
struct UnkActorPosition {
    f32 x, y, z, w;
    UnkActorPosition(const UnkActorPosition& other);
};

// A position's x and y, as the original builds its argument for fn_71001261ac: projected in place.
struct UnkFlatPoint_l6a1324 {
    CVector2D xy;
    explicit UnkFlatPoint_l6a1324(const UnkActorPosition& position) {
        fn_710007b430(&xy, reinterpret_cast<const CVector3D*>(&position));
    }
    UnkFlatPoint_l6a1324(const UnkFlatPoint_l6a1324& other) : xy(other.xy) {}
};
using UnkPlaceOnSegmentFn_l6a1324 = f32 (*)(const UnkSegment2D* seg, UnkFlatPoint_l6a1324 point);

// A counted reference to an actor.
struct UnkActorRef_l6a1324 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Destroy();  // vf_0x10
    s32 ref_count;           // 0x8
    UnkActor* actor;         // 0x10
};

// Holds a reference for as long as it lives.
struct UnkActorRefHolder_l6a1324 {
    UnkActorRef_l6a1324* ref;

    UnkActorRefHolder_l6a1324(const UnkActorRefHolder_l6a1324& other) : ref(nullptr) { Set(other.ref); }
    ~UnkActorRefHolder_l6a1324() { Set(nullptr); }
    void Set(UnkActorRef_l6a1324* p) {
        if (ref != p) {
            if (p)
                ++p->ref_count;
            if (UnkActorRef_l6a1324* old = ref) {
                if (--old->ref_count == 0)
                    old->Destroy();
            }
            ref = p;
        }
    }
    UnkActor* Get() const { return ref ? ref->actor : nullptr; }
};

struct UnkActorRefNode_l6a1324 {
    UnkActorRefHolder_l6a1324 value;
    UnkActorRefNode_l6a1324* next;
};

// A copy of the manager's actor list (UnkCountedList_b260; fn_71006a15c8 copies, fn_710059c7b8 destroys).
struct UnkActorRefList_l6a1324 {
    u8 pad_0x0[0x10];
    UnkActorRefNode_l6a1324* head;  // 0x10
    u8 pad_0x18[0x58];

    UnkActorRefList_l6a1324(const UnkActorRefList_l6a1324& other) {
        fn_71006a15c8(reinterpret_cast<UnkCountedList_b260*>(this),
                      reinterpret_cast<const UnkCountedList_b260*>(&other));
    }
    ~UnkActorRefList_l6a1324() { fn_710059c7b8(this); }
};

// The manager, as far as its actor list.
struct UnkActorManager_l6a1324 {
    u8 pad_0x0[0x840];
    UnkActorRefList_l6a1324 actors;  // 0x840
};

struct UnkClipOwner_l6a1324 {
    u8 pad_0x0[0x8];
    UnkActor* actor;  // 0x8
};

// A piece of a segment, empty unless set.
struct UnkPiece_l6a1324 {
    CVector2D end;
    CVector2D start;

    UnkPiece_l6a1324() : end{0.0f, 0.0f}, start{0.0f, 0.0f} {}

    f32 LengthSq() const {
        const f32 dx = end.x - start.x;
        const f32 dy = end.y - start.y;
        return dx * dx + dy * dy;
    }
};

static inline const UnkActorManager_l6a1324& Manager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return *reinterpret_cast<const UnkActorManager_l6a1324*>(manager);
}

// CLEANUP(steering): __builtin_assume_aligned between the picks of start and end: each pick becomes two selects
void fn_71006a1324(UnkClipOwner_l6a1324* self, UnkSegment2D* seg) {
    UnkActorRefList_l6a1324 actors(Manager().actors);
    for (UnkActorRefNode_l6a1324* node = actors.head; node; node = node->next) {
        UnkActorRefHolder_l6a1324 ref(node->value);
        if (ref.Get() == self->actor)
            continue;
        const f32 t = reinterpret_cast<UnkPlaceOnSegmentFn_l6a1324>(fn_71001261ac)(
            seg, UnkFlatPoint_l6a1324(fn_7100d7b7a8(ref.Get())));
        if (!(t >= 0.0f && t <= 1.0f))
            continue;

        const f32 dx = seg->end.x - seg->start.x;
        const f32 dy = seg->end.y - seg->start.y;
        const f32 length = fn_7100125fbc(seg);
        const f32 margin = (self->actor->field_0x37c + self->actor->field_0x37c) / length;
        const f32 lower = t - margin;
        const f32 upper = t + margin;
        UnkPiece_l6a1324 before;
        if (lower > 0.001f) {
            before.start = seg->start;
            const f32 offset_x = dx * lower;
            const f32 offset_y = dy * lower;
            before.end.x = offset_x + seg->start.x;
            before.end.y = offset_y + seg->start.y;
        }
        UnkPiece_l6a1324 after;
        if (upper < 0.999f) {
            const f32 offset_x = dx * upper;
            const f32 offset_y = dy * upper;
            after.start.x = offset_x + seg->start.x;
            after.start.y = offset_y + seg->start.y;
            after.end = seg->end;
        }
        // Keep the longer piece; the cached length is stale then.
        const bool keep_before = before.LengthSq() > after.LengthSq();
        if (keep_before)
            seg->start = before.start;
        else
            seg->start = after.start;
        seg = static_cast<UnkSegment2D*>(__builtin_assume_aligned(seg, alignof(UnkSegment2D)));
        if (keep_before)
            seg->end = before.end;
        else
            seg->end = after.end;
        seg->field_0x10 = -1.0f;
    }
}
