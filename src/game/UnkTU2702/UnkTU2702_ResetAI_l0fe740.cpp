// Unit 2702 (hint CAIComponent): resets the AI after the base step: clears its flags, timers, path state, node
// pool and string-id lists, takes the owner's position as home, measures the walk in four directions, listens to
// the owner's animation component, resets every part and then runs vf_0x718.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/FixedVector.h"
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMap_b218.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU365.h"
#include "game/UnkTimeline.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::FixedVector;
using base::global::CStrId;

struct UnkScenarioIdList_ovb0097;
struct UnkStruct_7101176ea8;
void fn_71004db7f8();

// Past the last element.
template <class T, u32 N>
inline T* End(FixedVector<T, N>& vector) {
    return vector.items() + vector.count;
}

// A 4-byte element whose out-of-line destructor is empty.
struct UnkStateKey_l0fe740 {
    u32 value;
    ~UnkStateKey_l0fe740() { fn_71002874dc(this); }
};

// The target state at +0x68 (the object fn_7100119f98 enables, game/UnkTU108.h).
struct UnkTargetState_l0fe740 {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    u8 pad_0xc[0x1c];
    u32 field_0x28;
    bool enabled;  // 0x2c
    bool field_0x2d;
    u8 pad_0x2e[0x22];
    u32 field_0x50;
    u8 pad_0x54[0x1c];
    UnkStateKey_l0fe740* keys;  // 0x70
    u32 key_count;              // 0x78
    u8 pad_0x7c[0x1c];
    u32 field_0x98;

    void Reset() {
        field_0x8 = 0;
        field_0x28 = 0;
        enabled = false;
        field_0x2d = true;
        field_0x50 = 0;
        for (u64 i = 0; i < key_count; ++i)
            keys[i].~UnkStateKey_l0fe740();
        key_count = 0;
        field_0x98 = 0;
        fn_7100119f98(reinterpret_cast<UnkTileOutline*>(this), false);
    }
};
static_assert(sizeof(UnkTargetState_l0fe740) == 0xa0, "layout");

using UnkIdGroup_l0fe740 = FixedVector<CStrId, 8>;

struct UnkResettablePart_l0fe740 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Reset();  // 0x20
};

// Up to 25 parts in place, their count first.
struct UnkPartList_l0fe740 {
    struct Storage {
        u8 bytes[25 * sizeof(UnkResettablePart_l0fe740*)];
    };
    u32 count;
    Storage storage;

    UnkResettablePart_l0fe740** begin() { return reinterpret_cast<UnkResettablePart_l0fe740**>(&storage); }
    UnkResettablePart_l0fe740** end() { return begin() + count; }
};

struct UnkPoolNode_l0fe740 {
    u8 pad_0x0[0x18];
    UnkPoolNode_l0fe740* next;  // 0x18
};

struct UnkNodeAllocator_l0fe740;
struct UnkNodeAllocatorVtable_l0fe740 {
    void* unk_0x0[9];
    void (*free)(UnkNodeAllocator_l0fe740* self, UnkPoolNode_l0fe740* node);  // 0x48
};
struct UnkNodeAllocator_l0fe740 {
    UnkNodeAllocatorVtable_l0fe740* vtable;
};

// The registration with the owner's animation component: the callback and its context, and the component's weak
// handle.
struct UnkAnimationLink_l0fe740 {
    u8 pad_0x0[0x8];
    void* context;         // 0x8
    void (*callback)();    // 0x10
    UnkWeakRef component;  // 0x18

    void SetCallback(void* object, void (*function)()) {
        context = object;
        callback = function;
    }

    void Disconnect() {
        if (WeakHandle* handle = component.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&component.handle);
        }
    }

    void Connect(UnkWeakTarget* target) {
        fn_7100316018(target, &component);
        fn_710117b3e8(component.handle ? component.handle->target : nullptr, this);
    }
};

// A run of N values that start at zero.
template <u32 N>
struct UnkValues_l0fe740 {
    u32 values[N];
};

struct UnkResetAIDef_l0fe740 {
    u8 pad_0x0[0x41a];
    bool measures_walk;  // 0x41a
    u8 pad_0x41b[0xc9];
    bool listens_to_animation;  // 0x4e4
};

struct UnkResetAI_l0fe740;
struct UnkResetAIVtable_l0fe740 {
    void* unk_0x0[0x33];
    bool (*vf_0x198)(UnkResetAI_l0fe740* self);
    void* unk_0x1a0[0xaf];
    void (*vf_0x718)(UnkResetAI_l0fe740* self);
};
static_assert(__builtin_offsetof(UnkResetAIVtable_l0fe740, vf_0x718) == 0x718, "layout");

// One cached length: in its bucket's chain (+0x18) and in the map's insertion list (+0x8, +0x10).
struct UnkLengthNode_l0fe740 {
    u32 key;
    f32 value;
    UnkLengthNode_l0fe740* next;
    UnkLengthNode_l0fe740* prev;
    UnkLengthNode_l0fe740* chain;

    UnkLengthNode_l0fe740(u32 key, f32 value) : key(key), value(value), next(nullptr), prev(nullptr), chain(nullptr) {}
};

typedef UnkMap_b218<UnkLengthNode_l0fe740> UnkLengthMap_l0fe740;

struct UnkResetAI_l0fe740 {
    UnkResetAIVtable_l0fe740* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x7];
    bool field_0x3f;
    u64 field_0x40;
    bool field_0x48;
    u8 pad_0x49[0x3];
    s32 field_0x4c;
    u8 pad_0x50[0x8];
    u64 field_0x58;
    u8 pad_0x60[0x8];
    UnkTargetState_l0fe740 target_state;  // 0x68
    u8 pad_0x108[0x1000];
    u64 field_0x1108;
    u32 field_0x1110;
    u32 field_0x1114;
    bool field_0x1118;
    u8 pad_0x1119[0x3];
    u32 field_0x111c;
    u32 field_0x1120;
    f32 field_0x1124;
    f32 field_0x1128;
    f32 field_0x112c;
    f32 field_0x1130;
    f32 field_0x1134;
    f32 field_0x1138;
    f32 field_0x113c;
    u32 field_0x1140;
    u8 pad_0x1144[0x4];
    u64 field_0x1148;
    bool field_0x1150;
    u8 pad_0x1151[0x3];
    u32 field_0x1154;
    bool field_0x1158;
    u8 pad_0x1159[0x17];
    u32 node_count;  // 0x1170
    u8 pad_0x1174[0x4];
    UnkPoolNode_l0fe740* nodes;      // 0x1178
    UnkPoolNode_l0fe740* last_node;  // 0x1180
    u8 pad_0x1188[0x8];
    UnkNodeAllocator_l0fe740* node_allocator;  // 0x1190
    u8 pad_0x1198[0x48];
    bool field_0x11e0;
    u8 pad_0x11e1[0x40];
    bool field_0x1221;
    u8 pad_0x1222[0x2];
    u8 scenario_ids[0x24];  // 0x1224
    bool field_0x1248;
    u8 pad_0x1249[0x3];
    u32 field_0x124c;
    u32 field_0x1250;
    base::math::Vector3 home;  // 0x1254
    u8 blackboard[0x8];        // 0x1260
    u8 pad_0x1268[0x16c];
    f32 field_0x13d4;
    f32 field_0x13d8;
    f32 field_0x13dc;
    FixedVector<UnkIdGroup_l0fe740, 3> id_groups;  // 0x13e0
    FixedVector<CStrId, 8> ids;                    // 0x14b0
    u32 field_0x14f4;
    u32 field_0x14f8;
    u8 pad_0x14fc[0x1c];
    u32 field_0x1518;
    u8 pad_0x151c[0x94];
    UnkRefObject* field_0x15b0;
    u8 pad_0x15b8[0x18];
    bool field_0x15d0;
    bool field_0x15d1;
    u8 pad_0x15d2[0x2];
    u32 field_0x15d4;
    bool field_0x15d8;
    u8 pad_0x15d9[0x3];
    u32 field_0x15dc[3];
    u8 pad_0x15e8[0x28];
    UnkResetAIDef_l0fe740* def;  // 0x1610
    UnkPartList_l0fe740 parts;   // 0x1618
    bool field_0x16e4;
    bool field_0x16e5;
    bool field_0x16e6;
    u8 pad_0x16e7[0x9];
    u32 field_0x16f0;
    u8 pad_0x16f4[0x1c];
    u32 field_0x1710;
    bool field_0x1714;
    bool field_0x1715;
    u8 pad_0x1716[0x6a];
    CStrId field_0x1780;
    u32 field_0x1788;
    u8 pad_0x178c[0x1];
    bool field_0x178d;
    u8 pad_0x178e[0x2];
    u32 field_0x1790;
    bool field_0x1794;
    u8 pad_0x1795[0x3];
    f32 field_0x1798;
    bool field_0x179c;
    bool field_0x179d;
    u8 pad_0x179e[0x2];
    bool field_0x17a0;
    u8 pad_0x17a1[0x12cf7];
    UnkAnimationLink_l0fe740 animation_link;  // 0x14498
    UnkLengthMap_l0fe740 walk_lengths;        // 0x144b8
    f32 field_0x14500[2];
    u8 pad_0x14508[0x14];
    f32 field_0x1451c;
    u8 pad_0x14520[0x114];
    UnkValues_l0fe740<9> field_0x14634;
    UnkValues_l0fe740<4> field_0x14658;
    u32 field_0x14668;
};
static_assert(__builtin_offsetof(UnkResetAI_l0fe740, field_0x1108) == 0x1108, "layout");
static_assert(__builtin_offsetof(UnkResetAI_l0fe740, id_groups) == 0x13e0, "layout");
static_assert(__builtin_offsetof(UnkResetAI_l0fe740, def) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkResetAI_l0fe740, field_0x1780) == 0x1780, "layout");
static_assert(__builtin_offsetof(UnkResetAI_l0fe740, animation_link) == 0x14498, "layout");
static_assert(__builtin_offsetof(UnkResetAI_l0fe740, field_0x14668) == 0x14668, "layout");

f32 fn_71010fee24(UnkResetAI_l0fe740* self, const CStrId& anim, u32 dir);

void fn_71010fe740(UnkResetAI_l0fe740* self) {
    fn_71010c4228(reinterpret_cast<UnkParent*>(self));
    self->field_0x178d = false;
    self->field_0x1794 = false;
    self->field_0x1798 = -1.0f;
    self->field_0x4c = -1;
    self->field_0x1790 = 0;
    self->field_0x3f = false;
    self->field_0x58 = 0;
    self->field_0x1110 = 0;
    self->field_0x1250 = 0;
    self->field_0x40 = 0;
    self->field_0x48 = false;
    for (UnkPoolNode_l0fe740* node = self->nodes; node;) {
        UnkPoolNode_l0fe740* next = node->next;
        self->node_allocator->vtable->free(self->node_allocator, node);
        node = next;
    }
    self->node_count = 0;
    self->nodes = nullptr;
    self->last_node = nullptr;
    fn_7101047ea8(self->blackboard);
    self->field_0x1140 = 0;
    self->field_0x111c = 0;
    self->field_0x1120 = 0;
    self->field_0x1118 = true;
    self->field_0x1148 = 0;
    self->field_0x1150 = false;
    self->field_0x1154 = 0;
    self->field_0x1158 = false;
    for (UnkIdGroup_l0fe740* group = self->id_groups.items(); group != End(self->id_groups); ++group)
        group->Clear();
    self->id_groups.Clear();
    self->ids.Clear();
    if (self->def)
        self->field_0x11e0 = self->vtable->vf_0x198(self);

    UnkActor* owner = self->owner;
    self->home = base::math::Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    self->field_0x13d4 = -1.0f;
    self->field_0x13d8 = -1.0f;
    self->field_0x13dc = -1.0f;
    self->target_state.Reset();
    self->field_0x1108 = 0;
    self->field_0x1124 = -1.0f;
    self->field_0x1128 = -1.0f;
    self->field_0x112c = -1.0f;
    self->field_0x1130 = -1.0f;
    self->field_0x1134 = -1.0f;
    self->field_0x1138 = -1.0f;
    self->field_0x113c = -1.0f;
    self->field_0x16e4 = false;
    self->field_0x16e5 = false;
    self->field_0x16e6 = false;
    self->field_0x16f0 = 0;
    self->field_0x1710 = 0;
    self->field_0x1714 = false;
    self->field_0x1715 = true;
    self->field_0x1780 = g_empty_str_id;
    self->field_0x1788 = 0;
    self->field_0x1518 = 0;
    self->field_0x179c = false;
    self->field_0x179d = false;
    self->field_0x17a0 = false;
    self->field_0x1221 = false;
    fn_71007e572c(reinterpret_cast<UnkScenarioIdList_ovb0097*>(self->scenario_ids), 0);
    self->field_0x1248 = false;
    self->field_0x124c = 0;
    self->field_0x14f4 = 0;
    self->field_0x14f8 = 0;
    self->field_0x1114 = 0;
    self->field_0x14500[0] = 0.0f;
    self->field_0x14500[1] = -1.0f;
    self->field_0x1451c = -1.0f;
    ResetRef(&self->field_0x15b0);
    self->field_0x15d0 = false;
    self->field_0x15d1 = false;
    self->field_0x15d4 = 5;
    self->field_0x15d8 = false;
    self->field_0x15dc[0] = 0;
    self->field_0x15dc[1] = 0;
    self->field_0x15dc[2] = 0;
    self->field_0x14634 = UnkValues_l0fe740<9>();
    self->field_0x14658 = UnkValues_l0fe740<4>();
    self->field_0x14668 = 0;

    const UnkResetAIDef_l0fe740* def = self->def;
    const bool measures_walk = def->measures_walk && self->owner->field_0x220;
    if (measures_walk) {
        const CStrId walk = GameManagerIdTable().field_0x24f0;
        fn_71010fee24(self, walk, 0);
        fn_71010fee24(self, walk, 6);
        fn_71010fee24(self, walk, 11);
        fn_71010fee24(self, walk, 12);
    }
    if (measures_walk || def->listens_to_animation) {
        self->animation_link.SetCallback(self, fn_71004db7f8);
        auto* component = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
        self->animation_link.Disconnect();
        if (component)
            self->animation_link.Connect(component);
    }

    for (UnkResettablePart_l0fe740** part = self->parts.begin(); part != self->parts.end(); ++part)
        (*part)->Reset();
    self->vtable->vf_0x718(self);
}

inline UnkLengthNode_l0fe740** Bucket(const UnkLengthMap_l0fe740& map, u32 key) {
    UnkLengthNode_l0fe740** bucket = nullptr;
    if (map.bucket_count != 0) {
        const u32 index = key % map.bucket_capacity;
        bucket = &map.buckets[index];
    }
    return bucket;
}

inline bool Contains(const UnkLengthMap_l0fe740& map, u32 key) {
    UnkLengthNode_l0fe740** bucket = Bucket(map, key);
    if (!bucket)
        return false;
    for (UnkLengthNode_l0fe740* node = *bucket; node; node = node->chain) {
        if (node->key == key)
            return true;
    }
    return false;
}

inline f32 At(const UnkLengthMap_l0fe740& map, u32 key) {
    UnkLengthNode_l0fe740* node = *Bucket(map, key);
    while (node->key != key)
        node = node->chain;
    return node->value;
}

static inline void Insert(UnkLengthMap_l0fe740& map, u32 key, f32 value) {
    UnkLengthNode_l0fe740** bucket = nullptr;
    if (map.bucket_count != 0) {
        const u32 index = key % map.bucket_capacity;
        bucket = &map.buckets[index];
    }
    UnkLengthNode_l0fe740* first = *bucket;
    auto* node = static_cast<UnkLengthNode_l0fe740*>(
        map.allocator->Allocate(sizeof(UnkLengthNode_l0fe740), 8, map.flags));
    if (node)
        new (node) UnkLengthNode_l0fe740(key, value);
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

// The length of the walk animation's forward motion in a direction, cached per direction; -1 for any animation
// other than "walk".
f32 fn_71010fee24(UnkResetAI_l0fe740* self, const CStrId& anim, u32 dir) {
    CStrId walk = GameManagerIdTable().field_0x24f0;
    f32 length = -1.0f;
    if (anim == walk) {
        UnkLengthMap_l0fe740& lengths = self->walk_lengths;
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
