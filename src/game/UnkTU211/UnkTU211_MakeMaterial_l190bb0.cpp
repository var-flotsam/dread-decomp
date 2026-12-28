// Unit 211 (the effect resource set of UnkUnit211_Ctor_A1_b70.cpp): makes the material a definition asks for:
// takes the shared material its name's prefix picks, loads the definition's textures into it, then copies its
// colours and render state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU211.h"
#include "game/UnkTU228.h"
#include "game/UnkTU239.h"
#include "game/UnkTU27.h"
#include "game/UnkTU57.h"
#include "types.h"
#include "../../game_aca57c/UnkBufferString.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::FilePathStrIdBase;
using base::math::CVector4D;

struct UnkMaterial;

void fn_71001a76cc(UnkMaterial* self, f32 time);
void fn_71001a8d38(void* target, u32 index, void* value, u32 flag);

using UnkNameText_l190bb0 = UnkBufferString<0x80, g_unk_7101a1b750>;

// The first `length` characters of a text.
struct UnkNamePrefix_l190bb0 : UnkNameText_l190bb0 {
    UnkNamePrefix_l190bb0(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }
};

// A file-path id built from a string, released as CFilePathStrId is.
struct UnkPathFromString_l190bb0 : FilePathStrIdBase {
    explicit UnkPathFromString_l190bb0(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkPathFromString_l190bb0() { Id().~CFilePathStrId(); }
    CFilePathStrId& Id() { return static_cast<CFilePathStrId&>(static_cast<FilePathStrIdBase&>(*this)); }
};

// ---- The definition ----------------------------------------------------------------------------

// What a texture slot of the material is set from: the texture's address, then the sampler's state.
struct UnkTextureSlot_l190bb0 {
    void* address;
    u8 pad_0x8[0x18];
};

struct UnkTextureDef_l190bb0 {
    const char* name;
    UnkTextureSlot_l190bb0* slot;
};

// Three floats, copied as a pair and one.
struct __attribute__((packed, aligned(4))) UnkVec3_l190bb0 {
    u64 xy;
    u32 z;
};
static_assert(sizeof(UnkVec3_l190bb0) == 0xc, "layout");

struct UnkMaterialDef_l190bb0 {
    const char* name;
    u8 pad_0x8[0x1c - 0x8];
    u32 blend;
    u8 pad_0x20[0x68 - 0x20];
    CVector4D colors[10];
    u8 pad_0x108[0x130 - 0x108];
    UnkTextureDef_l190bb0 textures[3];
    u32 layer;
    u8 pad_0x164;
    u8 field_0x165;
    u8 field_0x166;
    u8 field_0x167;
    u8 pad_0x168[4];
    u32 field_0x16c;
    u32 field_0x170;
    u32 field_0x174;
    u32 kind;
    u8 pad_0x17c[4];
    UnkVec3_l190bb0 offset;
};
static_assert(__builtin_offsetof(UnkMaterialDef_l190bb0, textures) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkMaterialDef_l190bb0, offset) == 0x180, "layout");

struct UnkMaterialSource_l190bb0 {
    const UnkMaterialDef_l190bb0* def;
};

// ---- The material ----------------------------------------------------------------------------------

// A named block of the material's values.
struct UnkValueBlock_l190bb0 {
    u8 pad_0x0[0x30];
    CVector4D* values;
};

struct UnkMaterial_l190bb0 {
    u8 pad_0x0[0x10];
    CStrId name;
    u8 pad_0x18[4];
    u32 layer;
    u8 pad_0x20[0x30 - 0x20];
    bool field_0x30;
    UnkVec3_l190bb0 offset;
    u8 pad_0x40[8];
    u32 blend;
    u8 pad_0x4c[0x80 - 0x4c];
    u8 field_0x80;
    u32 field_0x84;
    u8 pad_0x88[0xa8 - 0x88];
    u8 field_0xa8;
    u8 field_0xa9;
    u32 field_0xac;
    u8 pad_0xb0[0x14c - 0xb0];
    CVector4D colors[10];
    u8 pad_0x1ec[4];
    UnkValueBlock_l190bb0* color_blocks[10];
    u8 pad_0x240[0x3a0 - 0x240];
    u32 field_0x3a0;

    void SetColor(u32 index, const CVector4D& color) {
        fn_710007b518(&colors[index], &color);
        if (UnkValueBlock_l190bb0* block = color_blocks[index])
            *block->values = color;
    }
};
static_assert(__builtin_offsetof(UnkMaterial_l190bb0, offset) == 0x34, "layout");
static_assert(__builtin_offsetof(UnkMaterial_l190bb0, colors) == 0x14c, "layout");
static_assert(__builtin_offsetof(UnkMaterial_l190bb0, color_blocks) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkMaterial_l190bb0, field_0x3a0) == 0x3a0, "layout");

// ---- The set ----------------------------------------------------------------------------------------

// Values by name, held by pointer.
struct UnkValueMap_l190bb0 : CRntDictionary<CStrId, const f32*> {
    // The key's value or null, with the bucket vector's bounds check (the assertion of its operator[]).
    const f32* FindChecked(const CStrId& key) const {
        TNode* const* bucket = nullptr;
        if (buckets.count != 0) {
            u32 index = key.Hash() % buckets.capacity;
            if (buckets.count <= index)
                __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
            bucket = buckets.data + index;
        }
        if (!bucket)
            return nullptr;
        for (TNode* node = *bucket; node; node = node->bucket_next)
            if (node->key == key)
                return node->value;
        return nullptr;
    }
};

struct UnkEffectSet_l190bb0 {
    u8 pad_0x0[0x10];
    u8* field_0x10;
    u8 pad_0x18[0x48 - 0x18];
    CRntVector<UnkResRef> textures;
    u8 pad_0x70[0x210 - 0x70];
    UnkValueMap_l190bb0 values;
};
static_assert(__builtin_offsetof(UnkEffectSet_l190bb0, textures) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkEffectSet_l190bb0, values) == 0x210, "layout");

// Appends a reference (the array grows out of line; no room even then hangs, as in the original).
static inline void Append(CRntVector<UnkResRef>& vector, const UnkResRef& value) {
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

UnkDecalResource* fn_7100190bb0(UnkEffectSet_l190bb0* self, const UnkMaterialSource_l190bb0* source) {
    UnkNameText_l190bb0 name(source->def->name);
    s32 end = CRntString_FindChar(name.Str(), '_', 3);
    u32 length = end == -1 ? name.Str()->length : end;
    CRntString_Assign(name.Str(), UnkNamePrefix_l190bb0(name.Str()->data, length).Str());

    CFilePathStrId path(name.Str()->data ? name.Str()->data : g_empty_text, true);
    UnkDecalResource* resource = fn_710019ffe8(g_unk_716e352450, &path, false);
    if (!resource) {
        const CFilePathStrId fallback("mp_fxmtl00", true);
        resource = fn_710019ffe8(g_unk_716e352450, &fallback, false);
    }
    UnkMaterial_l190bb0* material = reinterpret_cast<UnkMaterial_l190bb0*>(resource);
    {
        const CStrId id(source->def->name, true);
        material->name = id;
    }

    {
        CStrId names[3];
        names[0].ReleaseAndTake(CStrId(source->def->textures[0].name, true));
        names[1].ReleaseAndTake(CStrId(source->def->textures[1].name, true));
        names[2].ReleaseAndTake(CStrId(source->def->textures[2].name, true));
        UnkTextureSlot_l190bb0* slots[3] = {source->def->textures[0].slot, source->def->textures[1].slot,
                                            source->def->textures[2].slot};
        CRntString extension(g_unk_716e4540f8.extensions.data[0].Text());

        for (u64 i = 0; i < 3; ++i) {
            if (names[i].data == &g_string_pool->empty || !slots[i])
                continue;
            CRntString file(names[i].Text());
            CRntString_Append(&file, &extension);
            UnkResKey key(g_unk_716e4540f8.name, UnkPathFromString_l190bb0(file).Id());
            UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, self->field_0x10 + 0x18);
            if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
                UnkResRef texture = fn_71000ead80(g_unk_7101d472f8, &found, 1, nullptr);
                if (texture.ptr) {
                    slots[i]->address = fn_71001b363c(reinterpret_cast<UnkCountedObject259*>(texture.ptr));
                    fn_71001a8d38(material, i, slots[i], 1);
                    Append(self->textures, texture);
                }
            }
        }

        material->field_0x30 = source->def->kind != 1 && source->def->kind != 0x10;
        material->field_0x80 = source->def->field_0x165;
        material->field_0x84 = source->def->field_0x16c;
        const UnkVec3_l190bb0& offset = source->def->offset;
        u64 offset_xy = offset.xy;
        u32 offset_z = offset.z;
        material->offset.xy = offset_xy;
        material->offset.z = offset_z;
        material->SetColor(0, source->def->colors[0]);
        material->SetColor(1, source->def->colors[1]);
        material->SetColor(2, source->def->colors[2]);
        material->SetColor(3, source->def->colors[3]);
        material->SetColor(4, source->def->colors[4]);
        material->SetColor(5, source->def->colors[5]);
        material->SetColor(6, source->def->colors[6]);
        material->SetColor(7, source->def->colors[7]);
        material->SetColor(8, source->def->colors[8]);
        material->SetColor(9, source->def->colors[9]);
        material->blend = source->def->blend;
        material->field_0xac = source->def->field_0x170;
        material->field_0xa8 = source->def->field_0x166;
        material->field_0xa9 = source->def->field_0x167;
        if (source->def->layer) {
            const f32* layer = self->values.FindChecked(CStrId("RenderLayer", true));
            u32 base = layer ? static_cast<u32>(*layer) : material->layer;
            material->layer = base + source->def->layer - 1;
        }
        material->field_0x3a0 = source->def->field_0x174;
        fn_71001a76cc(reinterpret_cast<UnkMaterial*>(material), 0.0f);
    }
    return resource;
}
