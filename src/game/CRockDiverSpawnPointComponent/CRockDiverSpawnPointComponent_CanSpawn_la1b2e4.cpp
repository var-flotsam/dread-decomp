// CRockDiverSpawnPointComponent unit: whether the spawn point fires now. The player is in the inner area away
// from the spawn position, or, once armed, still in the outer one; leaving disarms it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CSpawnPointComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2704.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkQuetzoaArea_A3_b75 {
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
    virtual bool vf_0x50(const base::math::CVector2D* point);  // whether the area holds the point
};
UnkQuetzoaArea_A3_b75* fn_7101127a14(void* spawn_point);

extern f32 g_unk_7101a8ca68;  // the closest the player may be to the spawn position

struct UnkRockDiverSpawn_la1b2e4 : CSpawnPointComponent {
    bool armed;  // 0x3b8
    u8 pad_0x3b9[3];
    f32 delay;  // 0x3bc
    u8 pad_0x3c0[4];
    CVector3D position;  // 0x3c4
};
static_assert(__builtin_offsetof(UnkRockDiverSpawn_la1b2e4, position) == 0x3c4, "layout");

static inline CVector3D Position(const UnkActor* actor) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    return {x, y, z};
}

inline bool Holds(UnkQuetzoaArea_A3_b75* area, const UnkActor* player) {
    CVector2D point;
    CVector3D position = Position(player);
    fn_710007b430(&point, &position);
    return area->vf_0x50(&point);
}

inline bool FarFrom(const UnkActor* player, const CVector3D& position) {
    CVector3D from = Position(player);
    f32 dx = from.x - position.x;
    f32 dy = from.y - position.y;
    f32 dz = from.z - position.z;
    return !(dx * dx + dy * dy + dz * dz < g_unk_7101a8ca68 * g_unk_7101a8ca68);
}

bool fn_7100a1b2e4(UnkRockDiverSpawn_la1b2e4* self, f32 time) {
    bool ready = fn_710112a558(self, time);
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    UnkQuetzoaArea_A3_b75* inner = fn_7101127964(self);
    UnkQuetzoaArea_A3_b75* outer = fn_7101127a14(self);
    bool arms = false;
    if (inner) {
        if (Holds(inner, player)) {
            if (FarFrom(player, self->position)) {
                if (!ready)
                    return false;
                arms = true;
            }
        } else if (outer && self->armed && Holds(outer, player)) {
            if (!ready)
                return false;
            arms = true;
        }
    }
    if (!arms) {
        self->armed = false;
        return false;
    }
    if (self->delay > 0.0f || fn_7100df5740(g_unk_7101d47310))
        return false;
    self->armed = true;
    return true;
}
