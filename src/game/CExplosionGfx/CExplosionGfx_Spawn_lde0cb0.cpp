// CExplosionGfx (tools/tu_map.py unit 2552): spawns one burst of an explosion: its particles (the additional ones when
// asked for and set) and its mesh, whose two constant colours it starts blending.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CExplosionGfx.h"
#include "game/CExplosionGfxLayout.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSlots.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU134.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU284.h"
#include "game/UnkTU285.h"
#include "types.h"

using base::color::CColor4F;
using base::global::FilePathStrIdBase;
using base::math::CVector4D;
using base::math::Vector3;

bool fn_71001c2c70(UnkSlots* self, f32 duration, u32 id, u32 kind, const CColor4F* from, const CColor4F* to,
                   u32 mode);

// Which components a colour's transition sets (CExplosionGfx::ETransitionOperationMode).
enum UnkTransitionMode_lde0cb0 : s32 { kTransitionNone, kTransitionRGBA, kTransitionRGB, kTransitionA };

// The members this function reads, by their reflected names.
struct UnkExplosionDef_lde0cb0 {
    u8 pad_0x0[0x4c];
    CVector4D oConstantColor0TransitionInit;                      // 0x4c
    CVector4D oConstantColor0TransitionEnd;                       // 0x5c
    CVector4D oConstantColor1TransitionInit;                      // 0x6c
    CVector4D oConstantColor1TransitionEnd;                       // 0x7c
    f32 fConstantColor0TransitionTime;                            // 0x8c
    f32 fConstantColor1TransitionTime;                            // 0x90
    UnkTransitionMode_lde0cb0 eConstantColor0TransitionOperationMode;  // 0x94
    UnkTransitionMode_lde0cb0 eConstantColor1TransitionOperationMode;  // 0x98
    FilePathStrIdBase sParticlesPath;                             // 0xa0
    FilePathStrIdBase sAdditionalParticlesPath;                   // 0xa8
    FilePathStrIdBase sMeshPath;                                  // 0xb0
};
static_assert(__builtin_offsetof(UnkExplosionDef_lde0cb0, sParticlesPath) == 0xa0, "layout");

// The mesh's model: how long it stays, whether that counts, and its colour slots.
struct UnkBurstModel_lde0cb0 {
    u8 pad_0x0[0x125];
    bool timed;  // 0x125
    u8 pad_0x126[0x12];
    f32 time;  // 0x138
    u8 pad_0x13c[0x24];
    UnkSlots* slots;  // 0x160
};
static_assert(__builtin_offsetof(UnkBurstModel_lde0cb0, slots) == 0x160, "layout");

static inline f32 Positive(f32 v) { return v <= 0.0f ? 0.0f : v; }

// A colour from a vector, none of its components below zero.
struct UnkPositiveColor_lde0cb0 : CColor4F {
    explicit UnkPositiveColor_lde0cb0(const CVector4D& v) {
        r = Positive(v.x);
        g = Positive(v.y);
        b = Positive(v.z);
        a = Positive(v.w);
    }
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void Place(UnkFxObject_ovb0041* fx, const Vector3& position, const Vector3& rotation,
                         const Vector3& scale) {
    fx->vtable->set_position(fx, &position);
    fx->vtable->set_rotation(fx, &rotation);
    fx->vtable->set_scale(fx, &scale);
}

static inline void Start(UnkModelManager* manager, UnkFxObject_ovb0041* fx) {
    fx->vtable->set_loop(fx, false);
    fx->vtable->set_speed(fx, 1.0f);
    fn_71011a9bb4(manager, fx);
}

static inline UnkFxObject_ovb0041* PlayParticles(UnkModelManager* manager, const FilePathStrIdBase* path,
                                                 Vector3 position, Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, 0, 2);
    if (fx) {
        Place(fx, position, rotation, scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        Start(manager, fx);
    }
    return fx;
}

static inline UnkFxObject_ovb0041* PlayMesh(UnkModelManager* manager, const FilePathStrIdBase* path, Vector3 position,
                                            Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = static_cast<UnkFxObject_ovb0041*>(fn_7100846678(manager, path, 0, 2));
    if (fx) {
        Place(fx, position, rotation, scale);
        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(fx), true);
        Start(manager, fx);
    }
    return fx;
}

static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

void fn_7100de0cb0(CExplosionGfx* self, UnkExplosionTarget* target, const base::math::Vector3* pos,
                   const base::math::Vector3* scale, bool withAdditional) {
    const UnkExplosionDef_lde0cb0* def = reinterpret_cast<const UnkExplosionDef_lde0cb0*>(self);
    const Vector3& position = *reinterpret_cast<const Vector3*>(target);

    const bool additional = withAdditional && def->sAdditionalParticlesPath.data != &g_file_path_pool->empty;
    const bool main = def->sParticlesPath.data != &g_file_path_pool->empty;
    if (main && !additional) {
        if (UnkFxObject_ovb0041* fx = PlayParticles(ModelManager(), &def->sParticlesPath, position, *pos, *scale))
            fn_7100208fa4(&fx->field_0x28, scale);
    } else if (def->sAdditionalParticlesPath.data != &g_file_path_pool->empty) {
        if (UnkFxObject_ovb0041* fx =
                PlayParticles(ModelManager(), &def->sAdditionalParticlesPath, position, *pos, *scale))
            fn_7100208fa4(&fx->field_0x28, scale);
    }

    if (def->sMeshPath.data == &g_file_path_pool->empty)
        return;
    UnkFxObject_ovb0041* mesh = PlayMesh(ModelManager(), &def->sMeshPath, position, *pos, *scale);
    if (!mesh)
        return;
    UnkBurstModel_lde0cb0* model = reinterpret_cast<UnkBurstModel_lde0cb0*>(mesh);
    const u32 count = model->slots->info->count;
    for (u32 i = 0; i < count; ++i) {
        CColor4F from(1.0f, 1.0f, 1.0f, 1.0f);
        CColor4F to(1.0f, 1.0f, 1.0f, 1.0f);
        if (!IsNear(def->fConstantColor0TransitionTime, 0.0f) &&
            def->eConstantColor0TransitionOperationMode != kTransitionNone) {
            fn_71001c287c(model->slots, i, 0, reinterpret_cast<CVector4D*>(&from), 1);
            to = from;
            switch (def->eConstantColor0TransitionOperationMode) {
                case kTransitionRGB:
                    from.r = def->oConstantColor0TransitionInit.x;
                    from.g = def->oConstantColor0TransitionInit.y;
                    from.b = def->oConstantColor0TransitionInit.z;
                    to.r = def->oConstantColor0TransitionEnd.x;
                    to.g = def->oConstantColor0TransitionEnd.y;
                    to.b = def->oConstantColor0TransitionEnd.z;
                    break;
                case kTransitionRGBA:
                    from = UnkPositiveColor_lde0cb0(def->oConstantColor0TransitionInit);
                    to = UnkPositiveColor_lde0cb0(def->oConstantColor0TransitionEnd);
                    break;
                case kTransitionA:
                    from.a = def->oConstantColor0TransitionInit.w;
                    to.a = def->oConstantColor0TransitionEnd.w;
                    break;
                default:
                    break;
            }
            fn_71001c2c70(model->slots, def->fConstantColor0TransitionTime, i, 0, &from, &to, 1);
        }
        // The original goes by the first colour's mode here too.
        if (!IsNear(def->fConstantColor1TransitionTime, 0.0f)) {
            fn_71001c287c(model->slots, i, 1, reinterpret_cast<CVector4D*>(&from), 1);
            to = from;
            switch (def->eConstantColor0TransitionOperationMode) {
                case kTransitionRGB:
                    from.r = def->oConstantColor1TransitionInit.x;
                    from.g = def->oConstantColor1TransitionInit.y;
                    from.b = def->oConstantColor1TransitionInit.z;
                    to.r = def->oConstantColor1TransitionEnd.x;
                    to.g = def->oConstantColor1TransitionEnd.y;
                    to.b = def->oConstantColor1TransitionEnd.z;
                    break;
                case kTransitionA:
                    from.a = def->oConstantColor1TransitionInit.w;
                    to.a = def->oConstantColor1TransitionEnd.w;
                    break;
                case kTransitionRGBA:
                    from = UnkPositiveColor_lde0cb0(def->oConstantColor1TransitionInit);
                    to = UnkPositiveColor_lde0cb0(def->oConstantColor1TransitionEnd);
                    break;
                default:
                    break;
            }
            fn_71001c2c70(model->slots, def->fConstantColor1TransitionTime, i, 1, &from, &to, 1);
        }
    }
    // As CExplosionGfx_GetMaxOfLengthAndRandomDelay.
    const f32 longest = Max(self->fLength, Max(self->vRandomDelay[0], self->vRandomDelay[1]));
    const f32 time = longest < 0.0f ? 0.0f : longest;
    model->time = time;
    model->timed = time > 0.0f;
    fn_7100207be8(&mesh->field_0x28, scale);
}
