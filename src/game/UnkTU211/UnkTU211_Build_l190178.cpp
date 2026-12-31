// Unit 211: builds a particle system from its definition: an object for each emitter definition with its
// tracks, the parameters by name, the materials (loaded by path), the drawables, the spawners, and what two of
// the parameters set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkKeyRequest_b0197.h"
#include "game/UnkTU211.h"
#include "game/UnkTU228.h"
#include "types.h"

#include "../../../src/game_aca57c/UnkBufferString.h"

using base::global::CRntDictionary;
using base::global::CStrId;

struct UnkEmitter_l170268;
struct UnkEmitter_b0253;
struct UnkEmitterOwner_b0253;
struct UnkEmitterParams_b0253;
struct UnkKeyTracks_b0197;
struct UnkBillboardPart;
struct UnkBillboardDrawable;

// The definition's lists.
template <class T>
struct UnkDefNode_l190178 {
    T* item;
    UnkDefNode_l190178* next;
};

struct UnkEmitterDef_l190178;  // its first 0x78 bytes, as fn_710016eba0 reads them
struct UnkEmitterTracks_l190178 {
    u8 pad_0x0[0x78];
    UnkDefNode_l190178<const UnkKeyRequest_b0197>* tracks;  // 0x78
    UnkDefNode_l190178<const UnkKeyRequest_b0197>* forces;  // 0x80
};

struct UnkMaterialDef_l190178 {
    const char* path;
};

struct UnkDrawableDef_l190178 {
    u32 kind;
    u32 emitter;
    UnkMaterialDef_l190178* material;  // 0x8
};

struct UnkSpawnerDef_l190178 {
    u8 pad_0x0[0x48];
    UnkEmitterTracks_l190178* emitter;  // 0x48
};

struct UnkParameterDef_l190178 {
    const char* name;
    f32 value;  // 0x8
};

struct UnkSystemDef_l190178 {
    u32 period;
    UnkDefNode_l190178<UnkEmitterTracks_l190178>* emitters;    // 0x8
    UnkDefNode_l190178<UnkMaterialDef_l190178>* materials;  // 0x10
    UnkDefNode_l190178<UnkDrawableDef_l190178>* drawables;  // 0x18
    UnkDefNode_l190178<UnkSpawnerDef_l190178>* spawners;    // 0x20
    u8 pad_0x28[0x8];
    UnkDefNode_l190178<UnkParameterDef_l190178>* parameters;  // 0x30
};

struct UnkEmitter_l190178 {
    u8 pad_0x0[0x220];
    u8 drawable[0x220];  // 0x220
};
static_assert(sizeof(UnkEmitter_l190178) == 0x440, "layout");

struct UnkMaterial_l190178 {
    u8 pad_0x0[0x18];
    u32 mask;  // 0x18
};

struct UnkDrawable_l190178 {
    u8 pad_0x0[0x18];
    u32 kind;  // 0x18
    u8 pad_0x1c[0x4];
};
static_assert(sizeof(UnkDrawable_l190178) == 0x20, "layout");

struct UnkSpawner_l190178 {
    u8 pad_0x0[0x98];
};

using UnkParameters_l190178 = CRntDictionary<CStrId, const f32*>;

struct UnkSystem_l190178 {
    u8 pad_0x0[0x20];
    u32 emitter_count;   // 0x20
    u32 material_count;  // 0x24
    u32 drawable_count;  // 0x28
    u32 spawner_used;    // 0x2c
    u32 spawner_count;   // 0x30
    u8 pad_0x34[0x4];
    UnkEmitter_l190178** emitters;    // 0x38
    UnkMaterial_l190178** materials;  // 0x40
    u8 pad_0x48[0x28];
    UnkDrawable_l190178** drawables;  // 0x70
    UnkSpawner_l190178** spawners;    // 0x78
    u32 period;                       // 0x80
    u8 pad_0x84[0x4];
    u8 state[0x40];  // 0x88
    u32 mask;        // 0xc8
    u8 pad_0xcc[0x210 - 0xcc];
    UnkParameters_l190178 parameters;  // 0x210
    u8 pad_0x258[0x2];
    bool time_step_restricted;  // 0x25a

    // The parameter under a name, or null.
    const f32* Parameter(const CStrId& name) const {
        UnkParameters_l190178::TNode* const* bucket = nullptr;
        if (parameters.buckets.count != 0) {
            u32 index = name.Hash() % parameters.buckets.capacity;
            if (parameters.buckets.count <= index)
                __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
            bucket = parameters.buckets.data + index;
        }
        if (bucket) {
            for (UnkParameters_l190178::TNode* node = *bucket; node; node = node->bucket_next)
                if (node->key == name)
                    return node->value;
        }
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkSystem_l190178, parameters) == 0x210, "layout");
static_assert(__builtin_offsetof(UnkSystem_l190178, time_step_restricted) == 0x25a, "layout");

struct UnkEmitter_l16eba0;
void fn_710016eba0(UnkEmitter_l16eba0* self, const UnkEmitterDef_l190178* def, const base::math::Matrix44* parent);
void fn_710016f68c(void* self, u32 tracks, u32 forces);
u64 fn_7100190a8c(UnkKeyPlayer_b0197* self, const UnkKeyRequest_b0197* request, UnkKeyTracks_b0197* tracks);
void fn_710016f704(void* self, u64 track);
void fn_710016f720(void* self, u64 force);
void fn_7100170268(UnkEmitter_l170268* self);
struct UnkDecalResource;
struct UnkEffectSet_l190bb0;
struct UnkMaterialSource_l190bb0;
UnkDecalResource* fn_7100190bb0(UnkEffectSet_l190bb0* self, const UnkMaterialSource_l190bb0* source);
void fn_7100196e64(UnkBillboardPart* self, UnkBillboardDrawable* drawable, void* a, void* b);
void fn_710016e03c(UnkEmitter_b0253* self, UnkEmitterOwner_b0253* owner, const UnkEmitterParams_b0253* params);

// The place in a list, from `node` on, of the emitter that a spawner feeds.
inline u32 IndexOf_l190178(const UnkDefNode_l190178<UnkEmitterTracks_l190178>* node,
                           const UnkSpawnerDef_l190178* spawner) {
    u32 index = 0;
    for (; node && node->item != spawner->emitter; node = node->next)
        ++index;
    return index;
}

void fn_7100190178(UnkSystem_l190178* self, const UnkSystemDef_l190178* def) {
    base::IAllocator* allocator = GetDefaultAllocator();
    self->period = def->period;

    const UnkDefNode_l190178<UnkEmitterTracks_l190178>* counted = def->emitters;
    self->emitter_count = 0;
    while (counted) {
        counted = counted->next;
        ++self->emitter_count;
    }
    self->emitters = static_cast<UnkEmitter_l190178**>(
        allocator->Allocate(static_cast<u64>(self->emitter_count) * sizeof(void*), 8, 0x1a));
    const UnkDefNode_l190178<UnkEmitterTracks_l190178>* emitter_node = def->emitters;
    for (u32 i = 0; i < self->emitter_count; ++i) {
        if (!emitter_node) {
            self->emitters[i] = nullptr;
            continue;
        }
        UnkEmitter_l190178* emitter =
            static_cast<UnkEmitter_l190178*>(AllocateObject(sizeof(UnkEmitter_l190178), 0x1a));
        fn_710016eba0(reinterpret_cast<UnkEmitter_l16eba0*>(emitter),
                      reinterpret_cast<const UnkEmitterDef_l190178*>(emitter_node->item),
                      reinterpret_cast<const base::math::Matrix44*>(self->state));
        self->emitters[i] = emitter;
        u32 track_count = 0;
        for (auto* node = emitter_node->item->tracks; node; node = node->next)
            ++track_count;
        u32 force_count = 4;
        for (auto* node = emitter_node->item->forces; node; node = node->next)
            ++force_count;
        fn_710016f68c(emitter, track_count, force_count);
        for (auto* node = emitter_node->item->tracks; node; node = node->next)
            fn_710016f704(emitter, fn_7100190a8c(reinterpret_cast<UnkKeyPlayer_b0197*>(self), node->item,
                                                 reinterpret_cast<UnkKeyTracks_b0197*>(emitter)));
        for (auto* node = emitter_node->item->forces; node; node = node->next)
            fn_710016f720(emitter, fn_7100190a8c(reinterpret_cast<UnkKeyPlayer_b0197*>(self), node->item,
                                                 reinterpret_cast<UnkKeyTracks_b0197*>(emitter)));
        fn_7100170268(reinterpret_cast<UnkEmitter_l170268*>(emitter));
        emitter_node = emitter_node->next;
    }

    for (const UnkDefNode_l190178<UnkParameterDef_l190178>* node = def->parameters; node;) {
        const UnkParameterDef_l190178* parameter = node->item;
        node = node->next;
        self->parameters.InsertChecked(CStrId(parameter->name, true), &parameter->value);
    }

    for (auto* node = def->materials; node;) {
        node = node->next;
        ++self->material_count;
    }
    self->materials = static_cast<UnkMaterial_l190178**>(
        allocator->Allocate(static_cast<u64>(self->material_count) * sizeof(void*), 8, 0x1a));
    UnkDefNode_l190178<UnkMaterialDef_l190178>* material_node = def->materials;
    for (u32 i = 0; i < self->material_count; ++i) {
        if (material_node) {
            UnkBufferString<0x80, g_unk_7101a1b750> path(material_node->item->path);
            UnkPathId_ovb0109 id(*path.Str());
            UnkMaterial_l190178* material =
                reinterpret_cast<UnkMaterial_l190178*>(fn_710019ffe8(g_unk_716e352450, &id.id, false));
            if (!material)
                material = reinterpret_cast<UnkMaterial_l190178*>(
                    fn_7100190bb0(reinterpret_cast<UnkEffectSet_l190bb0*>(self),
                                  reinterpret_cast<const UnkMaterialSource_l190bb0*>(material_node)));
            self->materials[i] = material;
            material_node = material_node->next;
        }
    }

    for (auto* node = def->drawables; node;) {
        node = node->next;
        ++self->drawable_count;
    }
    self->drawables = static_cast<UnkDrawable_l190178**>(
        allocator->Allocate(static_cast<u64>(self->drawable_count) * sizeof(void*), 8, 0x1a));
    UnkDefNode_l190178<UnkDrawableDef_l190178>* drawable_node = def->drawables;
    for (u32 i = 0; i < self->drawable_count; ++i) {
        if (drawable_node) {
            u32 material = 0;
            for (auto* node = def->materials; node && node->item != drawable_node->item->material; node = node->next)
                ++material;
            UnkDrawable_l190178* drawable =
                static_cast<UnkDrawable_l190178*>(AllocateObject(sizeof(UnkDrawable_l190178), 0x1a));
            fn_7100196e64(reinterpret_cast<UnkBillboardPart*>(drawable),
                          reinterpret_cast<UnkBillboardDrawable*>(
                              self->emitters[drawable_node->item->emitter]->drawable),
                          self->materials[material], nullptr);
            self->drawables[i] = drawable;
            UnkDrawable_l190178* added = self->drawables[i];
            added->kind = drawable_node->item->kind;
            drawable_node = drawable_node->next;
        }
    }

    for (auto* node = def->spawners; node;) {
        node = node->next;
        ++self->spawner_count;
    }
    self->spawners = static_cast<UnkSpawner_l190178**>(
        allocator->Allocate(static_cast<u64>(self->spawner_count) * sizeof(void*), 8, 0x1a));
    UnkDefNode_l190178<UnkSpawnerDef_l190178>* spawner_node = def->spawners;
    for (u32 i = 0; i < self->spawner_count; ++i) {
        if (spawner_node) {
            const UnkDefNode_l190178<UnkEmitterTracks_l190178>* emitters = def->emitters;
            const UnkSpawnerDef_l190178* spawner_def = spawner_node->item;
            u32 emitter = IndexOf_l190178(emitters, spawner_def);
            UnkSpawner_l190178* spawner =
                static_cast<UnkSpawner_l190178*>(AllocateObject(sizeof(UnkSpawner_l190178), 0x1a));
            fn_710016e03c(reinterpret_cast<UnkEmitter_b0253*>(spawner),
                          reinterpret_cast<UnkEmitterOwner_b0253*>(self->emitters[emitter]),
                          reinterpret_cast<const UnkEmitterParams_b0253*>(spawner_def));
            self->spawners[self->spawner_used++] = spawner;
            spawner_node = spawner_node->next;
        }
    }

    u32 mask = self->mask;
    for (u32 i = 0; i < self->material_count; ++i)
        mask |= self->materials[i]->mask;
    self->mask = mask;

    if (const f32* period = self->Parameter(CStrId("MinPeriod", true)))
        self->period = *reinterpret_cast<const u32*>(period);
    if (const f32* restricted = self->Parameter(CStrId("TimeStepRestricted", true)))
        self->time_step_restricted = *restricted > 0.5f;
}
