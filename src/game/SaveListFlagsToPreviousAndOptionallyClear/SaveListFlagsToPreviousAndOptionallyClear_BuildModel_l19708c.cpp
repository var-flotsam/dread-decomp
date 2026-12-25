// Unit 218: builds a model from its description: the skeleton, the drawables with their bone matrices, the
// materials (by name), the visibility flags, the parts that pair a drawable with a material, and the node
// table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResKey.h"
#include "base/UnkTunableLine.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU211.h"
#include "game/UnkTU216.h"
#include "game/UnkTU221.h"
#include "game/UnkTU228.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntString;
using base::global::CStrId;

template <class T>
struct UnkDescNode_l19708c {
    const T* data;
    UnkDescNode_l19708c* next;
};

struct UnkSourceDesc_l19708c {
    u32 field_0x0;
    u32 field_0x4;
    u32 indexCount;     // 0x8
    u32 boneCount;      // 0xc
    const u32* bones;  // 0x10
};

struct UnkDrawableDesc_l19708c {
    u8 pad_0x0[0x68];
    UnkDescNode_l19708c<UnkSourceDesc_l19708c>* sources;  // 0x68
};

struct UnkMaterialDesc_l19708c {
    const char* name;
    const char* path;
};

struct UnkFlagDesc_l19708c {
    const char* name;
    bool visible;
};

struct UnkPartDesc_l19708c {
    const UnkDrawableDesc_l19708c* drawable;
    const UnkMaterialDesc_l19708c* material;
    const UnkFlagDesc_l19708c* flag;  // 0x10
    bool visible;                     // 0x18
    u32 order;                        // 0x1c
};

struct UnkTrackDesc_l19708c {
    const UnkMaterialDesc_l19708c* material;
};

struct UnkNodeValue_l19708c;
struct UnkNodeDesc_l19708c {
    const char* name;
    u64 value;  // 0x8: where the node's own data starts
};

struct UnkBoneDefList_b0261;

struct UnkModelDesc_l19708c {
    u8 pad_0x0[0x10];
    UnkDescNode_l19708c<UnkDrawableDesc_l19708c>* drawables;  // 0x10
    UnkDescNode_l19708c<UnkMaterialDesc_l19708c>* materials;  // 0x18
    UnkDescNode_l19708c<UnkPartDesc_l19708c>* parts;          // 0x20
    UnkDescNode_l19708c<UnkFlagDesc_l19708c>* flags;          // 0x28
    u8 pad_0x30[8];
    UnkBoneDefList_b0261* bones;                        // 0x38
    UnkDescNode_l19708c<UnkNodeDesc_l19708c>* nodes;    // 0x40
    UnkDescNode_l19708c<UnkTrackDesc_l19708c>* tracks;  // 0x48
};

struct UnkBone_l19708c {
    u8 pad_0x0[0x18];
    base::math::Matrix44 matrix;  // 0x18
    u8 pad_0x58[8];
    const base::math::Matrix44* skinMatrix;  // 0x60
    u8 pad_0x68[0x30];
};
static_assert(sizeof(UnkBone_l19708c) == 0x98, "UnkBone_l19708c layout");

struct UnkSkeleton_l19708c {
    void* owner;
    UnkBone_l19708c* bones;  // 0x8
    u8 pad_0x10[0x28];

    UnkBone_l19708c& Bone(u32 index) { return bones[index]; }
};
static_assert(sizeof(UnkSkeleton_l19708c) == 0x38, "UnkSkeleton_l19708c layout");

struct UnkDrawableEntry_l19708c {
    f32* matrices;
    u8 pad_0x8[8];
    u32 count;  // 0x10
    const base::math::Matrix44** sources;
    u32 kind;  // 0x20: 0 one bone, 1 a bone per slot, 2 skinned
};
static_assert(sizeof(UnkDrawableEntry_l19708c) == 0x28, "UnkDrawableEntry_l19708c layout");

struct UnkDrawable_l19708c {
    u8 pad_0x0[0x14];
    u32 count;                          // 0x14
    UnkDrawableEntry_l19708c* entries;  // 0x18
    u8 pad_0x20[0x108];
};
static_assert(sizeof(UnkDrawable_l19708c) == 0x128, "UnkDrawable_l19708c layout");

struct UnkMaterial_l19708c {
    u8 pad_0x0[0x18];
    u32 flags;  // 0x18
};

// A named flag parts refer to.
struct UnkNamedFlag_l19708c {
    CStrId name;
    bool visible;
    bool field_0x9;
};

struct UnkBillboardPart;
struct UnkBillboardSetup;
struct UnkBillboardDesc;
struct UnkBoneSkeleton_b0261;
struct UnkChildOwner_b0261;
struct UnkBox_l19aeac;
void fn_7100196e4c(UnkBillboardPart* self);
void fn_7100196e64(UnkBillboardPart* self, UnkBillboardDrawable* drawable, void* a, void* b);
void fn_7100196f4c(UnkNamedFlag_l19708c* self, const char* name);
void fn_710019a684(UnkBillboardSetup* self, const UnkBillboardDesc* desc);
void fn_710019aeac(UnkBox_l19aeac* self);
void fn_710019b5ec(UnkBoneSkeleton_b0261* self, UnkBoneDefList_b0261* list, UnkChildOwner_b0261* owner);
bool CRntString_ContainsString(const CRntString* self, const CRntString* other);

// A drawable drawn with a material.
struct UnkModelPart_l19708c {
    UnkDrawable_l19708c* drawable;
    UnkMaterial_l19708c* material;
    UnkNamedFlag_l19708c* flag;
    u32 order;     // 0x18
    bool visible;  // 0x1c
    bool field_0x1d;
    u16 field_0x1e;

    UnkModelPart_l19708c() { fn_7100196e4c(reinterpret_cast<UnkBillboardPart*>(this)); }
    UnkModelPart_l19708c(UnkDrawable_l19708c* drawable, UnkMaterial_l19708c* material, UnkNamedFlag_l19708c* flag) {
        fn_7100196e64(reinterpret_cast<UnkBillboardPart*>(this), reinterpret_cast<UnkBillboardDrawable*>(drawable),
                      material, flag);
    }
    ~UnkModelPart_l19708c() { fn_7100196e7c(this); }

    void SetVisible(bool value) { visible = value; }
    void SetOrder(u32 value) { order = value; }
};
static_assert(sizeof(UnkModelPart_l19708c) == 0x20, "UnkModelPart_l19708c layout");

struct UnkModelFile_l19708c {
    u8 pad_0x0[0x10];
    CFilePathStrId path;  // 0x10
};

struct UnkModel_l19708c {
    u8 pad_0x0[0x18];
    UnkModelFile_l19708c* file;       // 0x18
    u32 triangleCount;                // 0x20
    u32 skinnedTriangleCount;         // 0x24
    u32 drawableCount;                // 0x28
    u32 materialCount;                // 0x2c
    u32 trackCount;                   // 0x30
    u32 partCount;                    // 0x34
    UnkModelPart_l19708c* parts;      // 0x38
    UnkDrawable_l19708c** drawables;  // 0x40
    UnkMaterial_l19708c** materials;  // 0x48
    void** tracks;                    // 0x50
    u8 pad_0x58[0x28];
    UnkSkeleton_l19708c* skeleton;  // 0x80
    u8 pad_0x88[0x40];
    u32 materialFlags;  // 0xc8
    u8 pad_0xcc[0xc];
    CRntDictionary<CStrId, u32> materialIndices;                    // 0xd8
    CRntDictionary<u64, UnkNamedFlag_l19708c*> flags;               // 0x120
    CRntDictionary<CStrId, const UnkNodeValue_l19708c*> nodeTable;  // 0x168
};
static_assert(__builtin_offsetof(UnkModel_l19708c, materialIndices) == 0xd8, "UnkModel_l19708c layout");
static_assert(__builtin_offsetof(UnkModel_l19708c, nodeTable) == 0x168, "UnkModel_l19708c layout");

struct UnkMadeMaterial_l197ef0;
struct UnkMaterialOwner_l197ef0;
struct UnkMaterialDefRef_l197ef0;
UnkMadeMaterial_l197ef0* fn_7100197ef0(UnkMaterialOwner_l197ef0* self, const UnkMaterialDefRef_l197ef0* def);

// An id's string, counting the read.
template <class Id>
inline const CRntString& StringOf_l19708c(const Id& id) {
    ++id.data->reads;
    return id.data->String();
}


inline UnkMaterial_l19708c* LoadMaterial_l19708c(UnkDecalResourceMgr* mgr, const CFilePathStrId& path, bool flag) {
    return reinterpret_cast<UnkMaterial_l19708c*>(fn_710019ffe8(mgr, &path, flag));
}

// The flag stored under `key`, or null.
inline CRntDictionary<u64, UnkNamedFlag_l19708c*>::TNode* FindFlag_l19708c(
    const CRntDictionary<u64, UnkNamedFlag_l19708c*>& flags, const u64& key) {
    CRntDictionary<u64, UnkNamedFlag_l19708c*>::TNode* const* bucket = nullptr;
    if (flags.buckets.count != 0) {
        u32 index = (u32)key % flags.buckets.capacity;
        if (flags.buckets.count <= index)
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        bucket = flags.buckets.data + index;
    }
    if (!bucket)
        return nullptr;
    for (auto* node = *bucket; node; node = node->bucket_next)
        if (node->key == key)
            return node;
    return nullptr;
}

// A path id that lives for one load.
struct UnkTempPath_l19708c {
    u64 storage;

    explicit UnkTempPath_l19708c(const CRntString& text) {
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), text, true);
    }
    ~UnkTempPath_l19708c() { Path().~CFilePathStrId(); }
    CFilePathStrId& Path() { return *reinterpret_cast<CFilePathStrId*>(this); }
};

void fn_710019708c(UnkModel_l19708c* self, const UnkModelDesc_l19708c* desc) {
    auto* skeleton = static_cast<UnkSkeleton_l19708c*>(AllocateObject(sizeof(UnkSkeleton_l19708c), 0x32));
    fn_710019b5ec(reinterpret_cast<UnkBoneSkeleton_b0261*>(skeleton), desc->bones,
                  reinterpret_cast<UnkChildOwner_b0261*>(self));
    self->skeleton = skeleton;

    for (auto* node = desc->drawables; node;) {
        node = node->next;
        ++self->drawableCount;
    }
    self->drawables = static_cast<UnkDrawable_l19708c**>(
        GetDefaultAllocator()->Allocate((u64)self->drawableCount * sizeof(UnkDrawable_l19708c*), 8, 0x1e));
    auto* drawableNode = desc->drawables;
    for (u64 i = 0; i < self->drawableCount; ++i) {
        if (!drawableNode)
            continue;
        auto* drawable = static_cast<UnkDrawable_l19708c*>(AllocateObject(sizeof(UnkDrawable_l19708c), 0x1e));
        fn_710019a684(reinterpret_cast<UnkBillboardSetup*>(drawable),
                      reinterpret_cast<const UnkBillboardDesc*>(drawableNode->data));
        self->drawables[i] = drawable;
        u32 entryCount = drawable->count;
        auto* source = drawableNode->data->sources;
        for (u32 j = 0; j < entryCount; ++j, source = source->next) {
            if (!source)
                continue;
            u32 triangles = source->data->indexCount / 3;
            self->triangleCount += triangles;
            switch (drawable->entries[j].kind) {
                case 0:
                    fn_710019b184(reinterpret_cast<UnkBillboardDrawable*>(drawable), j, 0,
                                  &self->skeleton->Bone(source->data->bones[0]).matrix);
                    break;
                case 1: {
                    u32 slotCount = drawable->entries[j].count;
                    for (u32 k = 0; k < slotCount; ++k)
                        fn_710019b184(reinterpret_cast<UnkBillboardDrawable*>(drawable), j, k,
                                      &self->skeleton->Bone(source->data->bones[k]).matrix);
                    break;
                }
                case 2: {
                    u32 slotCount = drawable->entries[j].count;
                    for (u32 k = 0; k < slotCount; ++k)
                        fn_710019b184(reinterpret_cast<UnkBillboardDrawable*>(drawable), j, k,
                                      self->skeleton->Bone(source->data->bones[k]).skinMatrix);
                    self->skinnedTriangleCount += triangles;
                    break;
                }
            }
        }
        fn_710019aeac(reinterpret_cast<UnkBox_l19aeac*>(drawable));
        drawableNode = drawableNode->next;
    }

    for (auto* node = desc->materials; node;) {
        node = node->next;
        ++self->materialCount;
    }
    self->materials = static_cast<UnkMaterial_l19708c**>(
        GetDefaultAllocator()->Allocate((u64)self->materialCount * sizeof(UnkMaterial_l19708c*), 8, 0x1e));
    auto* materialNode = desc->materials;
    for (u64 i = 0; i < self->materialCount; ++i) {
        if (!materialNode)
            continue;
        UnkTunableLine name(materialNode->data->name);
        UnkTunableLine path(materialNode->data->path);
        CStrId id(*name.Str(), true);
        UnkMaterial_l19708c* material = nullptr;
        if (path.IsEmpty()) {
            // No path: a material named after the model's own file.
            UnkTunableLine file(StringOf_l19708c(self->file->path));
            s32 slash = CRntString_FindLastChar(file.Str(), '/', -1);
            u32 start = slash + 1;
            s32 dot = CRntString_FindChar(file.Str(), '.', slash);
            u32 end = dot == -1 ? file.Length() : dot;
            u32 length = end - start;
            UnkTunableLine fullName(file.Data() + start, length);
            CRntString_AppendCString(fullName.Str(), "_");
            CRntString_AppendCString(fullName.Str(), materialNode->data->name);
            id.ReleaseAndTake(CStrId(*fullName.Str(), true));
            material = LoadMaterial_l19708c(g_unk_716e352450, UnkTempPath_l19708c(StringOf_l19708c(id)).Path(), false);
        }
        if (!material) {
            id.ReleaseAndTake(CStrId(*name.Str(), true));
            material = LoadMaterial_l19708c(g_unk_716e352450, UnkTempPath_l19708c(*path.Str()).Path(), false);
        }
        if (!material) {
            if (CRntString_ContainsString(path.Str(), &StringOf_l19708c(g_unk_716e453f78.extensions.data[0]))) {
                material = LoadMaterial_l19708c(g_unk_716e352450, CFilePathStrId(), true);
            } else {
                material = reinterpret_cast<UnkMaterial_l19708c*>(
                    fn_7100197ef0(reinterpret_cast<UnkMaterialOwner_l197ef0*>(self),
                                  reinterpret_cast<const UnkMaterialDefRef_l197ef0*>(materialNode)));
            }
        }
        self->materials[i] = material;
        self->materialIndices.InsertChecked(id, i);
        materialNode = materialNode->next;
    }

    for (auto* node = desc->tracks; node;) {
        node = node->next;
        ++self->trackCount;
    }
    self->tracks =
        static_cast<void**>(GetDefaultAllocator()->Allocate((u64)self->trackCount * sizeof(void*), 8, 0x2c));
    auto* trackNode = desc->tracks;
    for (u64 i = 0; i < self->trackCount; ++i, trackNode = trackNode->next) {
        self->tracks[i] = nullptr;
        // The track's material; nothing uses its index.
        for (auto* node = desc->materials; node; node = node->next)
            if (node->data == trackNode->data->material)
                break;
    }

    for (auto* node = desc->flags; node; node = node->next) {
        auto* flag = static_cast<UnkNamedFlag_l19708c*>(AllocateObject(sizeof(UnkNamedFlag_l19708c), 0x1e));
        fn_7100196f4c(flag, node->data->name);
        flag->visible = node->data->visible;
        self->flags.InsertChecked(flag->name.data->Key(), flag);
    }

    for (auto* node = desc->parts; node;) {
        node = node->next;
        ++self->partCount;
    }
    u64 partCount = self->partCount;
    u64* block = static_cast<u64*>(AllocateArray(sizeof(u64) + partCount * sizeof(UnkModelPart_l19708c), 0x1e));
    *block = partCount;
    self->parts = new (block + 1) UnkModelPart_l19708c[partCount];
    auto* partNode = desc->parts;
    for (u64 i = 0; i < self->partCount; ++i) {
        if (!partNode)
            continue;
        u32 drawableIndex = 0;
        for (auto* node = desc->drawables; node; node = node->next, ++drawableIndex)
            if (node->data == partNode->data->drawable)
                break;
        UnkDrawable_l19708c* drawable = self->drawables[drawableIndex];
        u32 materialIndex = 0;
        for (auto* node = desc->materials; node; node = node->next, ++materialIndex)
            if (node->data == partNode->data->material)
                break;
        if (drawable) {
            if (UnkMaterial_l19708c* material = self->materials[materialIndex]) {
                UnkNamedFlag_l19708c* flag = nullptr;
                if (partNode->data->flag) {
                    if (auto* found =
                            FindFlag_l19708c(self->flags, CStrId(partNode->data->flag->name, true).data->Key()))
                        flag = found->value;
                }
                self->parts[i] = UnkModelPart_l19708c(drawable, material, flag);
                self->parts[i].SetVisible(partNode->data->visible);
                self->parts[i].SetOrder(partNode->data->order);
            }
        }
        partNode = partNode->next;
    }

    for (auto* node = desc->nodes; node;) {
        const UnkNodeDesc_l19708c* data = node->data;
        node = node->next;
        self->nodeTable.InsertChecked(CStrId(data->name, true),
                                      reinterpret_cast<const UnkNodeValue_l19708c*>(&data->value));
    }

    u32 materialFlags = self->materialFlags;
    for (u32 i = 0; i < self->materialCount; ++i)
        materialFlags |= self->materials[i]->flags;
    self->materialFlags = materialFlags;
}
