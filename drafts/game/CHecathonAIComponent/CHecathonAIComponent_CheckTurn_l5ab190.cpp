// CHecathonAIComponent (unit 865): decides whether the actor may keep its current turn, from where
// the path's last two nodes project relative to the actor and which way the actor faces.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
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
};

inline CVector3D Position(const UnkHecathonActor* actor) {
    const base::math::Matrix44& m = actor->field_0x38;
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

// Squared distance, after projection to 2D, from a point to the actor's position.
inline f32 ProjectedDistSq(const UnkHecathonAI* self, const CVector3D* point) {
    CVector2D projected;
    fn_710007b430(&projected, point);
    CVector2D own;
    const CVector3D position = Position(self->field_0x30);
    fn_710007b430(&own, &position);
    return (projected.x - own.x) * (projected.x - own.x) +
           (projected.y - own.y) * (projected.y - own.y);
}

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

    const f32 firstDistSq = ProjectedDistSq(self, first->vf_0x18());
    const f32 lastDistSq = ProjectedDistSq(self, last->vf_0x18());

    const base::math::Matrix44& m = fn_710002614c(&self->field_0x30->field_0x38);
    const CVector3D forward{m.m[2], m.m[6], m.m[10]};
    const f32 facing = base::math::Dot(forward, CVector3D{1.0f, 0.0f, 0.0f});

    if (firstDistSq < lastDistSq) {
        if (!(facing < 0.0f))
            return true;
        if (!(self->field_0x30->field_0x38.m[3] < last->vf_0x18()->x) &&
            !(lastDistSq < self->field_0x147a0 * self->field_0x147a0))
            return true;
    } else {
        if (!(facing > 0.0f))
            return true;
        if (!(self->field_0x30->field_0x38.m[3] > last->vf_0x18()->x) &&
            !(lastDistSq < self->field_0x147a0 * self->field_0x147a0))
            return true;
    }
    return false;
}
