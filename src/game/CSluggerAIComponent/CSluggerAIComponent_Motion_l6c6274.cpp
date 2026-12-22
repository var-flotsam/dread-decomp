// CSluggerAIComponent unit: fn_71006c6274 gives the whole-timeline motion of the animation action `key` names,
// from the unit's cache or, the first time, sampled from the owner's animation and cached. False when there is
// no such action. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTimeline {
    u8 pad_0x0[0x24];
    s32 frame_count;
    u8 pad_0x28[0x58];
    UnkMotionTracks* tracks;  // 0x80
};

// The motion's transform; assigning it to itself does nothing.
struct UnkSluggerTransform_l6c6274 {
    Transform value;

    UnkSluggerTransform_l6c6274& operator=(const UnkSluggerTransform_l6c6274& o) {
        if (this != &o) {
            base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(value.m),
                                   *reinterpret_cast<const base::math::Matrix44*>(o.value.m));
            value.angle = o.value.angle;
            value.scale = o.value.scale;
            value.flags = o.value.flags;
        }
        return *this;
    }
};

// What fn_71007142e8 builds and fn_7100b8b3bc fills (0x70 bytes).
struct UnkSluggerMotion_l6c6274 {
    UnkSluggerTransform_l6c6274 xform;
    u32 mode;                    // 0x5c
    base::math::Vector3 vector;  // 0x60
    f32 field_0x6c;
};
static_assert(sizeof(UnkSluggerMotion_l6c6274) == 0x70, "layout");

struct UnkSluggerMotionNode_l6c6274 {
    u64 key;
    UnkSluggerMotion_l6c6274 motion;     // 0x8
    UnkSluggerMotionNode_l6c6274* next;  // 0x78
};

// What the insert returns (0x20 bytes; unused here).
struct UnkSluggerInsertResult_l6c6274 {
    UnkSluggerMotionNode_l6c6274* node;
    void* bucket;
    void* field_0x10;
    bool inserted;
};

struct UnkSluggerMotionCache_l6c6274 {
    UnkSluggerMotionNode_l6c6274** buckets;
    u32 count;
    u32 capacity;

    u32 IndexOf(const u64& key) const { return ((u32)(key >> 32) ^ (u32)key) % capacity; }

    UnkSluggerMotionNode_l6c6274* Find(const u64& key) const {
        if (count == 0)
            return nullptr;
        u32 index = IndexOf(key);
        if (index >= count)
            return nullptr;
        for (UnkSluggerMotionNode_l6c6274* node = buckets[index]; node; node = node->next) {
            if (node->key == key)
                return node;
        }
        return nullptr;
    }
};

__attribute__((visibility("hidden"))) extern UnkSluggerMotionCache_l6c6274 g_unk_7172708078;

UnkSluggerMotionNode_l6c6274** fn_71006c6c98(UnkSluggerMotionCache_l6c6274* self, u32 index);
UnkSluggerInsertResult_l6c6274 fn_71006c6e74(UnkSluggerMotionCache_l6c6274* self, const u64* key,
                                             const UnkSluggerMotion_l6c6274* motion);

struct UnkSluggerOwner_l6c6274 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkSluggerAI_l6c6274 {
    u8 pad_0x0[0x30];
    UnkSluggerOwner_l6c6274* owner;
};

struct UnkSlugger_l6c5dfc;

bool fn_71006c6274(UnkSlugger_l6c5dfc* self, const u64* key, UnkStruct_71007142e8* out) {
    UnkSluggerMotion_l6c6274* result = reinterpret_cast<UnkSluggerMotion_l6c6274*>(out);
    if (g_unk_7172708078.Find(*key)) {
        UnkSluggerMotionNode_l6c6274* node = *fn_71006c6c98(&g_unk_7172708078, g_unk_7172708078.IndexOf(*key));
        while (node && node->key != *key)
            node = node->next;
        *result = node->motion;
        return true;
    }
    void* animation = reinterpret_cast<UnkSluggerAI_l6c6274*>(self)->owner->field_0x220;
    if (!animation)
        return false;
    auto* timeline = static_cast<UnkTimeline*>(
        fn_7101176d34(static_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(*key)));
    if (!timeline)
        return false;
    UnkSluggerMotion_l6c6274 motion;
    fn_71007142e8(reinterpret_cast<UnkStruct_71007142e8*>(&motion));
    {
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    }
    *result = motion;
    fn_71006c6e74(&g_unk_7172708078, key, &motion);
    return true;
}
