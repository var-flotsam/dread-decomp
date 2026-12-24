// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct Unk1_71002121b8 {
    float x; // 0x0
    float y; // 0x4
    float z; // 0x8
    Unk1_71002121b8() {}
    Unk1_71002121b8(const Unk1_71002121b8& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Unk0_71002121b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28(const Unk1_71002121b8& v);
    virtual void vf_0x30(const Unk1_71002121b8& v);
    virtual Unk1_71002121b8 vf_0x38();
    virtual Unk1_71002121b8 vf_0x40();
    virtual Unk1_71002121b8 vf_0x48();
};

// Scales the bounding box about its center by `scale`.
void fn_71002121b8(Unk0_71002121b8* self, const Unk1_71002121b8* scale) {
    Unk1_71002121b8 center = self->vf_0x48();
    Unk1_71002121b8 mn = self->vf_0x38();
    Unk1_71002121b8 mx = self->vf_0x40();
    mn.x = center.x + (mn.x - center.x) * scale->x;
    mn.y = center.y + (mn.y - center.y) * scale->y;
    mn.z = center.z + (mn.z - center.z) * scale->z;
    mx.x = center.x + (mx.x - center.x) * scale->x;
    mx.y = center.y + (mx.y - center.y) * scale->y;
    mx.z = center.z + (mx.z - center.z) * scale->z;
    self->vf_0x30(mx);
    self->vf_0x28(mn);
}
