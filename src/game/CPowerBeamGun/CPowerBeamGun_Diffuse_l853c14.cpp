// CPowerBeamGun's unit (tools/tu_map.py unit 1312): the diffusion beam's impact. After the shot's sound
// (fn_7100836340), a shot with the diffusion flag damages every actor within fDiffusionRadius of the impact, one
// entry per actor name, and breaks the tiles there that the beam can break.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CPowerBeamGun/CTunablePowerBeam.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

extern CPowerBeamGun::CTunablePowerBeam g_tunable_power_beam;
extern void* g_unk_7101a78f90[];  // the nearest-targets query's vtable

struct UnkGunSoundOwner_A5_b66;
struct UnkGunSoundParams_A5_b66;
void fn_7100836340(UnkGunSoundOwner_A5_b66* self, u32 flags, void* sound, u32 mode, UnkGunSoundParams_A5_b66* params);

struct UnkTU2573Actor;
struct UnkTU2573Source;
struct UnkTU2573Owner;
bool fn_7100ecf1ec(UnkTU2573Owner* self, UnkTU2573Actor* actor, UnkTU2573Source* source);

struct UnkRefCounted_aaac80 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 ref_count;
};

struct UnkRef_aaac80 {
    UnkRefCounted_aaac80* ptr = nullptr;

    ~UnkRef_aaac80() {
        if (auto* held = ptr; held && --held->ref_count == 0)
            held->Delete();
    }
};

struct UnkQueryObj;

// A tile the tile query found.
struct UnkHit {
    UnkQueryObj* obj;
    UnkRef_aaac80 field_0x8;
    UnkRef_aaac80 field_0x10;
    s32 field_0x18 = -1;
    f32 field_0x1c[12] = {};
};

bool fn_7100ca257c(void* where, void* filter, bool each_contact, u32 max, UnkHit* hits, u32* count, f32 f);

// A vector copied a component at a time.
struct UnkVec3_l853c14 {
    f32 x;
    f32 y;
    f32 z;

    UnkVec3_l853c14& operator=(const UnkVec3_l853c14& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct UnkHitTarget_l853c14 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkHitHandle_l853c14 : UnkRefObject {
    UnkHitTarget_l853c14* target;  // 0x10
};

// A counted reference, dropped when destroyed.
template <class T>
struct UnkHitRef_l853c14 {
    T* ptr;

    ~UnkHitRef_l853c14() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// One overlap the collision query found.
struct UnkOverlap_l853c14 {
    UnkHitRef_l853c14<UnkHitHandle_l853c14> object;
    UnkHitRef_l853c14<UnkRefObject> field_0x8;
    s32 id;                      // 0x10
    UnkVec3_l853c14 point;       // 0x14
    UnkVec3_l853c14 field_0x20;
    UnkVec3_l853c14 normal;      // 0x2c
    f32 field_0x38;
    u32 flags;  // 0x3c
    u32 field_0x40;
};
static_assert(sizeof(UnkOverlap_l853c14) == 0x48, "overlap layout");

// A query that lists what it finds, up to 128 entries.
struct UnkOverlapQuery_l853c14 {
    void** vtable;
    base::UnkCountedArray<UnkOverlap_l853c14, 128> hits;  // 0x8

    UnkOverlapQuery_l853c14() : vtable(g_unk_7101a23c80 + 2) { hits.count = 0; }
    ~UnkOverlapQuery_l853c14() {
        vtable = g_unk_7101a23c80 + 2;
        for (u64 i = 0; i < hits.count; ++i)
            hits.begin()[i].~UnkOverlap_l853c14();
    }
};

// The one that keeps the entry nearest to a point for each owner (fn_7100855334).
struct UnkNearestQuery_l853c14 : UnkOverlapQuery_l853c14 {
    base::math::CVector3D point;  // 0x240c

    explicit UnkNearestQuery_l853c14(base::math::CVector3D at) {
        vtable = g_unk_7101a78f90 + 2;
        point = at;
    }
};
static_assert(__builtin_offsetof(UnkNearestQuery_l853c14, point) == 0x240c, "query layout");

struct UnkDamageRequest_l853c14 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x50];
    UnkHitTarget_l853c14* field_0x60;
    s32 field_0x68;
    UnkVec3_l853c14 position;    // 0x6c
    UnkVec3_l853c14 field_0x78;
    UnkVec3_l853c14 direction;   // 0x84
    f32 field_0x90;
    u32 field_0x94;
    UnkHitTarget_l853c14* field_0x98;
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x8];
    f32 field_0xc0;
    f32 field_0xc4;
    u8 pad_0xc8[0x38];

    UnkDamageRequest_l853c14() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l853c14() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkDamageRequest_l853c14) == 0x100, "request layout");

struct UnkLife_l853c14;
struct UnkLifeVtable_l853c14 {
    u8 pad_0x0[0x188];
    s32 (*take_damage)(UnkLife_l853c14* self, UnkDamageRequest_l853c14* request);  // 0x188
};
struct UnkLife_l853c14 {
    UnkLifeVtable_l853c14* vtable;
};

struct UnkHitActor_l853c14 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1b8 - 0x38];
    UnkLife_l853c14* life;  // 0x1b8
};

struct UnkCollision_l853c14 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkHitActor_l853c14* actor;  // 0x30
};

struct UnkPowerBeamGun_l853c14;
struct UnkPowerBeamGunVtable_l853c14 {
    u8 pad_0x0[0x180];
    f32 (*damage)(UnkPowerBeamGun_l853c14* self);             // 0x180
    f32 (*damage_multiplier)(UnkPowerBeamGun_l853c14* self);  // 0x188
    u8 pad_0x190[0x10];
    f32 (*vf_0x1a0)(UnkPowerBeamGun_l853c14* self);
    f32 (*vf_0x1a8)(UnkPowerBeamGun_l853c14* self);
};
struct UnkPowerBeamGun_l853c14 {
    UnkPowerBeamGunVtable_l853c14* vtable;
    u8 pad_0x8[0x10];
    UnkWeakTarget* owner;  // 0x18
    u8 pad_0x20[0x1880 - 0x20];
    bool field_0x1880;

    // Whether an actor the shot has already hit is damaged once more.
    bool HitsAgain(const UnkHitActor_l853c14* actor) const { return actor && field_0x1880; }
};

// The names of the actors already damaged.
struct UnkDamagedNames_l853c14 : base::global::CRntDictionary<CStrId, bool> {
    UnkDamagedNames_l853c14() : CRntDictionary(0xe) { ResizeBuckets(11); }
    ~UnkDamagedNames_l853c14() {
        Clear();
        buckets.Free();
    }

    // Adds a node at the front of its bucket and the end of the list.
    void Add(const CStrId& name, bool value) {
        TNode** bucket = Bucket(name);
        TNode* chain = *bucket;
        TNode* node = NewNode(name, value);
        node->bucket_next = chain;
        *bucket = node;
        if (!first) {
            first = node;
        } else if (last) {
            node->Prev() = last;
            last->Next() = node;
        }
        last = node;
        ++count;
    }

private:
    TNode** Bucket(const CStrId& name) {
        if (buckets.count == 0)
            return nullptr;
        u32 index = name.Hash() % buckets.capacity;
        return buckets.data + index;
    }

    TNode* NewNode(const CStrId& name, bool value) {
        void* memory = allocator->Allocate(sizeof(TNode), 8, flags);
        if (!memory)
            return nullptr;
        auto* node = static_cast<TNode*>(memory);
        new (&node->key) CStrId(name);
        node->value = value;
        node->next = nullptr;
        node->prev = nullptr;
        node->bucket_next = nullptr;
        return node;
    }
};

void fn_7100853c14(UnkGunSoundOwner_A5_b66* gun, u32 flags, void* at, u32 mode, UnkGunSoundParams_A5_b66* params) {
    fn_7100836340(gun, flags, at, mode, params);
    if (!(flags & 0x8000000))
        return;
    auto* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return;

    auto* self = reinterpret_cast<UnkPowerBeamGun_l853c14*>(gun);
    auto* already_hit = reinterpret_cast<UnkTU2573Owner*>(params);
    UnkLavaDropsShape_A2_b71 shape(at, g_tunable_power_beam.fDiffusionRadius);
    UnkNearestQuery_l853c14 query(*static_cast<const base::math::CVector3D*>(at));
    if (!QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x81480, reinterpret_cast<UnkShape*>(&shape),
                                                       reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &query,
                                                       0))
        return;

    UnkDamagedNames_l853c14 damaged;
    for (UnkOverlap_l853c14* hit = query.hits.begin(); hit != query.hits.end(); ++hit) {
        UnkHitHandle_l853c14* handle = hit->object.ptr;
        if (!handle)
            continue;
        UnkHitTarget_l853c14* target = handle->target;
        if (!target)
            continue;
        ReflectedObject* component = target->component;
        if (!component)
            continue;

        if (fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44())) {
            UnkHitActor_l853c14* actor = static_cast<UnkCollision_l853c14*>(component)->actor;
            if (already_hit &&
                fn_7100ecf1ec(already_hit, reinterpret_cast<UnkTU2573Actor*>(actor),
                              reinterpret_cast<UnkTU2573Source*>(hit)) &&
                !self->HitsAgain(actor))
                continue;
            if (!actor)
                continue;
            UnkLife_l853c14* life = actor->life;
            if (!life || damaged.Find(actor->name))
                continue;

            UnkDamageRequest_l853c14 request;
            fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                          self->vtable->damage(self) * self->vtable->damage_multiplier(self));
            request.field_0xc0 = self->vtable->vf_0x1a0(self);
            request.field_0xc4 = self->vtable->vf_0x1a8(self);
            request.flags = flags;
            request.field_0x68 = hit->id;
            request.position = hit->point;
            request.field_0x78 = hit->field_0x20;
            request.direction = hit->normal;
            request.field_0x90 = hit->field_0x38;
            request.field_0x94 = hit->flags;
            request.field_0x60 = target;
            request.field_0x98 = target;
            AssignRef(&request.source, fn_7100d78378(self->owner));
            if (life->vtable->take_damage(life, &request) == 1)
                damaged.Add(actor->name, true);
        } else if (fn_710009d50c(component->refl_GetDynamicClass(), fn_7100ca0484())) {
            u32 count = 0;
            UnkHit tiles[10];
            fn_7100ca257c(component, at, false, 10, tiles, &count, g_tunable_power_beam.fDiffusionRadius);
            for (u32 i = 0; i < count; ++i) {
                UnkQueryObj* tile = tiles[i].obj;
                if (tile && fn_7100c9e960(tile) == 1) {
                    fn_7100c9ea08(tile);
                    fn_7100c9e6ac(tile, 2, false, false);
                }
            }
        }
    }
}
