// CCharClassFXSetMaterialPropertyTransitionEvent's unit: applies the event's colour (scaled by its intensity) to
// one named slot or every slot of an effect part through the material table, or hands the event to the effects
// component when the actor has no table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CFXComponent.h"
#include "game/CMaterialFXComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;
using base::math::CVector4D;

struct UnkFXComponent_lcc1790;
struct UnkFXComponent_ovb51;
struct UnkFXMessage_ovb51;
void fn_7101156238(UnkFXComponent_ovb51* self, UnkFXMessage_ovb51* msg);

// A material slot's two colour sets.
struct UnkMaterialSlots_lcc1790 {
    u8 pad_0x0[0x14c];
    CVector4D field_0x14c[10];
    u8 pad_0x1ec[0x54];
    CVector4D field_0x240[10];
};
static_assert(__builtin_offsetof(UnkMaterialSlots_lcc1790, field_0x240) == 0x240, "layout");

struct UnkMaterialPart_lcc1790 {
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
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual u32 SlotCount();                             // 0xf0
    virtual UnkMaterialSlots_lcc1790* Slot(u32 index);   // 0xf8
    virtual void vf_0x100();
    virtual bool FindSlot(u64 hash, u32* index);         // 0x108
};

struct UnkActor_lcc1790 {
    u8 pad_0x0[0x280];
    UnkFXComponent_lcc1790* field_0x280;
    UnkTable_926874* field_0x288;
};

struct UnkActorRef_lcc1790 {
    UnkActor_lcc1790* actor;
};

struct UnkEvent_lcc1790 {
    u8 pad_0x0[0x10];
    CStrId part;      // 0x10
    CStrId slot;      // 0x18
    u32 field_0x20;
    u32 field_0x24;
    CColor4F colour;  // 0x28
    f32 intensity;    // 0x38
    f32 fTime;        // 0x3c
};

static inline f32 NonNegative(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

// A colour with every component clamped to be non-negative.
static inline CColor4F NonNegative(const CColor4F& v) {
    CColor4F out;
    out.r = NonNegative(v.r);
    out.g = NonNegative(v.g);
    out.b = NonNegative(v.b);
    out.a = NonNegative(v.a);
    return out;
}

// The slot's colour of one kind; false for a kind with no colour set.
static inline CColor4F ToColour(const CVector4D& v) {
    return CColor4F(v.x, v.y, v.z, v.w);
}

// The slot's colour of the event's kind, made non-negative; left as it is for another kind.
static inline void ReadColour(const UnkMaterialSlots_lcc1790* slots, const UnkEvent_lcc1790* event, CColor4F* out) {
    switch (event->field_0x24) {
    case 0:
        *out = NonNegative(ToColour(slots->field_0x240[event->field_0x20]));
        break;
    case 1:
        *out = NonNegative(ToColour(slots->field_0x14c[event->field_0x20]));
        break;
    }
}

// A slot's key in the material table.
struct UnkMaterialKey_lcc1790 {
    u64 field_0x0;
    CStrId part;  // 0x8
    u32 index;    // 0x10
    u32 field_0x14;

    UnkMaterialKey_lcc1790(CStrId name, u32 i) : field_0x0(0), part(name), index(i), field_0x14(0) {}

    operator const UnkKey&() const { return reinterpret_cast<const UnkKey&>(*this); }
};

void fn_7100cc1790(UnkEvent_lcc1790* self, UnkActorRef_lcc1790* ref) {
    UnkActor_lcc1790* actor = ref->actor;
    if (!actor)
        return;
    UnkTable_926874* table = actor->field_0x288;
    UnkFXComponent_lcc1790* fx = actor->field_0x280;
    if (fx && table) {
        UnkMaterialPart_lcc1790* part = reinterpret_cast<UnkMaterialPart_lcc1790*>(
            fn_7101152b90(reinterpret_cast<UnkWorld*>(fx), self->part.data->Key()));
        if (!part)
            return;

        CColor4F target = NonNegative(CColor4F(self->colour.r * self->intensity, self->colour.g * self->intensity,
                                               self->colour.b * self->intensity, self->colour.a));

        if (self->slot.data->string.length) {
            u32 index = -1;
            if (!part->FindSlot(self->slot.data->Key(), &index))
                return;
            UnkMaterialSlots_lcc1790* slots = part->Slot(index);
            CColor4F current(0.0f, 0.0f, 0.0f, 1.0f);
            ReadColour(slots, self, &current);
            fn_7100926874(table, UnkMaterialKey_lcc1790(self->part, index), self->field_0x20,
                          fn_7100030878(&current), fn_7100030878(&target), self->field_0x24, self->fTime, 0);
            return;
        }

        for (u32 i = 0; i < part->SlotCount(); ++i) {
            UnkMaterialSlots_lcc1790* slots = part->Slot(i);
            if (!slots)
                continue;
            CColor4F current(0.0f, 0.0f, 0.0f, 1.0f);
            ReadColour(slots, self, &current);
            fn_7100926874(table, UnkMaterialKey_lcc1790(self->part, i), self->field_0x20,
                          fn_7100030878(&current), fn_7100030878(&target), self->field_0x24, self->fTime, 0);
        }
        return;
    }
    if (fx)
        fn_7101156238(reinterpret_cast<UnkFXComponent_ovb51*>(fx), reinterpret_cast<UnkFXMessage_ovb51*>(self));
}
