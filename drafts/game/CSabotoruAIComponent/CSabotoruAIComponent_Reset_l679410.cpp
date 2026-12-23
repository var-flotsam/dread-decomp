// CSabotoruAIComponent's unit (1001): fn_7100679410 returns the component to idle, unless the current sub-area
// holds it: unlocks the spawn point's door, stops the movement and restarts the animation. Names and layouts
// are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CDoorShieldLifeComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CSabotoruAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU367.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;
struct UnkNode_710023307c;
struct UnkXformRecord_710023307c;
struct UnkSabotoruUpdAI_A3_b75;

void fn_71006786ec(UnkSabotoruUpdAI_A3_b75* self);
void fn_710023307c(UnkNode_710023307c* self, const UnkXformRecord_710023307c* src, bool notify);
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);

extern char g_unk_710164a4e8[];
extern char g_unk_710164a4f0[];

struct UnkZiplineLinkTarget_b49 {
    u8 pad_0x0[0x10];
    void* object;
};

// A sub-area record: its id comes first.
struct UnkSabSubArea_l679410 {
    u64 id;
};

// The sub-area manager, seen through the member this function reads.
struct UnkSabManager_l679410 {
    u8 pad_0x0[0x3f0];
    UnkSabSubArea_l679410* current;  // 0x3f0
};

struct UnkSabTunables_l679410 {
    u8 pad_0x0[0x1bc];
    f32 field_0x1bc;
};

struct UnkSabPlayback_l679410 {
    void vf_0x168(f32 value, bool flag) {
        reinterpret_cast<void (*)(UnkSabPlayback_l679410*, bool, f32)>(vtable[0x168 / 8])(this, flag, value);
    }
    void vf_0x170(f32 value) {
        reinterpret_cast<void (*)(UnkSabPlayback_l679410*, f32)>(vtable[0x170 / 8])(this, value);
    }

    void** vtable;
};

struct UnkSabMovement_l679410 {
    virtual const base::reflection::CClass* vf_0x0();

    void vf_0x260() {
        reinterpret_cast<void (*)(UnkSabMovement_l679410*)>((*reinterpret_cast<void***>(this))[0x260 / 8])(this);
    }

    u8 pad_0x8[0xf1];
    bool field_0xf9;
};

struct UnkSabSpawnPoint_l679410 {
    virtual const base::reflection::CClass* vf_0x0();

    u8 pad_0x8[0x3b0];
    u8 link[8];  // 0x3b8
};

struct UnkSabSpawn_l679410 {
    u8 pad_0x0[0x10];
    UnkSabSpawnPoint_l679410* component;
};

struct UnkSabOwner_l679410 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b8 - 0x68];
    UnkSabPlayback_l679410* playback;  // 0x1b8
    u8 pad_0x1c0[0x30];
    UnkSabMovement_l679410* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    void* animation;       // 0x220
    UnkFlagTarget* flags;  // 0x228
    u8 pad_0x230[0x10];
    void* field_0x240;
    u8 pad_0x248[0x150];
    UnkSabSpawn_l679410* spawn;  // 0x398
    u8 pad_0x3a0[0x10];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;

    base::math::CVector3D Position() const { return {x, y, z}; }
};
static_assert(__builtin_offsetof(UnkSabOwner_l679410, movement) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkSabOwner_l679410, spawn) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkSabOwner_l679410, field_0x3c0) == 0x3c0, "layout");

struct UnkSabotoruSelf_l679410 {
    virtual void vf_0x0();

    void vf_0x3d8() {
        reinterpret_cast<void (*)(UnkSabotoruSelf_l679410*)>((*reinterpret_cast<void***>(this))[0x3d8 / 8])(this);
    }

    u8 pad_0x8[0x28];
    UnkSabOwner_l679410* owner;  // 0x30
    u8 pad_0x38[6];
    bool field_0x3e;
    u8 pad_0x3f[0x146e8 - 0x3f];
    bool field_0x146e8;
    u8 pad_0x146e9[0x27];
    u8 field_0x14710[0x68];
    s32 state;  // 0x14778
};
static_assert(__builtin_offsetof(UnkSabotoruSelf_l679410, state) == 0x14778, "layout");

static inline UnkSabManager_l679410* GetSubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSabManager_l679410*>(manager);
}

static inline bool SameArea(const UnkSabSubArea_l679410& a, const UnkSabSubArea_l679410& b) {
    return a.id == b.id;
}

// Whether none of the sub-areas is the current one.
static inline bool NoneIsCurrent(const base::global::CRntVector<UnkRecB_b189*>& areas) {
    bool none = true;
    for (UnkRecB_b189 **it = areas.data, **end = it + areas.count; it != end; ++it) {
        bool same = SameArea(*reinterpret_cast<UnkSabSubArea_l679410*>(*it), *GetSubAreaManager()->current);
        none = same ? false : none;
        if (same)
            break;
    }
    return none;
}

// Whether the current sub-area is none of those at the position.
static inline bool IsOutsideCurrentSubArea(base::math::CVector3D position) {
    if (!GetSubAreaManager()->current)
        return true;

    base::global::CRntVector<UnkRecB_b189*> records(0xf);
    UnkSabManager_l679410* manager = GetSubAreaManager();
    base::math::CVector2D point;
    fn_710007b430(&point, &position);
    bool outside = true;
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &records, &point, 4, nullptr))
        outside = NoneIsCurrent(records);
    records.Free();
    return outside;
}

void fn_7100679410(base::reflection::ReflectedObject* ai, bool force) {
    UnkSabotoruSelf_l679410* self = reinterpret_cast<UnkSabotoruSelf_l679410*>(ai);
    if (self->state != 1 && !force)
        return;
    if (!IsOutsideCurrentSubArea(self->owner->Position()))
        return;

    self->state = 0;
    fn_71010fa790(self->owner->field_0x240);
    f32 rate = reinterpret_cast<UnkSabTunables_l679410&>(g_tunable_char_class_life_component).field_0x1bc;
    self->owner->playback->vf_0x170(rate);
    self->owner->playback->vf_0x168(reinterpret_cast<UnkSabTunables_l679410&>(g_tunable_char_class_life_component).field_0x1bc, true);
    self->field_0x3e = false;
    fn_71006786ec(reinterpret_cast<UnkSabotoruUpdAI_A3_b75*>(self));

    if (UnkSabSpawn_l679410* spawn = self->owner->spawn) {
        if (UnkSabSpawnPoint_l679410* point = spawn->component) {
            if (fn_710009d50c(point->vf_0x0(), fn_7100a1b7b4())) {
                UnkZiplineLink_b49* link = reinterpret_cast<UnkZiplineLink_b49*>(point->link);
                UnkZiplineLinkTarget_b49* target = *fn_71003b0c4c(link);
                if (target && target->object) {
                    UnkZiplineLinkTarget_b49* current = *fn_71003b0c4c(link);
                    UnkDoorLock* door;
                    if (current)
                        door = fn_71002af860(static_cast<UnkWeakTarget*>(current->object));
                    else
                        door = fn_71002af860(nullptr);
                    if (door) {
                        fn_71008db24c(door, nullptr);
                        fn_71008db440(door, nullptr);
                    }
                }
            }
        }
    }

    if (UnkSabMovement_l679410* movement = self->owner->movement) {
        if (fn_710009d50c(movement->vf_0x0(), fn_71010c74e0())) {
            UnkEffectParams_b0117 effect;
            effect.field_0xc = 0;
            effect.field_0x14 = 0;
            __builtin_memset(effect.field_0x18, 0, 13);
            __builtin_memset(effect.field_0x28, 0, 13);
            effect.vtable = g_unk_7101a24db8 + 2;
            effect.field_0x3d = 0;
            effect.field_0x3f = 0;
            effect.field_0x41 = 0;
            effect.field_0x52 = 0;
            __builtin_memset(effect.field_0x44, 0, 13);
            effect.field_0x38 = 1;
            fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &effect, 1);
            if (movement->field_0xf9) {
                movement->field_0xf9 = false;
                movement->vf_0x260();
            }
        }
    }

    UnkSabOwner_l679410* owner = self->owner;
    fn_710023307c(reinterpret_cast<UnkNode_710023307c*>(owner),
                  reinterpret_cast<const UnkXformRecord_710023307c*>(self->field_0x14710), true);
    owner->field_0x3c0 = true;
    owner->field_0x3b0 = true;
    self->vf_0x3d8();
    self->field_0x146e8 = false;

    if (UnkFlagTarget* flags = self->owner->flags) {
        fn_7101172780(flags, g_unk_710164a4e8);
        fn_7101172764(flags, g_unk_710164a4f0);
    }
    if (void* animation = self->owner->animation) {
        UnkSendAction(animation, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, 3,
                      base::global::timeline::AllLayers().bits);
    }
}
