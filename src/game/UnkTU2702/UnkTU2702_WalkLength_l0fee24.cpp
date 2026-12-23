// Unit 2702: the length of the walk animation's forward motion in a direction, cached per direction in the
// component's map at +0x144b8; -1 for any animation other than "walk". Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMap_b218.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_7101176ea8;

u64 fn_71002a6bdc(u32 value);

// One cached length: in its bucket's chain (+0x18) and in the map's insertion list (+0x8, +0x10).
struct UnkLengthNode_l0fee24 {
    u32 key;
    f32 value;
    UnkLengthNode_l0fee24* next;
    UnkLengthNode_l0fee24* prev;
    UnkLengthNode_l0fee24* chain;
};

typedef UnkMap_b218<UnkLengthNode_l0fee24> UnkLengthMap_l0fee24;

struct UnkTU2702AI_l0fee24 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x144b8 - 0x38];
    UnkLengthMap_l0fee24 walk_lengths;
};

// The head of the key's bucket chain; null while the map has no buckets.
inline UnkLengthNode_l0fee24** Bucket(const UnkLengthMap_l0fee24& map, u32 key) {
    UnkLengthNode_l0fee24** bucket = nullptr;
    if (map.bucket_count != 0) {
        const u32 index = key % map.bucket_capacity;
        bucket = &map.buckets[index];
    }
    return bucket;
}

static inline bool Contains(const UnkLengthMap_l0fee24& map, u32 key) {
    UnkLengthNode_l0fee24** bucket = Bucket(map, key);
    if (!bucket)
        return false;
    for (UnkLengthNode_l0fee24* node = *bucket; node; node = node->chain) {
        if (node->key == key)
            return true;
    }
    return false;
}

static inline f32 At(const UnkLengthMap_l0fee24& map, u32 key) {
    UnkLengthNode_l0fee24* node = *Bucket(map, key);
    while (node->key != key)
        node = node->chain;
    return node->value;
}

static inline void Insert(UnkLengthMap_l0fee24& map, u32 key, const f32& value) {
    UnkLengthNode_l0fee24** bucket = nullptr;
    if (map.bucket_count != 0) {
        const u32 index = key % map.bucket_capacity;
        bucket = &map.buckets[index];
    }
    UnkLengthNode_l0fee24* first = *bucket;
    auto* node = static_cast<UnkLengthNode_l0fee24*>(map.allocator->Allocate(sizeof(UnkLengthNode_l0fee24), 8, map.flags));
    if (node) {
        node->key = key;
        node->value = value;
        node->chain = nullptr;
        node->prev = nullptr;
        node->next = nullptr;
    }
    node->chain = first;
    *bucket = node;
    if (!map.head) {
        map.head = node;
    } else if (map.tail) {
        node->prev = map.tail;
        map.tail->next = node;
    }
    map.tail = node;
    ++map.count;
}

f32 fn_71010fee24(UnkTU2702AI_l0fee24* self, const CStrId& anim, u32 dir) {
    CStrId walk = GameManagerIdTable().field_0x24f0;
    f32 length = -1.0f;
    if (anim == walk) {
        UnkLengthMap_l0fee24& lengths = self->walk_lengths;
        if (Contains(lengths, dir)) {
            length = At(lengths, dir);
        } else if (UnkStruct_7101176ea8* actions = static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220)) {
            UnkTimeline* timeline =
                static_cast<UnkTimeline*>(fn_7101176e0c(actions, walk.data->Key(), fn_71002a6bdc(dir)));
            if (timeline) {
                UnkStruct_71007142e8 motion;
                fn_71007142e8(&motion);
                UnkMotionTracks* tracks = timeline->tracks;
                UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
                fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
                length = fabsf(motion.xform.m[2][3]);
                Insert(lengths, dir, length);
            }
        }
    }
    return length;
}
