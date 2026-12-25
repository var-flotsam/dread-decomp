// UnkTU811 (CEmmyAIComponent's unit): shows where the E.M.M.I. noticed its target. While it hunts, spawns the
// effect at the place and tints the target's materials; otherwise spawns the noise effect when the place or the
// time is far enough from the last one. Then plays the sound and remembers the place and the time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CBlackboard.h"
#include "game/CFXComponent.h"
#include "game/CMaterialFXComponent.h"
#include "game/UnkEmmyScaledPoint.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMissilePart;
struct UnkEmmyAI_l552af0;
UnkEmmyPoint4 fn_7100551f0c(UnkEmmyScaledAI* self);
void fn_7100552af0(UnkEmmyAI_l552af0* self);

extern CFilePathStrId g_unk_71726e2088 __attribute__((visibility("hidden")));

// The component as src/game/CEmmyAIComponent/CEmmyAIComponent_Relax_b59.cpp has it.
struct UnkActorTarget;
struct UnkEmmyRelaxOwner_b59 {
    u8 pad_0x0[0x220];
    UnkActorTarget* field_0x220;
};

struct UnkEmmyRelaxRecord_b59 {
    char* field_0x0;
    u8 pad_0x8[0x4];
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u8 pad_0x18[0x2];
    bool field_0x1a;
    u8 pad_0x1b[0x40 - 0x1b];
    u8 field_0x40;
    u8 pad_0x41[0x3];
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
};

struct UnkEmmyRelaxAI_b59 {
    u8 pad_0x0[0x30];
    UnkEmmyRelaxOwner_b59* owner;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;
    u8 pad_after[0x14b40 - 0x1260 - sizeof(CBlackboard)];
    UnkEmmyRelaxRecord_b59 field_0x14b40;
};

struct UnkMaterialList_l552324 {
    u8 pad_0x0[0x2c];
    u32 count;
};
struct UnkMaterialHolder_l552324 {
    u8 pad_0x0[0x78];
    UnkMaterialList_l552324* list;
};
struct UnkModel_l552324 {
    u8 pad_0x0[0x138];
    UnkMaterialHolder_l552324* materials;
};
struct UnkModelComponent_l552324 {
    u8 pad_0x0[0x50];
    UnkModel_l552324* model;
};

struct UnkTarget_l552324 {
    u8 pad_0x0[0x228];
    UnkModelComponent_l552324* model;  // 0x228
    u8 pad_0x230[0x58];
    UnkTable_926874* material_fx;  // 0x288
};

struct UnkTargetRef_l552324 {
    u8 pad_0x0[0x10];
    UnkTarget_l552324* target;
};

// What the component knows of its target: the record above, as its notice reads it.
struct UnkNotice_l552324 {
    UnkTargetRef_l552324* ref;
    u32 state;  // 0x8
    u8 pad_0xc[0x44 - 0xc];
    CVector3D position;  // 0x44
    u8 pad_0x50[4];
    f32 last_time;  // 0x54
    u8 pad_0x58[4];
    CVector3D last_position;  // 0x5c
};
static_assert(__builtin_offsetof(UnkNotice_l552324, last_position) == 0x5c, "UnkNotice_l552324 layout");

struct UnkOwner_l552324 {
    u8 pad_0x0[0x280];
    UnkWorld* world;
};

struct UnkQuietAI_l552324 {
    u8 pad_0x0[0x29f25];
    bool quiet;  // 0x29f25
};

struct UnkFrameTimer_l552324 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

// The material a colour is given to, its id released in two steps.
struct UnkMaterialKey_l552324 {
    u64 field_0x0;
    CStrId id;
    u32 index;
    u32 field_0x14;

    explicit UnkMaterialKey_l552324(u32 index) : field_0x0(0), id(CStrId::Empty()), index(index), field_0x14(1) {}
};

// A vector handed to the spawn helper by value.
struct UnkPlacement_l552324 : CVector3D {
    UnkPlacement_l552324(const CVector3D& v) : CVector3D(v) {}
    ~UnkPlacement_l552324() {}
};

static inline UnkModelManager* ModelManager() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// Spawns a looping effect.
static inline UnkFxObject_ovb0041* Spawn(UnkModelManager* manager, const CFilePathStrId& path, Vector3 position,
                                         UnkPlacement_l552324 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &path, 0, 1);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, reinterpret_cast<const Vector3*>(&rotation));
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

static inline f32 NotNegative(f32 v) { return v <= 0.0f ? 0.0f : v; }

template <class Point>
inline void SetClamped(CColor4F& out, const Point& v) {
    out.r = NotNegative(v.x);
    out.g = NotNegative(v.y);
    out.b = NotNegative(v.z);
    out.a = NotNegative(v.w);
}

static inline const CColor4F* Addr(const CColor4F& color) { return &color; }

// Plays the sound and remembers what was noticed.
static inline void Remember(UnkEmmyRelaxAI_b59* self, UnkNotice_l552324& notice) {
    fn_7100552af0(reinterpret_cast<UnkEmmyAI_l552af0*>(self));
    notice.last_position.x = notice.position.x;
    notice.last_position.y = notice.position.y;
    notice.last_position.z = notice.position.z;
    notice.last_time = reinterpret_cast<const UnkFrameTimer_l552324*>(g_unk_7101d47328)->time;
}

void fn_7100552324(UnkEmmyRelaxAI_b59* self) {
    UnkNotice_l552324& notice = reinterpret_cast<UnkNotice_l552324&>(self->field_0x14b40);
    fn_710114fe8c(reinterpret_cast<UnkOwner_l552324*>(self->owner)->world, 0xb0e46785072be2e2ULL, 0, 0);

    if ((fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self)) ||
         fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(self))) &&
        notice.state == 1) {
        UnkFxObject_ovb0041* fx =
            Spawn(ModelManager(), g_unk_71726e2088,
                  reinterpret_cast<const Vector3&>(notice.position), g_unk_710164779c,
                  Vector3(1.0f, 1.0f, 1.0f));
        {
            CColor4F color;
            SetClamped(color, fn_7100551f0c(reinterpret_cast<UnkEmmyScaledAI*>(self)));
            fn_7100146c50(reinterpret_cast<UnkMissilePart*>(fx), 0, &color, 1);
        }

        if (notice.ref && notice.ref->target && notice.ref->target->material_fx) {
            UnkTable_926874* material_fx = notice.ref->target->material_fx;
            UnkModel_l552324* model = notice.ref->target->model->model;
            CColor4F color;
            SetClamped(color, fn_7100551f0c(reinterpret_cast<UnkEmmyScaledAI*>(self)));
            color.a = 0.5f;
            for (u32 i = 0; i < model->materials->list->count; ++i) {
                UnkMaterialKey_l552324 key(i);
                fn_7100926874(material_fx, reinterpret_cast<const UnkKey&>(key), 0, fn_7100030878(&color),
                              fn_7100030878(Addr(CColor4F(0.0f, 0.0f, 0.0f, 1.0f))), 1, 0, 0.3f);
            }
        }
        Remember(self, notice);
    } else {
        if (reinterpret_cast<UnkQuietAI_l552324*>(self)->quiet)
            return;
        if (base::math::LengthSq(notice.position - notice.last_position) > 10000.0f ||
            reinterpret_cast<const UnkFrameTimer_l552324*>(g_unk_7101d47328)->time - notice.last_time > 0.5f) {
            static CFilePathStrId s_path("actors/characters/emmy/fx/noise.bcptl", true);
            if (UnkFxObject_ovb0041* fx =
                    Spawn(ModelManager(), s_path, reinterpret_cast<const Vector3&>(notice.position),
                          g_unk_710164779c, Vector3(1.0f, 1.0f, 1.0f))) {
                CColor4F color;
                SetClamped(color, fn_710054b4b0(reinterpret_cast<UnkEmmyAI_l54b93c*>(self)));
                fn_7100146c50(reinterpret_cast<UnkMissilePart*>(fx), 0, &color, 1);
            }
            Remember(self, notice);
        }
    }
}
