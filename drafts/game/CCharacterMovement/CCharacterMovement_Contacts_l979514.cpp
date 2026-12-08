// CCharacterMovement unit: for every floor-or-wall contact whose object has the wanted flags, keeps a timed
// weak reference (fn_7100979144) to it when another contact's object differs and its normal points
// another way. Names and layouts are placeholders.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCharacterMovement_ovb0021;

void fn_7100979144(UnkCharacterMovement_ovb0021* self, UnkWeakTarget* target, f32 time);

// The contacted object, seen through the slot that reports its collision flags.
struct UnkFlaggedTarget_l979514 {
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

#pragma pack(push, 4)
struct UnkContact_l979514 {
    WeakHandle* handle;  // 0x0
    u8 pad_0x8[0x18];
    f32 normal_x;  // 0x20
    f32 normal_y;  // 0x24
    f32 normal_z;  // 0x28
    u8 pad_0x2c[0x1c];

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
    u32 Flags() const { return reinterpret_cast<UnkFlaggedTarget_l979514*>(handle->target)->vf_0x58(); }
};

struct UnkContactList_l979514 {
    u32 count;
    UnkContact_l979514 items[1];  // count entries
};
#pragma pack(pop)

static_assert(sizeof(UnkContact_l979514) == 0x48, "contact size");
static_assert(__builtin_offsetof(UnkContactList_l979514, items) == 4, "items offset");

struct UnkCharacterMovement_l979514 {
    u8 pad_0x0[0x3a8];
    bool field_0x3a8;
};

void fn_7100979514(UnkCharacterMovement_l979514* self, UnkContactList_l979514* list) {
    if (list->count < 2)
        return;
    for (UnkContact_l979514* e = list->items; e != list->items + list->count; ++e) {
        u32 mask = self->field_0x3a8 ? 0x40 : 0x240;
        if (!(e->Flags() & mask))
            continue;
        if (e->normal_y > 0.0f)
            continue;
        for (UnkContact_l979514* f = list->items; f != list->items + list->count; ++f) {
            if (e->Target() == f->Target())
                continue;
            if (!((e->Flags() | f->Flags()) & 0x21b))
                continue;
            f32 dot = e->normal_x * f->normal_x + e->normal_y * f->normal_y + e->normal_z * f->normal_z;
            if (dot < 0.9999999f)
                fn_7100979144(reinterpret_cast<UnkCharacterMovement_ovb0021*>(self), e->Target(), 0.05f);
        }
    }
}
