// CHecathonAIComponent (unit 865): decides whether the actor may keep its current turn, from where
// the path's last two nodes project relative to the actor and which way the actor faces.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkHecathonPathNode {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* vf_0x18();
    virtual void vf_0x20();
    virtual s32 vf_0x28();
    virtual UnkHecathonPathNode* vf_0x30(s32 index);
};

struct UnkHecathonPath {
    u8 pad_0x0[0x30];
    UnkHecathonPathNode field_0x30;
};

struct UnkHecathonPathHolder {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 field_0x8;
    UnkHecathonPath* field_0x10;

    UnkHecathonPathNode* Nodes() {
        UnkHecathonPathNode* nodes = &field_0x10->field_0x30;
        if (field_0x8 == 0)
            vf_0x10();
        return nodes;
    }
};

struct UnkHecathonActor {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* field_0x220;
};

struct UnkHecathonAI {
    u8 pad_0x0[0x30];
    UnkHecathonActor* field_0x30;
    u8 pad_0x38[0x14768];
    f32 field_0x147a0;
    u8 pad_0x147a4[0x34];
    UnkHecathonPathHolder* field_0x147d8;

    // Squared distance, after projection to 2D, from a point to the actor's position.
    f32 ProjectedDistSq(const CVector3D* point) {
        CVector2D projected;
        CVector2D own;
        fn_710007b430(&projected, point);
        const base::math::Matrix44& m = field_0x30->field_0x38;
        CVector3D pos;
        pos.x = m.m[3];
        pos.y = m.m[7];
        pos.z = m.m[11];
        fn_710007b430(&own, &pos);
        f32 dx = projected.x - own.x;
        f32 dy = projected.y - own.y;
        return dx * dx + dy * dy;
    }
};

bool fn_71005ab190(UnkHecathonAI* self) {
    UnkAnimationComponent* anim = self->field_0x30->field_0x220;
    if (!anim || !fn_710117b348(anim, fn_7100d2b3a8()) || fn_710117b348(anim, fn_7100c50d58()))
        return true;

    // Without a holder the original takes the node list of a null path (address 0x30).
    UnkHecathonPathHolder* holder = self->field_0x147d8;
    UnkHecathonPath* none = nullptr;
    UnkHecathonPathNode* nodes = holder ? holder->Nodes() : &none->field_0x30;

    UnkHecathonPathNode* first = nodes->vf_0x30(0)->vf_0x30(0);
    UnkHecathonPathNode* list = nodes->vf_0x30(0);
    s32 count = nodes->vf_0x30(0)->vf_0x28();
    UnkHecathonPathNode* last = list->vf_0x30(count - 1);

    f32 firstDistSq = self->ProjectedDistSq(first->vf_0x18());
    f32 lastDistSq = self->ProjectedDistSq(last->vf_0x18());

    const base::math::Matrix44& m = fn_710002614c(&self->field_0x30->field_0x38);
    f32 facing = m.m[2] * 1.0f + m.m[6] * 0.0f + m.m[10] * 0.0f;

    bool passed;
    if (firstDistSq < lastDistSq) {
        if (!(facing < 0.0f))
            return true;
        f32 x = self->field_0x30->field_0x38.m[3];
        passed = x < last->vf_0x18()->x;
    } else {
        if (!(facing > 0.0f))
            return true;
        f32 x = self->field_0x30->field_0x38.m[3];
        passed = x > last->vf_0x18()->x;
    }
    if (passed)
        return false;
    f32 radius = self->field_0x147a0;
    return !(lastDistSq < radius * radius);
}
