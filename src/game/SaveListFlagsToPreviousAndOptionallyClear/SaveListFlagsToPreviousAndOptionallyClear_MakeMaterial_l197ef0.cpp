// Unit 218 (tools/tu_map.py): makes the material a definition asks for: loads the template its name starts with (or
// "error"), binds the up to three textures it names, and copies its colours and settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU211.h"
#include "game/UnkTU228.h"
#include "game/UnkTU239.h"
#include "game/UnkTU27.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::Vector3;
using base::math::CVector4D;

struct UnkMaterial;
void fn_71001a8d38(void* target, u32 index, void* value, u32 flag);
void fn_71001a76cc(UnkMaterial* self, f32 time);

// A name built in place, or the first `length` characters of a text.
struct UnkMaterialName_l197ef0 : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    explicit UnkMaterialName_l197ef0(const char* text) { CRntString_AssignCString(Str(), text); }
    UnkMaterialName_l197ef0(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }

    const char* Text() const { return Str()->data ? Str()->data : g_empty_text; }
};

struct UnkTextureDef_l197ef0 {
    const char* name;
    void** slot;
};

struct UnkMaterialDef_l197ef0 {
    const char* name;  // 0x0
    u8 pad_0x8[0x14];
    u32 field_0x1c;
    u8 pad_0x20[0x48];
    CVector4D colors[10];               // 0x68
    u8 pad_0x108[0x28];
    UnkTextureDef_l197ef0 textures[3];  // 0x130
    u32 field_0x160;
    u8 pad_0x164;
    u8 field_0x165;
    u8 field_0x166;
    u8 field_0x167;
    u8 pad_0x168[0x4];
    u32 field_0x16c;
    u32 field_0x170;
    u8 pad_0x174[0x4];
    u32 kind;  // 0x178
    u8 pad_0x17c[0x4];
    Vector3 field_0x180;
};
static_assert(__builtin_offsetof(UnkMaterialDef_l197ef0, textures) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkMaterialDef_l197ef0, field_0x180) == 0x180, "layout");

struct UnkMaterialDefRef_l197ef0 {
    const UnkMaterialDef_l197ef0* ptr;
};

struct UnkShaderConst_l197ef0 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkMadeMaterial_l197ef0 {
    u8 pad_0x0[0x18];
    u32 kind;  // 0x18
    s32 field_0x1c;
    u8 pad_0x20[0x10];
    bool field_0x30;
    u8 pad_0x31[0x3];
    Vector3 field_0x34;
    u8 pad_0x40[0x8];
    u32 field_0x48;
    u8 pad_0x4c[0x34];
    u8 field_0x80;
    u8 pad_0x81[0x3];
    u32 field_0x84;
    u8 pad_0x88[0x20];
    u8 field_0xa8;
    u8 field_0xa9;
    u8 pad_0xaa[0x2];
    u32 field_0xac;
    u8 pad_0xb0[0x9c];
    CVector4D colors[10];  // 0x14c
    u8 pad_0x1ec[0x4];
    UnkShaderConst_l197ef0* constants[10];  // 0x1f0

    void SetColor(u32 i, const CVector4D& color) {
        fn_710007b518(&colors[i], &color);
        if (constants[i])
            *constants[i]->value = color;
    }
};
static_assert(__builtin_offsetof(UnkMadeMaterial_l197ef0, colors) == 0x14c, "layout");
static_assert(__builtin_offsetof(UnkMadeMaterial_l197ef0, constants) == 0x1f0, "layout");

struct UnkMaterialOwner_l197ef0 {
    u8 pad_0x0[0x10];
    u8* field_0x10;
    u8 pad_0x18[0x40];
    CRntVector<UnkResRef> resources;  // 0x58
};
static_assert(__builtin_offsetof(UnkMaterialOwner_l197ef0, resources) == 0x58, "layout");

// Appends a reference (the array grows out of line; no room even then hangs, as in the original).
inline void Append_l197ef0(CRntVector<UnkResRef>& vector, const UnkResRef& value) {
    u32 n = vector.count;
    u32 capacity = vector.capacity;
    if (capacity <= n && vector.step != 0)
        capacity = (n / vector.step + 1) * vector.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_71000231f4(reinterpret_cast<CRntVector<u8>*>(&vector), capacity);
    UnkResRef* slot = new (&vector.data[vector.count]) UnkResRef();
    *slot = value;
    ++vector.count;
}

// The id's text, counting the read.
inline const CRntString* UseText_l197ef0(const CStrId& id) {
    ++id.data->reads;
    return &id.data->String();
}


UnkMadeMaterial_l197ef0* fn_7100197ef0(UnkMaterialOwner_l197ef0* self, const UnkMaterialDefRef_l197ef0* def) {
    UnkMaterialName_l197ef0 name(def->ptr->name);
    s32 end = CRntString_FindChar(name.Str(), '_', 3);
    u32 length = end == -1 ? name.Str()->length : end;
    CRntString_Assign(name.Str(), UnkMaterialName_l197ef0(name.Str()->data, length).Str());
    CFilePathStrId path(name.Text(), true);
    UnkMadeMaterial_l197ef0* material =
        reinterpret_cast<UnkMadeMaterial_l197ef0*>(fn_710019ffe8(g_unk_716e352450, &path, false));
    if (material) {
        CStrId names[3];
        names[0].ReleaseAndTake(CStrId(def->ptr->textures[0].name, true));
        names[1].ReleaseAndTake(CStrId(def->ptr->textures[1].name, true));
        names[2].ReleaseAndTake(CStrId(def->ptr->textures[2].name, true));
        void** slots[3] = {def->ptr->textures[0].slot, def->ptr->textures[1].slot, def->ptr->textures[2].slot};
        const CStrId& extension = g_unk_716e4540f8.extensions.data[0];
        for (u32 i = 0; i < 3; ++i) {
            if (names[i].data == &g_string_pool->empty || !slots[i])
                continue;
            alignas(CFilePathStrId) u8 storage[sizeof(CFilePathStrId)];
            CFilePathStrId& texture = reinterpret_cast<CFilePathStrId&>(storage);
            fn_710001a270(&texture, CRntString_ConcatCString(UseText_l197ef0(names[i]), extension.Text()), true);
            {
                UnkResKey key(g_unk_716e4540f8.name, texture);
                UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, self->field_0x10 + 0x18);
                if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
                    UnkResRef resource = fn_71000ead80(g_unk_7101d472f8, &found, 1, nullptr);
                    if (resource.ptr) {
                        *slots[i] = fn_71001b363c(reinterpret_cast<UnkCountedObject259*>(resource.ptr));
                        fn_71001a8d38(material, i, slots[i], 1);
                        Append_l197ef0(self->resources, resource);
                    }
                }
            }
            texture.~CFilePathStrId();
        }
        material->field_0x30 = def->ptr->kind != 1 && def->ptr->kind != 0x10;
        material->field_0x80 = def->ptr->field_0x165;
        material->field_0x84 = def->ptr->field_0x16c;
        Vector3 value = def->ptr->field_0x180;
        material->field_0x34 = value;
        material->SetColor(0, def->ptr->colors[0]);
        material->SetColor(1, def->ptr->colors[1]);
        material->SetColor(2, def->ptr->colors[2]);
        material->SetColor(3, def->ptr->colors[3]);
        material->SetColor(4, def->ptr->colors[4]);
        material->SetColor(5, def->ptr->colors[5]);
        material->SetColor(6, def->ptr->colors[6]);
        material->SetColor(7, def->ptr->colors[7]);
        material->SetColor(8, def->ptr->colors[8]);
        material->SetColor(9, def->ptr->colors[9]);
        material->field_0x48 = def->ptr->field_0x1c;
        material->field_0xac = def->ptr->field_0x170;
        material->field_0xa8 = def->ptr->field_0x166;
        material->field_0xa9 = def->ptr->field_0x167;
        if (def->ptr->field_0x160 != 0)
            material->field_0x1c = def->ptr->field_0x160 + material->field_0x1c - 1;
        material->kind = def->ptr->kind;
    } else {
        CFilePathStrId error("error", true);
        material = reinterpret_cast<UnkMadeMaterial_l197ef0*>(fn_710019ffe8(g_unk_716e352450, &error, false));
    }
    fn_71001a76cc(reinterpret_cast<UnkMaterial*>(material), 0.0f);
    return material;
}
