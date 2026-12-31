// Reads or writes one of an object's named settings, some of them on the actor it is attached
// to (position, angles). Unknown keys go to the base handler (fn_71010c4250).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "game/UnkComponent.h"
#include "base/global/CRntFile.h"
#include "game/UnkXformNode.h"

using namespace unk_prop;
using base::global::CRntFile;
using base::global::CRntString;

struct UnkActor_71010d3508 {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8(const base::math::Vector3* pos, bool flag);
    u8 unk_0x8[0x18];
    UnkXformNode node;
    u8 unk_0x130[0x24c];
    f32 field_0x37c;
    u8 unk_0x380[0x8];
    base::math::Vector3 field_0x388;

    void SetField37c(f32 value) { field_0x37c = value; }
    void SetField388(f32 x, f32 y, f32 z) {
        field_0x388.x = x;
        field_0x388.y = y;
        field_0x388.z = z;
    }

    // The translation column of the node's matrix.
    const f32* Matrix() const { return reinterpret_cast<const f32*>(node.xform_0x18); }
};

struct UnkObj_71010d3508 {
    u8 unk_0x0[0x30];
    UnkActor_71010d3508* actor;
    u8 unk_0x38[0x8];
    f32 field_0x40;
    u8 unk_0x44[0x14];
    f32 field_0x58;
    u8 unk_0x5c[0x20];
    f32 field_0x7c;
    u8 unk_0x80[0x4];
    base::math::Vector3 origin_pos;
    base::math::Vector3 origin_ang;
    u8 unk_0x9c[0x5d];
    bool field_0xf9;
    u8 unk_0xfa[0x6];
    f32 field_0x100;
    bool field_0x104;
};

bool CMovementComponent_HasOppositeSignToNamedEntity(UnkObj_71010d3508* self, const CRntString& name);

u32 CMovementComponent_ReadWriteProperty(UnkObj_71010d3508* self, UnkProp* p) {
    if (p->set && Is(p, GameManagerIdTable().field_0x10b8))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "f", &self->field_0x7c) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0x1528))
        return CRntFile_WriteFormat(p->stream, "b", self->field_0xf9) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0x12c0))
        return CRntFile_WriteFormat(p->stream, "b", self->field_0x104) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0x12c0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "b", &self->field_0x104) != 0;
    const f32* m = self->actor->Matrix();
    f32 x = m[3], y = m[7], z = m[11];
    base::math::Vector3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    if (!p->set && Is(p, GameManagerIdTable().field_0xcf0))
        return CRntFile_WriteFormat(p->stream, "v", &pos) != 0;
    if (IsName(p, CRntString("OriginPos")) && !p->set)
        return CRntFile_WriteFormat(p->stream, "o", &self->origin_pos) == 8;
    if (IsName(p, CRntString("OriginPos")) && p->set) {
        const base::math::Vector3* v;
        if (CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "o", &v) != 8)
            return false;
        self->origin_pos = *v;
        return true;
    }
    if (IsName(p, CRntString("OriginAng")) && !p->set)
        return CRntFile_WriteFormat(p->stream, "o", &self->origin_ang) == 8;
    if (IsName(p, CRntString("OriginAng")) && p->set) {
        const base::math::Vector3* v;
        if (CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "o", &v) != 8)
            return false;
        self->origin_ang = *v;
        return true;
    }
    if (!p->set && Is(p, GameManagerIdTable().field_0x15a0))
        return CRntFile_WriteFormat(p->stream, "f", (f64)self->field_0x100) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0x15a0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "f", &self->field_0x100) != 0;
    if (Is(p, GameManagerIdTable().field_0x1480) && p->set) {
        base::math::Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "fff", &v.x, &v.y, &v.z);
        self->actor->vf_0xd8(&v, true);
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x2038)) {
        f32 a, b, c, d;
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "ffff", &a, &b, &c, &d);
        self->actor->SetField37c(a);
        self->actor->SetField388(b, c, d);
        return true;
    }
    if (!p->set && Is(p, GameManagerIdTable().field_0xde0))
        return CRntFile_WriteFormat(p->stream, "f", (f64)self->field_0x40) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0x24b0))
        return CRntFile_WriteFormat(p->stream, "f", (f64)self->field_0x58) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0x1c50))
        return CRntFile_WriteFormat(p->stream, "f", (f64)(self->actor ? self->actor->Matrix()[3] : 0.0f)) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0x7a8))
        return CRntFile_WriteFormat(p->stream, "f",
                             (f64)(self->actor ? self->actor->node.GetAngle().y : 0.0f)) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0xde0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "f", &self->field_0x40) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0x24b0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "f", &self->field_0x58) != 0;
    if (Is(p, GameManagerIdTable().field_0xc30) && !p->set) {
        char buf[0x80];
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "s", buf);
        bool result = CMovementComponent_HasOppositeSignToNamedEntity(self, CRntString(buf));
        CRntFile_Seek(reinterpret_cast<CRntFile*>(p->stream), 0, 0);
        CRntFile_WriteFormat(p->stream, "b", result);
        return true;
    }
    // The base handler takes the component and the property record: the object's first 0x40
    // bytes are the component, UnkProp is the record.
    return fn_71010c4250(reinterpret_cast<UnkBaseComponent*>(self), reinterpret_cast<UnkComponentProp*>(p));
}
