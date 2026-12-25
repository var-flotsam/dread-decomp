// CDropComponent (unit 1223): leaves the owner's X parasites: as many as the drop settings say, each made at a place
// (the given one, or the owner's node), told its kind and what to do, then the drop settings' ordinary items.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/UnkMatrix44Words.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorDef.h"
#include "game/CDropComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/SDropProbabilities.h"
#include "game/UnkActor.h"
#include "game/UnkPowerUpLifeType_b52.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkTgmRefVector_b205.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXParasiteMode_A3_b75.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassDropComponent.h"
#include "reflected/CCharClassXParasiteAIComponent.h"
#include "reflected/CDropComponent.h"
#include "reflected/CXParasiteBehavior.h"
#include "reflected/CXParasiteDropComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkActorDef345;
struct UnkActorDefEntry345;
struct UnkDropActor_b46a2;
struct UnkDrop_71007c4538;
struct UnkObj_7101129240;
struct UnkParasiteBehavior_b0282;
struct UnkWeakRef398;
struct UnkRefl_fn_71004daf78;
struct UnkRefl_fn_71007c42d8;

ReflectedObject* fn_7101193ee0(UnkActorDefFactory* self, const CStrId* id);
void AssignWeakHandleAt0x398(UnkWeakRef398* self, UnkWeakTarget* other);
s32 fn_71007c43b4(const char* text);
void fn_71007c4538(UnkDrop_71007c4538* self);
void fn_71006ea210(UnkXParasiteAI* self, UnkParasiteBehavior_b0282* behavior);
void fn_71006ea900(char* p0, char* p1);
char* fn_71006eabe8(char* p0, char* p1);
template <>
ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71004daf78>(void*);
template <>
ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71007c42d8>(void*);

extern CStrId g_unk_717271b6f0 __attribute__((visibility("hidden")));  // the X parasite's character class
extern u64 g_unk_717271b6f8 __attribute__((visibility("hidden")));     // its AI component's id

// The kind that takes its weights from the drop component's definition.
static const u32 kCustomKind = 5;

struct UnkDropLife_l7c3a38 {
    u8 pad_0x0[0x248];
    u8 flags;  // 0x248
};

// The spawner an entity belongs to.
struct UnkDropSpawner_l7c3a38 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x388 - 0x38];
    u32 field_0x388;
};

struct UnkDropEntity_l7c3a38 : UnkActor {
    u8 pad_0x380[0x18];
    WeakHandle* spawner;  // 0x398
    u8 pad_0x3a0[0x10];
    bool moved;  // 0x3b0
};

// The parasite's own members, as far as this function sets them up (the whole component is UnkXParasiteAI,
// game/UnkXParasiteAI.h).
struct UnkDropParasiteData_l7c3a38 {
    s32 state;  // 0x0
    u8 pad_0x4[0x30 - 0x4];
    u32 field_0x30;
    u8 pad_0x34[0x10];
    u32 kind;                     // 0x44
    UnkXParasiteWeights weights;  // 0x48
};

struct UnkDropParasite_l7c3a38 {
    u8 pad_0x0[0x146e0];
    UnkDropParasiteData_l7c3a38 data;  // 0x146e0

    UnkXParasiteAI* AI() { return reinterpret_cast<UnkXParasiteAI*>(this); }
};

// The component told of the drops: vf_0x4d8 may change the settings.
struct UnkDropListener_l7c3a38 {
    void** vtable;
};

// The drop settings, copied and released member by member.
struct UnkDropName_l7c3a38 : CStrId {
    UnkDropName_l7c3a38() : CStrId(BuiltOutOfLine()) {}
};

struct UnkDropSettings_l7c3a38 {
    s32 min_items;
    s32 max_items;  // 0x4
    u8 field_0x8[0x24];
    s32 x_cells;  // 0x2c
    s32 items_with_x_cells;  // 0x30
    u8 field_0x34[0x28];
    UnkDropName_l7c3a38 name;  // 0x60
    Vector3 field_0x68;
    Vector3 field_0x74;
    u32 field_0x80;
    u8 field_0x84[7];

    UnkDropSettings_l7c3a38() { fn_71007c7ddc(this); }
};

// The component, as far as this function knows it.
struct UnkDropComp_l7c3a38 {
    u8 pad_0x0[0x30];
    UnkDropEntity_l7c3a38* owner;  // 0x30
    u8 pad_0x38[8];
    UnkDropSettings_l7c3a38 normal;     // 0x40
    UnkDropSettings_l7c3a38 alternate;  // 0xd0: for a melee or charged shot
    u8 pad_0x160[8];
    bool field_0x168;
    CCharClassDropComponent* drop_def;  // 0x170
};
static_assert(__builtin_offsetof(UnkDropComp_l7c3a38, drop_def) == 0x170, "layout");

template <const CClass* (*GetClass)()>
static inline ReflectedObject* CastTo(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()) ? object : nullptr;
}

// The definition of the X parasite's AI component.
static inline CCharClassXParasiteAIComponent* XParasiteDef() {
    ReflectedObject* char_class = CastTo<fn_71011abbd4>(fn_7101193ee0(g_unk_71726a0220, &g_unk_717271b6f0));
    if (!char_class)
        return nullptr;
    return reinterpret_cast<CCharClassXParasiteAIComponent*>(CastTo<fn_71006e48f4>(reinterpret_cast<ReflectedObject*>(
        fn_7100255368(reinterpret_cast<const UnkActorDef345*>(char_class), &g_unk_717271b6f8))));
}

static inline bool HasLifeFlags(const UnkActor* actor) {
    if (!actor || !actor->field_0x1d0)
        return false;
    return (~static_cast<UnkDropLife_l7c3a38*>(actor->field_0x1d0)->flags & 3) == 0;
}

// A random number from 0 to 1.
static inline f32 Random01() {
    return (rand() & 0x7fff) * (1.0 / 32767.0);
}

template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline void SetMode(UnkXParasiteAI* parasite, u32 kind) {
    UnkXParasiteMode_A3_b75 mode;
    mode.kind = kind;
    fn_71006e9384(parasite, &mode);
}

static inline void SetBehavior(UnkXParasiteAI* parasite, CXParasiteBehavior* behavior) {
    fn_71006ea210(parasite, reinterpret_cast<UnkParasiteBehavior_b0282*>(behavior));
}

// The kind of behavior (vtable slot 0x18).
static inline s32 BehaviorKind(CXParasiteBehavior* behavior) {
    void** vtable = *reinterpret_cast<void***>(behavior);
    return reinterpret_cast<s32 (*)(CXParasiteBehavior*)>(vtable[0x18 / 8])(behavior);
}

bool fn_71007c3a38(UnkDropComp_l7c3a38* component, UnkActor* prey, const Vector3* position, const Vector3* velocity, u32 kind, bool leave) {
    UnkDropComp_l7c3a38* self = component;
    CCharClassXParasiteAIComponent* parasite_def = XParasiteDef();
    UnkDropEntity_l7c3a38* owner = self->owner;
    UnkDropSpawner_l7c3a38* spawner =
        owner->spawner ? reinterpret_cast<UnkDropSpawner_l7c3a38*>(owner->spawner->target) : nullptr;
    CXParasiteDropComponent* drop = nullptr;
    if (spawner)
        drop = reinterpret_cast<CXParasiteDropComponent*>(
            base::reflection::refl_FindTyped<UnkRefl_fn_71007c42d8>(spawner->owner));
    bool melee = HasLifeFlags(self->owner);
    if (!parasite_def || !spawner || !drop)
        return true;

    s32 count = melee ? self->alternate.x_cells : self->normal.x_cells;
    u32 first = rand() & 3;
    CXParasiteBehavior* shared = nullptr;
    for (s32 i = 0; i < count; ++i) {
        UnkPowerUpLifeType_b52 type;
        UnkActorDefFactory* factory = g_unk_71726a0220;
        ++g_unk_717271b6f0.data->reads;
        const char* text = reinterpret_cast<const char*>(&g_unk_717271b6f0.data->String());
        u32 type_id = g_unk_7172a0ba48;
        type.id = type_id;
        auto* entity = reinterpret_cast<UnkDropEntity_l7c3a38*>(CastTo<fn_7100d70c20>(
            reinterpret_cast<ReflectedObject*>(fn_710119438c(factory, text, &g_unk_717271b6f0, type, nullptr))));
        if (!entity)
            continue;

        Vector3 pos = *position;
        if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f) {
            UnkActor* actor = self->owner;
            pos = Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
            char* ai = static_cast<char*>(actor->field_0x240);
            UnkEntity* model = ai ? static_cast<UnkEntity*>(actor->field_0x228) : nullptr;
            if (model) {
                base::math::Matrix44 m = {};
                m.m[15] = 1.0f;
                m.m[10] = 1.0f;
                m.m[5] = 1.0f;
                m.m[0] = 1.0f;
                bool found;
                {
                    u64 key = reinterpret_cast<CStrId*>(fn_710110f224(ai))->data->Key();
                    found = fn_71011735e8(model, &key, &m, 0);
                }
                if (found) {
                    f32 x = m.m[3];
                    f32 y = m.m[7];
                    f32 z = m.m[11];
                    // The node's offset, turned by the node's rotation.
                    Vector3 offset = TransformPointByMatrixWithPerspectiveDivide(
                        reinterpret_cast<const UnkMat4f*>(
                            AddressOf(CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&m)))),
                        reinterpret_cast<const Vector3*>(fn_710110f230(ai)));
                    pos.x = x + offset.x;
                    pos.y = y + offset.y;
                    pos.z = z + offset.z;
                }
            }
        }
        entity->field_0x44 = pos.x;
        entity->field_0x54 = pos.y;
        entity->field_0x64 = pos.z;
        entity->moved = true;
        AssignWeakHandleAt0x398(reinterpret_cast<UnkWeakRef398*>(entity), reinterpret_cast<UnkWeakTarget*>(spawner));

        auto* parasite = reinterpret_cast<UnkDropParasite_l7c3a38*>(
            base::reflection::refl_FindTyped<UnkRefl_fn_71004daf78>(entity));
        if (!parasite)
            continue;
        parasite->data.field_0x30 = i + first;
        if (kind == kCustomKind) {
            parasite->data.weights.weight_0 = self->drop_def->oDropProbabilities.fXParasiteYellowTypeProbability;
            parasite->data.weights.weight_1 = self->drop_def->oDropProbabilities.fXParasiteRedTypeProbability;
            parasite->data.weights.weight_3 = self->drop_def->oDropProbabilities.fXParasiteOrangeTypeProbability;
            parasite->data.weights.weight_2 = self->drop_def->oDropProbabilities.fXParasiteGreenTypeProbability;
            parasite->data.weights.mask = fn_71007c43b4(self->drop_def->sXParasiteTypeMask.Text());
            fn_71007c4538(reinterpret_cast<UnkDrop_71007c4538*>(parasite));
        } else {
            parasite->data.kind = kind;
        }

        if (leave) {
            SetMode(parasite->AI(), 6);
        } else {
            if (i == 0) {
                // The first one takes a behavior of the owner's, or is given an actor its spawner makes.
                bool respawn = true;
                if (!g_tunable_drop_component.bForceXParasiteSelfSpawnLoop) {
                    respawn = self->field_0x168;
                    f32 pick = Random01();
                    f32 sum = 0.0f;
                    for (u32 j = 0; j < drop->vectBehaviors.count; ++j) {
                        CXParasiteBehavior* behavior = drop->vectBehaviors.data[j].get();
                        if (!behavior)
                            continue;
                        sum += behavior->fBehaviorProbability;
                        if (sum >= pick || spawner->field_0x388 <= 1) {
                            SetBehavior(parasite->AI(), behavior);
                            if (BehaviorKind(behavior) == 3)
                                shared = behavior;
                            respawn = false;
                            break;
                        }
                    }
                }
                if (respawn) {
                    if (auto* target = fn_7101129b08(reinterpret_cast<UnkObj_7101129240*>(spawner), true)) {
                        fn_71006e9fcc(parasite->AI(), reinterpret_cast<UnkActor*>(target));
                        SetMode(parasite->AI(), 4);
                        fn_71006ea3fc(parasite->AI(), false);
                    }
                }
            } else if (shared) {
                SetBehavior(parasite->AI(), shared);
            }
            if (fn_71006e9fb4()->count + i >= parasite_def->uMaxSimultaneous && parasite->data.state == 1)
                fn_71006e892c(parasite->AI());
        }
        if (parasite->data.state == 4)
            count = i + 1;
        if (prey)
            fn_71006ea900(reinterpret_cast<char*>(parasite), reinterpret_cast<char*>(prey));
        else
            fn_71006eabe8(reinterpret_cast<char*>(parasite), (char*)(velocity));
    }

    const UnkDropSettings_l7c3a38& normal = self->normal;
    const UnkDropSettings_l7c3a38& alternate = self->alternate;
    if (alternate.items_with_x_cells > 0 || normal.items_with_x_cells > 0) {
        UnkDropSettings_l7c3a38 settings;
        if (melee)
            settings = alternate;
        else
            settings = normal;
        if (auto* listener = static_cast<UnkDropListener_l7c3a38*>(
                self->owner->field_0x240))
            reinterpret_cast<void (*)(UnkDropListener_l7c3a38*, UnkDropSettings_l7c3a38*)>(
                listener->vtable[0x4d8 / 8])(listener, &settings);
        settings.max_items = settings.items_with_x_cells;
        fn_71007c21e8(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&settings), nullptr);
    }
    return true;
}
