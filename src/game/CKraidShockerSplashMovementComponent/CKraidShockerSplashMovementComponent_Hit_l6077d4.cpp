// CKraidShockerSplashMovementComponent's unit: the hit test. A hit on the ground (not on an actor whose +0x240
// or +0x200 is set) before the splash has started spawns two shock waves running out from the owner, one each
// way, keeps weak handles to both and shows the splash's two beams at their fronts; anything else goes to the
// base test fn_7100ac4ec0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CChozoWarriorXAIComponent.h"
#include "game/CFXComponent.h"
#include "game/CProjectileMovement.h"
#include "game/CShockWaveComponent.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkAcidBlobPart_ovb0135.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU133.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU85.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;

struct UnkSlots;

struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f44b0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f44b8;

struct UnkShockerActor_l6077d4 : UnkWeakTarget {
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1ec];
    UnkWorld* world;  // 0x280
};
static_assert(__builtin_offsetof(UnkShockerActor_l6077d4, world) == 0x280, "actor layout");

struct UnkShockerOther_l6077d4 {
    u8 pad_0x0[0x200];
    void* field_0x200;
    u8 pad_0x208[0x38];
    void* field_0x240;
};

struct UnkShockerComponent_l6077d4 {
    u8 pad_0x0[0x284];
    f32 halfWidth;  // 0x284
};

// The shock wave description fn_71009f35b0 builds (0x210 bytes) and fn_71003cc474 destroys; fn_71009f51f8
// spawns the wave it describes for an owner.
struct UnkShockWaveDesc_l6077d4 {
    u8 pad_0x0[0x8];
    u8 request[0xb8];                       // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x38];
    f32 field_0x100;
    u8 pad_0x104[0x8];
    u32 field_0x10c;
    bool field_0x110;
    u8 pad_0x111[3];
    base::math::Vector3 position;  // 0x114
    bool field_0x120;
    u8 pad_0x121[3];
    f32 field_0x124;
    u8 pad_0x128[0x8];
    f32 field_0x130;
    f32 field_0x134;
    bool field_0x138;
    u8 pad_0x139[0x4f];
    WeakHandle* owner;  // 0x188
    u8 pad_0x190[0x20];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x10];
    f32 speed;      // 0x1c8
    f32 direction;  // 0x1cc
    f32 field_0x1d0;
    f32 field_0x1d4;
    u8 pad_0x1d8[0x24];
    bool field_0x1fc;
    u8 pad_0x1fd[3];
    f32 field_0x200;
    u8 pad_0x204[0xc];

    UnkShockWaveDesc_l6077d4() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l6077d4() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
    UnkRequest* Request() { return reinterpret_cast<UnkRequest*>(request); }
};
static_assert(sizeof(UnkShockWaveDesc_l6077d4) == 0x210, "shock wave description layout");

struct UnkShockerSplash_l6077d4 {
    u8 pad_0x0[0x30];
    UnkShockerActor_l6077d4* owner;  // 0x30
    u8 pad_0x38[0x5a0];
    WeakHandle* left;   // 0x5d8
    WeakHandle* right;  // 0x5e0
    f32 time;              // 0x5e8
    f32 duration;          // 0x5ec
};
static_assert(__builtin_offsetof(UnkShockerSplash_l6077d4, left) == 0x5d8, "splash layout");

// A reflected field (0xb0 bytes).
struct UnkShockerField_l6077d4 {
    u8 pad_0x0[0xb0];
};

// A class as the lookup sees it: its fields and their name hashes.
struct UnkShockerClass_l6077d4 {
    u8 pad_0x0[0xe8];
    UnkShockerField_l6077d4* fields;  // 0xe8
    u64* keys;                        // 0xf0
    u32 count;                        // 0xf8

    UnkShockerField_l6077d4* End() { return fields + count; }
    UnkShockerField_l6077d4* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    UnkShockerField_l6077d4* FindField(u64 key) {
        UnkShockerField_l6077d4* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkShockerTunable_l6077d4 {
    virtual UnkShockerClass_l6077d4* GetClass();
};


struct UnkShockerValue_l6077d4 {
    const CType* type;
    void* value;
};

// Reads the float field named by `key` of the tunable into `out`, when the tunable has one.
static inline void Get(UnkShockerTunable_l6077d4* obj, u64 key, f32* out) {
    UnkShockerClass_l6077d4* cls = obj->GetClass();
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(obj->GetClass());
    typed.ptr = obj;
    UnkShockerValue_l6077d4 value = {base::reflection::ValueType<f32>(), out};
    if (UnkShockerField_l6077d4* field = cls->FindField(key))
        ReadReflectedFieldIntoTypedRef(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&typed),
                      reinterpret_cast<UnkReflValueArg*>(&value));
}

// Half the width of a shock wave.
static inline f32 HalfWidth(UnkShockerActor_l6077d4* wave) {
    return static_cast<UnkShockerComponent_l6077d4*>(fn_710048fba4(wave))->halfWidth;
}

static inline UnkShockerActor_l6077d4* ActorOf(WeakHandle* handle) {
    return handle ? static_cast<UnkShockerActor_l6077d4*>(handle->target) : nullptr;
}


// The world's part with this name hash, or null when there is none or it is not shown.
static inline UnkSwitchObject* BeamOf(UnkWorld* world, u64 hash) {
    auto* part = reinterpret_cast<UnkAcidBlobPart_ovb0135*>(fn_7101152b90(world, hash));
    if (part && !fn_710114e680(reinterpret_cast<UnkObject*>(world), part->kind))
        part = nullptr;
    return reinterpret_cast<UnkSwitchObject*>(part);
}

static inline WeakHandle* Spawn(UnkShockWaveDesc_l6077d4* desc, UnkShockerActor_l6077d4* owner) {
    UnkWeakTarget* wave = reinterpret_cast<UnkWeakTarget*>(
        fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(desc), reinterpret_cast<UnkActor*>(owner)));
    return wave ? GetWeakHandle(wave) : nullptr;
}

bool fn_71006077d4(UnkShockerSplash_l6077d4* self, UnkShockerOther_l6077d4* other, void* a2, void* a3, void* a4,
                   void* a5) {
    if (!other)
        return false;
    if (!other->field_0x240 && !other->field_0x200 && self->time == 0.0f) {
        // Spawn the two shock waves and show the beams at their fronts.
        UnkShockWaveDesc_l6077d4 desc;
        AssignRef(&desc.owner, GetWeakHandle(self->owner));
        desc.Name() = g_unk_71726f44b0;
        desc.position = self->owner->transform.GetTranslation();
        desc.field_0x120 = true;
        desc.field_0x124 = 100.0f;
        desc.field_0x130 = 0.1f;
        desc.field_0x134 = -1.0f;
        desc.field_0x10c = 1;
        UnkRequest* request = desc.Request();
        desc.Effect() = g_unk_71726f44b8;
        f32 value = desc.field_0x100;
        Get(reinterpret_cast<UnkShockerTunable_l6077d4*>(&g_tunable_char_class_attack_component),
            g_unk_71726f44b8.data->Key(), &value);
        fn_71008c1538(request, value);
        desc.field_0x138 = true;
        desc.field_0x1fc = true;
        desc.field_0x200 = 100.0f;
        desc.speed = 900.0f;
        desc.direction = 1.0f;
        desc.field_0x1d0 = self->owner->transform.m[0][3] + 600.0f;
        desc.field_0x110 = true;
        AssignRef(&self->right, Spawn(&desc, self->owner));
        desc.direction = -1.0f;
        desc.field_0x1d4 = self->owner->transform.m[0][3] - 600.0f;
        AssignRef(&self->left, Spawn(&desc, self->owner));

        if (ActorOf(self->right) && ActorOf(self->left)) {
            self->duration = 600.0f / desc.speed;
            self->time = 0.0f;
            if (UnkWorld* world = self->owner->world) {
                CColor4F color(1.0f, 1.0f, 1.0f, 0.0f);
                UnkSwitchObject* beam = BeamOf(world, 0x89f328dc37ac167bull);
                base::math::Vector3 pos = ActorOf(self->right)->transform.GetTranslation();
                pos.x -= HalfWidth(ActorOf(self->right));
                fn_7100145e94(beam, true);
                fn_7100145f28(beam, &pos);
                fn_71001c2a2c(reinterpret_cast<UnkSlots*>(beam->field_0x160), 0, &color, 0);

                beam = BeamOf(world, 0x8c9dfb3ece4e323cull);
                pos = ActorOf(self->left)->transform.GetTranslation();
                pos.x += HalfWidth(ActorOf(self->left));
                fn_7100145e94(beam, true);
                fn_7100145f28(beam, &pos);
                fn_71001c2a2c(reinterpret_cast<UnkSlots*>(beam->field_0x160), 0, &color, 0);
            }
        }
        return true;
    }
    return fn_7100ac4ec0(reinterpret_cast<UnkObj*>(self), other, a2, a3, a4, a5);
}
