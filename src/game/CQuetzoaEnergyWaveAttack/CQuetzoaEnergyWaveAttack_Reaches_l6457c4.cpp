// CQuetzoaEnergyWaveAttack's unit (tools/tu_map.py unit 968): whether a circle swept along the aim from just
// ahead of the attacker hits something whose flags have bit 4 set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAbilityShinespark.h"
#include "game/CQuetzoaEnergyWaveAttack.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

struct UnkQuetzoaPart_l64b884;

struct UnkVec3_ovb0102 {
    f32 x, y, z;
};

// What a hit record points at: its flags come from virtual slot 0x58.
struct UnkWaveHitTarget_l6457c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
};

struct UnkWaveHitObj_l6457c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    UnkWaveHitTarget_l6457c4* target;  // 0x10
};

struct UnkWaveHitRef_l6457c4 {
    UnkWaveHitObj_l6457c4* ptr;

    UnkWaveHitRef_l6457c4() : ptr(nullptr) {}
    ~UnkWaveHitRef_l6457c4() {
        if (UnkWaveHitObj_l6457c4* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkWaveHitVec_l6457c4 {
    f32 x, y, z;
    UnkWaveHitVec_l6457c4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkWaveHit_l6457c4 {
    UnkWaveHitRef_l6457c4 object;
    UnkWaveHitRef_l6457c4 field_0x8;
    s32 id;
    UnkWaveHitVec_l6457c4 point;
    UnkWaveHitVec_l6457c4 field_0x20;
    UnkWaveHitVec_l6457c4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkWaveHit_l6457c4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The hit query the sweep fills.
struct UnkWaveHitQuery_l6457c4 {
    void** vtable;
    UnkWaveHit_l6457c4 hit;
    bool field_0x50;

    UnkWaveHitQuery_l6457c4() {
        field_0x50 = false;
        vtable = g_unk_7101a23590 + 2;
    }
    ~UnkWaveHitQuery_l6457c4() { vtable = g_unk_7101a20ed8 + 2; }
};

// A circle shape on the stack.
struct UnkWaveCircle_l6457c4 {
    u64 storage[0x16];

    explicit UnkWaveCircle_l6457c4(f32 radius) {
        fn_7100d61664(this);
        fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(this), radius);
    }
    ~UnkWaveCircle_l6457c4() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

// The attack's tunable: the sweep length at +0x24.
struct UnkEnergyWaveTunable_l6457c4 {
    u8 pad_0x0[0x24];
    f32 sweep_length;  // 0x24
};
extern UnkEnergyWaveTunable_l6457c4 g_tunable_char_class_quetzoa_energy_wave_attack;

struct UnkWaveMask_l6457c4 {
    u8 pad_0x0[0x3cc];
    u32 mask;
};

struct UnkWaveOwner_l6457c4 {
    u8 pad_0x0[0x218];
    UnkWaveMask_l6457c4* flagged;  // 0x218
    u8 pad_0x220[0x20];
    UnkQuetzoaPart_l64b884* part;  // 0x240
};

struct UnkWaveAttack_l6457c4 {
    void** vtable;
    UnkWaveOwner_l6457c4* owner;  // 0x8
};

bool fn_71006457c4(UnkEnergyWaveAttack_ovb0102* attack, const UnkVec3_ovb0102* pos, const UnkVec3_ovb0102* dir) {
    UnkWaveAttack_l6457c4* self = reinterpret_cast<UnkWaveAttack_l6457c4*>(attack);
    const f32 sign = static_cast<f32>((dir->x > 0.0f) - (dir->x < 0.0f));
    const base::math::Vector3 start(pos->x + sign * 115.0f, pos->y + 20.0f, pos->z + 0.0f);

    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return false;
    bool result = false;
    UnkQuetzoaPart_l64b884* part = self->owner->part;
    UnkWaveMask_l6457c4* flagged = self->owner->flagged;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);
    if (part && flagged && tree) {
        const u32 mask = flagged->mask;
        UnkWaveHitQuery_l6457c4 query;
        const UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(start);
        UnkWaveCircle_l6457c4 circle(50.0f);
        const f32 length = g_tunable_char_class_quetzoa_energy_wave_attack.sweep_length;
        base::math::CVector2D delta;
        base::math::CVector2D aim;
        fn_710007b430(&aim, reinterpret_cast<const base::math::CVector3D*>(dir));
        delta = {length * aim.x, length * aim.y};

        bool hit = SweepShapeAgainstCollisionTree(tree, mask, reinterpret_cast<UnkShape*>(&circle),
                                                  reinterpret_cast<const UnkMtx44*>(&xf),
                                                  reinterpret_cast<const Vec2*>(&delta), &query, false);
        if (fn_710110c498(part))
            hit |= SweepShapeAgainstCollisionTree(fn_710110c498(part), mask, reinterpret_cast<UnkShape*>(&circle),
                                                  reinterpret_cast<const UnkMtx44*>(&xf),
                                                  reinterpret_cast<const Vec2*>(&delta), &query, false);
        if (hit) {
            if (UnkWaveHitObj_l6457c4* object = query.hit.object.ptr) {
                if (UnkWaveHitTarget_l6457c4* target = object->target)
                    result = (target->vf_0x58() & 0x10) != 0;
            }
        }
    }
    return result;
}
