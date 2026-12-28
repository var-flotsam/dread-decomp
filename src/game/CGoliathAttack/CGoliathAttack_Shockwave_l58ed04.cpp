// CGoliathAttack: spawns the Goliath's shock wave when the manager's current id is the attack's own id. A
// shock wave description is filled from the attack's tunables, the owner's position and facing and what the
// AI component gives (effect, damage, path), spawned for the owner, and its handle is kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassGoliathAttack.h"
#include "game/CGoliathAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2577.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e62f0;
extern const u64 g_unk_710164a028;

// The sub-area manager, as far as this function reads it.
struct UnkManagerView_l58ed04 {
    u8 pad_0x0[0x3f0];
    const CStrId* current_id;  // 0x3f0
};

struct UnkGoliathShockTunables_l58ed04 {
    u8 pad_0x0[0x34];
    f32 radius;  // 0x34
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
};

struct UnkPoint_l58ed04 {
    f32 x;
    f32 y;
    f32 z;
};

// A position as its two parts: the place in the plane of play and the depth.
struct UnkPlace_l58ed04 {
    base::math::CVector2D flat;
    f32 z;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l58ed04 {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];                        // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    bool field_0x110;
    u8 pad_0x111[0x3];
    base::math::CVector2D position;  // 0x114
    f32 depth;  // 0x11c
    bool field_0x120;
    u8 pad_0x121[0x3];
    f32 radius;  // 0x124
    u8 pad_0x128[0x4];
    f32 angle;  // 0x12c
    f32 field_0x130;
    f32 field_0x134;
    bool field_0x138;
    u8 pad_0x139[0x188 - 0x139];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x1d8 - 0x1b8];
    base::global::StringPoolEntry* path;  // 0x1d8: a file path id
    f32 field_0x1e0;
    UnkPoint_l58ed04 rotation;  // 0x1e4
    f32 field_0x1f0;
    f32 field_0x1f4;
    f32 field_0x1f8;
    bool field_0x1fc;
    u8 pad_0x1fd[0x3];
    f32 field_0x200;
    u8 pad_0x204[0x210 - 0x204];

    UnkShockWaveDesc_l58ed04() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l58ed04() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
    CFilePathStrId& Path() { return reinterpret_cast<CFilePathStrId&>(path); }
    UnkRequest* Request() { return reinterpret_cast<UnkRequest*>(damage); }
};
static_assert(sizeof(UnkShockWaveDesc_l58ed04) == 0x210, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l58ed04, field_0x138) == 0x138, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l58ed04, path) == 0x1d8, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l58ed04, field_0x200) == 0x200, "");

// The AI component's virtual slots that describe the wave.
static inline const CFilePathStrId* AiPath(ReflectedObject* ai) {
    using Fn = const CFilePathStrId* (*)(ReflectedObject*);
    return (*reinterpret_cast<Fn**>(ai))[0x850 / 8](ai);
}
static inline const CStrId* AiEffect(ReflectedObject* ai) {
    using Fn = const CStrId* (*)(ReflectedObject*);
    return (*reinterpret_cast<Fn**>(ai))[0x858 / 8](ai);
}
static inline f32 AiDamage(ReflectedObject* ai) {
    using Fn = f32 (*)(ReflectedObject*);
    return (*reinterpret_cast<Fn**>(ai))[0x860 / 8](ai);
}

// The sub-area manager, created on first use.
static inline UnkManager* Manager() {
    if (!g_unk_7101d47360) {
        void* block = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(block);
        g_unk_7101d47360 = static_cast<UnkManager*>(block);
    }
    return g_unk_7101d47360;
}

// The owner's AI component, when it is the Goliath's.
static inline ReflectedObject* GoliathAI(const CGoliathAttack* self) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(OwnerActor(self)->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005908ac()) ? ai : nullptr;
}

// Which way the owner faces: the z axis' part along the view.
static inline f32 Facing(const CGoliathAttack* self) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(OwnerActor(self)->field_0x38)).m[2];
}

void fn_710058ed04(CGoliathAttack* self) {
    ReflectedObject* ai = GoliathAI(self);
    void* model = OwnerActor(self)->field_0x228;
    const CStrId* id = reinterpret_cast<const UnkManagerView_l58ed04*>(Manager())->current_id;
    CStrId current(id ? *id : g_empty_str_id);
    if (current.data == &g_string_pool->empty || current.data != self->field_0x40.data)
        return;

    UnkActor* actor = OwnerActor(self);
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    UnkPlace_l58ed04 position = {{x, y}, z};
    if (model && fn_71011735d0(static_cast<UnkModelPart_l1f48dc*>(model), &g_unk_710164a028)) {
        fn_71011729a8(static_cast<char*>(model));
        fn_710117364c(model, &g_unk_710164a028, reinterpret_cast<UnkGrappleAnswer_b50*>(&position));
    }
    if (!ai)
        return;

    const UnkGoliathShockTunables_l58ed04& tunables =
        reinterpret_cast<const UnkGoliathShockTunables_l58ed04&>(g_tunable_char_class_goliath_attack);
    UnkShockWaveDesc_l58ed04 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(OwnerActor(self))));
    desc.Name() = g_unk_71726e62f0;
    desc.position = position.flat;
    desc.depth = position.z;
    desc.field_0x120 = true;
    desc.radius = tunables.radius;
    desc.field_0x130 = tunables.field_0x38;
    desc.field_0x134 = tunables.field_0x3c;
    desc.angle = Facing(self) > -0.001f ? 1.5707964f : -1.5707964f;
    desc.kind = 1;
    const CStrId* effect = AiEffect(ai);
    UnkRequest* request = desc.Request();
    desc.Effect() = *effect;
    fn_71008c1538(request, AiDamage(ai));
    desc.tinted = false;
    desc.field_0x138 = true;
    desc.field_0x1fc = true;
    desc.field_0x200 = tunables.field_0x40;
    desc.Path() = CFilePathStrId(*AiPath(ai));
    desc.field_0x1e0 = 100.0f;
    desc.field_0x1f0 = 2.0f;
    desc.field_0x1f4 = 2.0f;
    desc.field_0x1f8 = 2.0f;
    if (Facing(self) >= 0.0f) {
        desc.rotation = UnkPoint_l58ed04{0.0f, 3.1415927f, 0.0f};
    }
    desc.field_0x110 = true;
    if (ReflectedObject* wave = fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), OwnerActor(self)))
        self->field_0x68 = reinterpret_cast<u64>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(wave)));
}
