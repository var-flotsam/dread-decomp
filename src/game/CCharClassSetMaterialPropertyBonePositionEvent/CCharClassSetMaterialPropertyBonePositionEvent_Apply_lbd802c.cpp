// CCharClassSetMaterialPropertyBonePositionEvent's unit (tools/tu_map.py unit 1854): finds the target actor
// (the event's own when it names none), reads the named bone's position and writes it, with the event's source and
// target alpha (for the one named material the target alpha twice), into the target's material table: the entry of
// the one named material, or of every material of the part.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "game/CFXComponent.h"
#include "game/CMaterialFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU218.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::CVector4D;

struct UnkBoneOwner;
bool fn_71001c17e4(UnkBoneOwner* self, const u64* id, base::math::Matrix44* out);

// The table's key (its UnkKey) for a material of the model, or of one of its parts.
struct UnkMaterialKey_lbd802c {
    u64 field_0x0;
    CStrId part;  // 0x8
    u32 index;    // 0x10
    u32 field_0x14;

    explicit UnkMaterialKey_lbd802c(u32 i) : field_0x0(0), part(CStrId::Empty()), index(i), field_0x14(1) {}
    UnkMaterialKey_lbd802c(CStrId name, u32 i) : field_0x0(0), part(name), index(i), field_0x14(0) {}

    operator const UnkKey&() const { return reinterpret_cast<const UnkKey&>(*this); }
};

struct UnkMaterialList_lbd802c {
    u8 pad_0x0[0x2c];
    u32 count;  // 0x2c
};

struct UnkModel_lbd802c {
    u8 pad_0x0[0x78];
    UnkMaterialList_lbd802c* materials;  // 0x78
};

struct UnkShape_lbd802c {
    u8 pad_0x0[0x138];
    UnkModel_lbd802c* model;  // 0x138
};

struct UnkActorSub_lbd802c {
    u8 pad_0x0[0x50];
    UnkShape_lbd802c* shape;  // 0x50
};

struct UnkActor_lbd802c {
    u8 pad_0x0[0x228];
    UnkActorSub_lbd802c* field_0x228;
    u8 pad_0x230[0x50];
    UnkWorld* parts;              // 0x280
    UnkTable_926874* materials;  // 0x288
};

struct UnkPartVtable_lbd802c {
    u8 pad_0x0[0xf0];
    u32 (*vf_0xf0)(UnkPart* self);  // how many materials the part has
    u8 pad_0xf8[0x10];
    bool (*vf_0x108)(UnkPart* self, u64 name, u32* index);  // finds a material by name
};

static inline const UnkPartVtable_lbd802c* Vtable_lbd802c(UnkPart* part) {
    return *reinterpret_cast<UnkPartVtable_lbd802c**>(part);
}

struct UnkGuiRoot_lbd802c {
    u8 pad_0x0[0x58];
    void* field_0x58;
};

struct UnkActorRef_lbd802c {
    UnkActor_lbd802c* actor;
};

struct UnkBonePositionEvent_lbd802c {
    u8 pad_0x0[0x10];
    CStrId bone;      // 0x10
    CStrId target;    // 0x18
    CStrId part;      // 0x20
    CStrId material;  // 0x28
    u32 field_0x30;
    u32 field_0x34;
    f32 field_0x38;  // the first value's w
    f32 field_0x3c;  // the second value's w
    f32 fTime;       // 0x40
    bool field_0x44;
};

inline bool IsEmpty_lbd802c(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

static inline CVector3D Translation_lbd802c(const base::math::Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

static inline CVector4D WithW_lbd802c(const CVector3D& v, f32 w) {
    return CVector4D{v.x, v.y, v.z, w};
}

// The transform of the model's bone of that name: its own, or the one it follows.
inline bool GetFollowedBone_lbd802c(UnkShape_lbd802c* shape, const CStrId& id, base::math::Matrix44* out) {
    u64 name = id.data->Key();
    return fn_71001c17e4(reinterpret_cast<UnkBoneOwner*>(shape->model), &name, out);
}

inline bool GetBone_lbd802c(UnkShape_lbd802c* shape, const u64& name, base::math::Matrix44* out) {
    return fn_71001c1694(reinterpret_cast<char*>(shape->model), &name, out->m);
}

inline bool GetSlotColour_lbd802c(UnkShape_lbd802c* shape, u32 index, u32 slot, base::color::CColor4F* out, u32 mode) {
    return fn_71001c287c(shape->model, index, slot, reinterpret_cast<CVector4D*>(out), mode);
}

// The model's material of that name.
static inline bool FindMaterial_lbd802c(UnkShape_lbd802c* shape, const u64& name, u32* index) {
    return fn_7100199d88(shape->model->materials, &name, index);
}

static inline void* FindObject_lbd802c(UnkGameManager* manager, const CStrId& name, u32 flags_value) {
    u64 id;
    alignas(8) u32 flags;
    u32 value = flags_value;
    id = name.data->Key();
    flags = value;
    return fn_7100deba8c(manager, &id, &flags);
}

// The actor of that name: through the GUI root when it has one, else through the game manager.
static inline UnkActor_lbd802c* FindActor_lbd802c(const CStrId& name) {
    UnkGuiRoot_lbd802c* gui = static_cast<UnkGuiRoot_lbd802c*>(g_unk_7101d47330);
    if (gui->field_0x58)
        return static_cast<UnkActor_lbd802c*>(fn_71011986a8(gui, &name));
    return static_cast<UnkActor_lbd802c*>(FindObject_lbd802c(g_unk_7101d47310, name, g_unk_71727bebb8));
}

void fn_7100bd802c(UnkBonePositionEvent_lbd802c* self, UnkActorRef_lbd802c* ref) {
    UnkActor_lbd802c* actor = ref->actor;
    if (!actor)
        return;
    UnkActor_lbd802c* target = IsEmpty_lbd802c(self->target) ? actor : FindActor_lbd802c(self->target);
    if (!target)
        return;

    UnkActorSub_lbd802c* sub = actor->field_0x228;
    UnkTable_926874* table = target->materials;
    if (!sub || !table)
        return;
    UnkActorSub_lbd802c* target_sub = target->field_0x228;
    UnkWorld* parts = target->parts;
    bool whole = IsEmpty_lbd802c(self->part);
    if (!((target_sub && whole && target_sub->shape) || (parts && !whole)))
        return;

    UnkShape_lbd802c* shape = sub->shape;
    u32 count;
    if (!whole) {
        UnkPart* part = fn_7101152b90(parts, self->part.data->Key());
        count = part ? Vtable_lbd802c(part)->vf_0xf0(part) : 0;
    } else {
        count = target_sub->shape->model->materials->count;
    }
    if (!shape)
        return;

    base::math::Matrix44 bone;
    for (int i = 0; i < 16; i++)
        bone.m[i] = 0.0f;
    bone.m[15] = 1.0f;
    bone.m[10] = 1.0f;
    bone.m[5] = 1.0f;
    bone.m[0] = 1.0f;
    if (!(self->field_0x44 ? GetFollowedBone_lbd802c(shape, self->bone, &bone)
                           : GetBone_lbd802c(shape, self->bone.data->Key(), &bone)))
        return;
    CVector3D position = Translation_lbd802c(bone);
    CVector4D from = WithW_lbd802c(position, self->field_0x38);
    CVector4D to = WithW_lbd802c(position, self->field_0x3c);

    if (self->material.data->String().length == 0) {
        for (u32 i = 0; i < count; ++i) {
            if (!IsEmpty_lbd802c(self->part))
                fn_7100926874(table, UnkMaterialKey_lbd802c(self->part, i), self->field_0x30, from, to, self->field_0x34, 0,
                              self->fTime);
            else
                fn_7100926874(table, UnkMaterialKey_lbd802c(i), self->field_0x30, from, to,
                              self->field_0x34, 0, self->fTime);
        }
    } else {
        u32 index = -1;
        if (UnkPart* part = fn_7101152b90(parts, self->part.data->Key())) {
            u64 name = self->material.data->Key();
            if (!Vtable_lbd802c(part)->vf_0x108(part, name, &index))
                return;
        } else {
            if (!FindMaterial_lbd802c(target_sub->shape, self->material.data->Key(), &index))
                return;
        }
        base::color::CColor4F colour(1.0f, 1.0f, 1.0f, 1.0f);
        GetSlotColour_lbd802c(shape, index, self->field_0x30, &colour, self->field_0x34);
        if (!IsEmpty_lbd802c(self->part))
            fn_7100926874(table, UnkMaterialKey_lbd802c(self->part, index), self->field_0x30, to, to, self->field_0x34, 0,
                          self->fTime);
        else
            fn_7100926874(table, UnkMaterialKey_lbd802c(index), self->field_0x30, to, to,
                          self->field_0x34, 0, self->fTime);
    }
}
