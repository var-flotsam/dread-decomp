// build-flags: debug-info
// Dropped-item manager's unit (2562): puts a drop in the first free slot (its pickup, its billboards with
// random colours, where it moves), then adds it to the running group of its item.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <stdlib.h>

#include <new>

#include "base/color/CColor4F.h"
#include "base/core/CAssetLink.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CDropLayout.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CPickable.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkActor.h"
#include "game/UnkDropSpawn_l7c02dc.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkEntry_le2fa5c.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1160.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2561.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU272.h"
#include "game/UnkTU32.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::color::CColor4F;
using base::core::CAssetLink;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPickableKey;
struct UnkPickablePos;
struct UnkPickableTarget;
struct UnkPickable_lf05ce0;
struct UnkPickable_ovb0083;
struct UnkBillboard_b44a3;

void fn_7100f05ce0(UnkPickable_lf05ce0* self, const UnkPickableKey* key, const UnkPickablePos* pos,
                   UnkPickableTarget* target, u8 flag_a9, bool flag_aa, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_7100f05a5c(UnkPickable_ovb0083* self, UnkWeakTarget* owner, const CStrId& name);
char* fn_7100f05f5c(char* p0, u32 p1);
char* fn_7100f05f90(char* p0, char* p1);
char* fn_7100f0623c(char* p0, f32 f0);
char* fn_7100f0626c(char* p0, char* p1);
void fn_7100e2fa5c(UnkEntryArray_le2fa5c* self, u32 capacity);
void fn_7100e2fba4(UnkBillboard_b44a3* self, const UnkBillboard_b44a3* other);

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164be20;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727c1378;

struct UnkTransition;
struct UnkTransitionTarget;
void* fn_7100e1cc70(void* self_, u64* outer);

struct UnkDroppedBillboardPool {
    u32 field_0x0;
    u32 count;
    UnkUnit2560Element* items;

    // The first billboard not in use (null when all are).
    inline UnkUnit2560Element* FirstFree() {
        UnkUnit2560Element* found = nullptr;
        for (u64 i = 0; i < count; ++i) {
            found = &items[i];
            if (!fn_7100744e1c(found))
                break;
            if (i == count - 1)
                return nullptr;
        }
        return found;
    }
};

struct UnkEffectList {
    u8 pad_0x0[8];
    u32 count;
};

struct UnkTransitionList {
    u8 pad_0x0[0x18];
    u32 count;
};

static inline void* BillboardManager() {
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return manager;
}

static inline u32 RandomBelow(u32 count) {
    return count ? (rand() & 0x7fff) % count : 0;
}

UnkUnit2560Element* fn_7100e2e588(void* self, UnkDroppedBillboardPool* pool, base::global::CStrId* name,
                                   UnkDropTableEntry desc, const f32* pos, u8 flag) {
    UnkUnit2560Element* billboard = pool->FirstFree();
    if (!billboard || fn_7100744e1c(billboard))
        return nullptr;

    fn_7100744d90(billboard);
    billboard->field_0xd8 = 1;
    fn_710074566c(billboard, pos);
    fn_71007456fc(billboard, flag);

    {
        void* manager = BillboardManager();
        u64 nameKey = name->data->string.key;
        u64 effectKey = desc.id.data->string.key;
        void* found = fn_7100e1cb50(manager, &nameKey, &effectKey);
        if (found) {
            UnkEffectList* effects = static_cast<UnkEffectList*>(found);
            fn_7100745440(billboard, effects, RandomBelow(effects->count));
        }
    }

    if (!(desc.field_0x8 == g_unk_71727c1088[0])) {
        void* manager = BillboardManager();
        u64 transitionKey = desc.field_0x8.data->string.key;
        void* found = fn_7100e1cc70(manager, &transitionKey);
        if (found) {
            UnkTransitionList* transitions = static_cast<UnkTransitionList*>(found);
            s32 frames = desc.field_0x3c;
            if (frames < 0)
                frames = RandomBelow(transitions->count);
            fn_7100745994(reinterpret_cast<UnkTransition*>(billboard->transition),
                          reinterpret_cast<UnkTransitionTarget*>(transitions), frames, 0, desc.field_0x34);
        }
    }

    billboard->placed = true;
    return billboard;
}

// One slot of the manager: a pickable, its motion and the item it stands for.
struct UnkDropSlot_le2dad4 {
    u8 pad_0x0[0x4c];
    f32 timeAlive;           // 0x4c
    f32 timeToBlink;         // 0x50
    f32 maxTimeAlive;        // 0x54
    void* movement;          // 0x58
    u8 pad_0x60[0x75 - 0x60];
    bool active;             // 0x75
    u8 pad_0x76[0x88 - 0x76];
    CVector3D velocity;      // 0x88
    bool field_0x94;
    f32 sqrAttractionDistance;  // 0x98
    bool field_0x9c;
    u8 pad_0x9d[0xa8 - 0x9d];
    bool field_0xa8;
    u8 pad_0xa9[0xe8 - 0xa9];
    u64 itemKey;             // 0xe8
};
static_assert(sizeof(UnkDropSlot_le2dad4) == 0xf0, "layout");

// An asset link that starts empty and is released out of line.
struct UnkGroupLink_le2dad4 {
    alignas(CAssetLink) u8 storage[sizeof(CAssetLink)];

    UnkGroupLink_le2dad4() { new (storage) CAssetLink(); }
    ~UnkGroupLink_le2dad4() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(storage)); }
    void Take(CAssetLink* link) { fn_7100027118(reinterpret_cast<CAssetLink*>(storage), link); }
};

// The drops of one item: the sum of their positions, their count and the effects by the group's size.
struct UnkDropGroup_le2dad4 {
    f32 sum[3];
    u32 count;
    u32 smallMaxSize;   // 0x10
    u32 mediumMaxSize;  // 0x14
    u64 field_0x18;
    s32 field_0x20;
    s32 field_0x24;
    bool changed;       // 0x28
    UnkGroupLink_le2dad4 links[3];  // 0x30

    UnkDropGroup_le2dad4()
        : sum{0.0f, 0.0f, 0.0f}, count(0), smallMaxSize(0), mediumMaxSize(0), field_0x18(0), field_0x20(-1),
          field_0x24(-1), changed(false) {}

    // Each setter marks the group as changed.
    void SetLink(u32 index, CAssetLink* link) {
        links[index].Take(link);
        changed = true;
    }
    void SetSmallMaxSize(u32 size) {
        smallMaxSize = size;
        changed = true;
    }
    void SetMediumMaxSize(u32 size) {
        mediumMaxSize = size;
        changed = true;
    }

    void Add(const CVector3D& pos) {
        sum[0] += pos.x;
        sum[1] += pos.y;
        sum[2] += pos.z;
        ++count;
        changed = true;
    }
};
static_assert(sizeof(UnkDropGroup_le2dad4) == 0x78, "layout");

struct UnkDropGroups_le2dad4 {
    UnkDropGroup_le2dad4* values;
    u64* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkDropGroup_le2dad4* End() { return &values[count]; }

    UnkDropGroup_le2dad4* Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }

    UnkDropGroup_le2dad4* Insert(const u64& key, const UnkDropGroup_le2dad4& value) {
        if (count == capacity)
            fn_7100e2fa5c(reinterpret_cast<UnkEntryArray_le2fa5c*>(this), step + count);
        new (&keys[count]) u64(key);
        fn_7100e2fba4(reinterpret_cast<UnkBillboard_b44a3*>(&values[count]),
                      reinterpret_cast<const UnkBillboard_b44a3*>(&value));
        ++count;
        UnkDropGroup_le2dad4* end = &values[count];
        return count ? end - 1 : values;
    }
};

struct UnkDropManager_le2dad4 {
    u8 pad_0x0[8];
    UnkDropSlot_le2dad4 slots[128];  // 0x8
    u8 pad_0x7808[0xa0c8 - 0x7808];
    UnkDropGroups_le2dad4 groups;    // 0xa0c8

    bool IsActive(u32 index) const { return slots[index].active; }
    UnkDropSlot_le2dad4* Slot(u32 index) { return &slots[index]; }

    void SetVelocity(u32 index, const CVector3D& velocity) { slots[index].velocity = velocity; }
    void SetField94(u32 index, bool flag) { slots[index].field_0x94 = flag; }
    void SetFieldA8(u32 index, bool flag) { slots[index].field_0xa8 = flag; }
    void SetSqrAttractionDistance(u32 index, f32 distance) { slots[index].sqrAttractionDistance = distance; }
    void SetField9c(u32 index, bool flag) { slots[index].field_0x9c = flag; }
    void SetItemKey(u32 index, u64 key) { slots[index].itemKey = key; }

    // How many slots are running towards their end.
    u32 CountExpiring() const {
        u32 expiring = 0;
        u64 i = 0;
        while (i < 128) {
            const UnkDropSlot_le2dad4& slot = slots[i++];
            if (slot.active && slot.timeAlive < slot.maxTimeAlive)
                ++expiring;
        }
        return expiring;
    }

    // Of those, the one that has lived longest.
    UnkDropSlot_le2dad4* Oldest() {
        UnkDropSlot_le2dad4* oldest = nullptr;
        f32 longest = -1.0f;
        u64 i = 0;
        while (i < 128) {
            UnkDropSlot_le2dad4& slot = slots[i++];
            if (slot.active && slot.timeAlive < slot.maxTimeAlive && longest < slot.timeAlive) {
                longest = slot.timeAlive;
                oldest = &slot;
            }
        }
        return oldest;
    }
};
static_assert(__builtin_offsetof(UnkDropManager_le2dad4, groups) == 0xa0c8, "layout");

// What a drop shows itself with: the pool of its billboards and the effect that lights them.
struct UnkDropBillboards_le2dad4 {
    u8 pad_0x0[0x10];
    u8* effect;  // 0x10
    u8 pad_0x18[8];
    bool shown;  // 0x20
};

struct UnkDropBillboard_le2dad4 {
    u8 pad_0x0[0x108];
    CColor4F color;       // 0x108
    CColor4F startColor;  // 0x118
    u8 pad_0x128[4];
    f32 field_0x12c;
};

static inline UnkDropBillboards_le2dad4* FindBillboards(const u32& id) {
    return reinterpret_cast<UnkDropBillboards_le2dad4*>(fn_7100e1caf0(BillboardManager(), id));
}

static inline f32 Random01() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomBetween(f32 low, f32 high) {
    return (high - low) * Random01() + low;
}

// A colour's component: random up to `range` when there is one, never negative.
static inline f32 PickComponent(f32 value, f32 range) {
    if (!(range <= 0.0f))
        value = RandomBetween(0.0f, range);
    return value <= 0.0f ? 0.0f : value;
}

static inline void PickColor(CColor4F& color, const UnkDropTableEntry& entry) {
    color.r = PickComponent(entry.color.r, entry.field_0x20.r);
    color.g = PickComponent(entry.color.g, entry.field_0x20.g);
    color.b = PickComponent(entry.color.b, entry.field_0x20.b);
    color.a = PickComponent(entry.color.a, entry.field_0x20.a);
}

// Moves the slot to where the player is, or to its model's own spot when the model has it.
static inline void MoveToPlayer(UnkDropSlot_le2dad4* slot) {
    Vector3 target(0.0f, 0.0f, 0.0f);
    if (UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))) {
        target = Vector3(player->field_0x44, player->field_0x54, player->field_0x64);
        if (void* model = player->field_0x228)
            fn_710117364c(model, &g_unk_710164be20, reinterpret_cast<UnkGrappleAnswer_b50*>(&target));
    }
    fn_7100f06034(reinterpret_cast<UnkPickable*>(slot), &target.x);
}

// The frame a billboard starts at: any of 255 when the entry asks for a random one.
static inline u8 PickFrame(const UnkDropTableEntry& entry) {
    return entry.field_0x40 ? (u32)(rand() & 0x7fff) % 255 : 0;
}

// Sets the slot's pickup up; the owner with its callback and the direction are handed on by value.
static inline void InitPickable(UnkDropSlot_le2dad4* slot, UnkDropOwner_7c02dc owner, Vector3 direction, void* target,
                                u8 mode, bool flag, f32 a, f32 b, f32 c, f32 d, f32 amount) {
    fn_7100f05ce0(reinterpret_cast<UnkPickable_lf05ce0*>(slot), reinterpret_cast<const UnkPickableKey*>(&owner),
                  reinterpret_cast<const UnkPickablePos*>(&direction), static_cast<UnkPickableTarget*>(target), mode,
                  flag, a, b, c, d, amount);
}

// `v` scaled by `s`.
static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    CVector3D result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    return result;
}

void fn_7100e2dad4(void* manager, CStrId* item, Vector3* pos, void* d, UnkDropOwner_7c02dc owner, f32 g, f32 h,
                   f32 field_0x490, f32 field_0x494, f32 amount, f32 field_0x48c, UnkDropTable* table, void* linked,
                   const void* velocity, bool a, bool b, bool e, u8 mode, bool field_0x4e8, u32 field_0x498, void* i,
                   const CStrId* j, bool f, CAssetLink* link0, CAssetLink* link1, CAssetLink* link2) {
    UnkDropManager_le2dad4* self = static_cast<UnkDropManager_le2dad4*>(manager);
    u32 index = 0;
    while (self->IsActive(index)) {
        if (++index == 128)
            return;
    }

    UnkDropSlot_le2dad4* slot = self->Slot(index);
    char* pickable = reinterpret_cast<char*>(slot);
    const Vector3* direction = static_cast<const Vector3*>(d);
    CVector3D start = *reinterpret_cast<const CVector3D*>(pos) +
                      Scaled(Scaled(*reinterpret_cast<const CVector3D*>(direction), g), 0.1f);
    start.z += 1.0f;
    InitPickable(slot, owner, *direction, linked, mode, field_0x4e8, g * 0.9f, h, field_0x490, field_0x494, amount);

    if (table->count) {
        u64 n = 0;
        do {
            const UnkDropTableEntry& entry = table->entries[n];
            UnkDropBillboards_le2dad4* billboards = FindBillboards(entry.field_0x38);
            if (!billboards)
                continue;
            if (billboards->effect)
                fn_71001f3224(billboards->effect + 0x18, true);
            billboards->shown = true;

            UnkDropBillboard_le2dad4* billboard = reinterpret_cast<UnkDropBillboard_le2dad4*>(
                fn_7100e2e588(self, reinterpret_cast<UnkDroppedBillboardPool*>(billboards), item, entry,
                              &start.x, PickFrame(entry)));
            if (!billboard)
                continue;
            CColor4F color(1.0f, 1.0f, 1.0f, 1.0f);
            PickColor(color, entry);
            billboard->color = color;
            billboard->startColor = color;
            billboard->field_0x12c = 0.0f;
            fn_7100f05f90(pickable, reinterpret_cast<char*>(billboard));
        } while (++n < table->count);
    }

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (f && player) {
        MoveToPlayer(slot);
        self->SetField94(index, true);
        self->SetFieldA8(index, true);
        self->SetVelocity(index, CVector3D{0.0f, 0.0f, 0.0f});
        self->SetSqrAttractionDistance(index, FLT_MAX);
        fn_7100f05a5c(reinterpret_cast<UnkPickable_ovb0083*>(slot), reinterpret_cast<UnkWeakTarget*>(player),
                      CStrId("", true));
    } else {
        fn_7100f06034(reinterpret_cast<UnkPickable*>(slot), &start.x);
        self->SetVelocity(index, *static_cast<const CVector3D*>(velocity));
        self->SetField94(index, a);
        self->SetSqrAttractionDistance(index, field_0x48c);
        self->SetFieldA8(index, b);
        fn_7100f05a5c(reinterpret_cast<UnkPickable_ovb0083*>(slot), static_cast<UnkWeakTarget*>(i), *j);
    }
    self->SetField9c(index, e);
    fn_7100f05f5c(pickable, true);
    fn_7100f05fb4(reinterpret_cast<UnkDropSlot_ovb0208*>(slot), true);
    fn_7100f0623c(pickable, 1.0f / 3.0f);

    u64 key = item->data->string.key;
    if (field_0x498 == 1) {
        void* billboards = BillboardManager();
        u64 defaultKey = g_unk_71727c1378.data->string.key;
        fn_7100f0626c(pickable, static_cast<char*>(fn_7100e1cb50(billboards, &key, &defaultKey)));
    }

    // Too many at once: the oldest starts to blink.
    if (self->CountExpiring() > 96) {
        if (UnkDropSlot_le2dad4* oldest = self->Oldest()) {
            f32 time = oldest->maxTimeAlive;
            if (!oldest->movement) {
                const f32 blinking = oldest->timeToBlink - g_tunable_droppable_billboard.fBlinkPeriod * 2.0f;
                time = time > blinking ? time : blinking;
            }
            oldest->timeAlive = time;
        }
    }

    self->SetItemKey(index, key);
    UnkDropGroup_le2dad4* group = self->groups.Find(key);
    if (group == self->groups.End()) {
        UnkDropGroup_le2dad4 added;
        added.SetLink(0, link0);
        added.SetLink(1, link1);
        added.SetLink(2, link2);
        added.SetSmallMaxSize(g_tunable_droppable_billboard.uMiniXSmallGroupMaxSize);
        added.SetMediumMaxSize(g_tunable_droppable_billboard.uMiniXMediumGroupMaxSize);
        group = self->groups.Insert(key, added);
    }
    if (group != self->groups.End())
        group->Add(start);
}
