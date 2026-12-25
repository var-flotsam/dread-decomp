// msapi::res::CModelResource's unit: brings a loaded model to life once: creates its vertex and index buffers
// (unpacking the compressed ones first), builds its nodes' matrices and finds the animation resource beside it,
// the model's path with the animation's extension.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssetResRef.h"
#include "base/UnkResType.h"
#include "base/UnkTunableLine.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/AssetID.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkStaticZero_ovb0224.h"
#include "game/UnkTU174.h"
#include "game/UnkTU182.h"
#include "game/UnkTU54.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::core::AssetID;
using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkHolder_b0231;
struct UnkHolderSource_b0231;
struct UnkAssetResolver_l0173e0;

void fn_71001ad4fc(UnkHolder_b0231* self, UnkHolderSource_b0231* source, void* arg);
UnkAssetResRef fn_71000173e0(UnkAssetResolver_l0173e0* self, const AssetID* key);
bool fn_71001409f0(const u16* data);  // whether the data is packed (gzip)
u64 fn_7100140990(u64 size, const void* data);  // the size it unpacks to
bool fn_71001409a0(u64 size, const void* data, const u64* out_size, void* out);  // unpacks it
u32 fn_7100162300(u32 desc);  // the byte size of a vertex attribute

// Where data of up to a megabyte is unpacked.
extern u8 g_unk_716e353c19[] __attribute__((visibility("hidden")));

inline const UnkStaticZero_ovb0224& FirstZero_ovb0224() {
    static UnkStaticZero_ovb0224 s_value asm("g_unk_716e34ae30");
    return s_value;
}

// The value fn_7100154020 takes by pointer: one u32 that starts at zero. The default one is a
// function-local static (g_unk_716e34c2a0, guard g_unk_716e34c2a8).
struct UnkCount_710016e75c {
    u32 field_0x0;  // 0x0

    UnkCount_710016e75c() { field_0x0 = 0; }

    static UnkCount_710016e75c GetDefault() {
        static UnkCount_710016e75c s_default;
        return s_default;
    }
};

struct UnkVertexAttribute_l1acd88 {
    u32 slot;
    u32 offset;
    u32 format;
    u32 field_0xc;
};

struct UnkVertexData_l1acd88 {
    UnkGfxBuffer252* buffer;
    u32 flags;  // 0x8: bit 2 keeps each attribute's values apart
    u32 size;
    u32 count;  // 0x10
    u32 packed_size;
    void* data;           // 0x18
    s32 attribute_count;  // 0x20
    u32 field_0x24;
    UnkVertexAttribute_l1acd88 attributes[1];  // 0x28

    bool IsPlanar() const { return flags & 4; }
};
static_assert(__builtin_offsetof(UnkVertexData_l1acd88, attributes) == 0x28, "layout");

struct UnkIndexData_l1acd88 {
    UnkObj_71001541a0* buffer;
    u32 kind;  // 0x8: the index type, then the primitive
    u32 count;
    u32 packed_size;  // 0x10
    void* data;       // 0x18
};

// The byte size of an index of the type in the low half of `kind`.
static inline u32 IndexSize_l1acd88(u32 kind) {
    switch (static_cast<u16>(kind)) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 4;
    default:
        return 0;
    }
}

struct UnkModelNode_l1acd88 {
    Vector3 translation;
    Vector3 angle;   // 0xc
    Vector3 scale;   // 0x18
    Matrix44 xform;  // 0x24
};

struct UnkMesh_l1acd88 {
    void* material;
};

template <class T>
struct UnkLink_l1acd88 {
    T* object;
    UnkLink_l1acd88* next;
};

struct UnkModelSource_l1acd88 {
    u8 pad_0x0[0x8];
    UnkLink_l1acd88<UnkVertexData_l1acd88>* vertices;  // 0x8
    UnkLink_l1acd88<UnkIndexData_l1acd88>* indices;    // 0x10
    u8 pad_0x18[0x8];
    UnkLink_l1acd88<void>* materials;  // 0x20
    u8 pad_0x28[0x10];
    UnkLink_l1acd88<UnkModelNode_l1acd88>* nodes;  // 0x38
    u8 pad_0x40[0x10];
    UnkLink_l1acd88<UnkMesh_l1acd88>* meshes;  // 0x50
};
static_assert(__builtin_offsetof(UnkModelSource_l1acd88, meshes) == 0x50, "layout");

struct UnkModel_l1acd88 {
    UnkModelSource_l1acd88* source;
    bool active;                         // 0x8
    UnkAssetResolver_l0173e0* resolver;  // 0x10
    UnkAssetResRef animation;            // 0x18
    void* unpacked;                      // 0x20
    u64 packed_total;                    // 0x28
    u64 unpacked_total;                  // 0x30

    void FreeUnpacked() {
        if (unpacked != g_unk_716e353c19)
            GetDefaultAllocator()->Free(unpacked);
        unpacked = nullptr;
    }
};
static_assert(__builtin_offsetof(UnkModel_l1acd88, unpacked_total) == 0x30, "layout");

// How a buffer is used, as its constructors take it (by pointer).
struct UnkBufferUsage_l1acd88 {
    u32 bits;

    explicit UnkBufferUsage_l1acd88(u32 bits_) : bits(bits_) {}
    UnkBufferUsage_l1acd88(const UnkBufferUsage_l1acd88& other) : bits(other.bits) {}
};

static inline void CreateBuffer_l1acd88(UnkGfxBuffer252** out, u32 size, void* data, UnkBufferUsage_l1acd88 usage) {
    fn_7100161960(reinterpret_cast<UnkObj_7100161b90**>(out), size, data, &usage.bits);
}

static inline void CreateIndexBuffer_l1acd88(UnkObj_71001541a0** out, u32 size, UnkBufferUsage_l1acd88 usage,
                                             void* data, u32 primitive, u32 type) {
    fn_7100154020(out, size, &usage.bits, data, primitive, type);
}

// A file path's id built from a string.
struct UnkBuiltPath_l1acd88 {
    union {
        CFilePathStrId id;
    };

    explicit UnkBuiltPath_l1acd88(const CRntString& text) { fn_710001a270(&id, text, true); }
    ~UnkBuiltPath_l1acd88() { id.~CFilePathStrId(); }
};

static inline CRntString Concat_l1acd88(const UnkTunableLine& line, const CStrId& id) {
    ++id.data->reads;
    return CRntString_Concat(line.Str(), &id.data->String());
}

void fn_71001acd88(UnkModel_l1acd88* self, const CFilePathStrId* path) {
    if (!self->source || self->active)
        return;
    self->packed_total = 0;
    self->unpacked_total = 0;
    fn_71001ad4fc(reinterpret_cast<UnkHolder_b0231*>(self), nullptr, self->source);

    for (auto* link = self->source->vertices; link;) {
        UnkVertexData_l1acd88* vertices = link->object;
        link = link->next;
        const bool planar = vertices->IsPlanar();
        const u32 total_size = vertices->size;
        const u32 count = vertices->count;
        void* data = vertices->data;
        if (fn_71001409f0(static_cast<const u16*>(data))) {
            const u32 packed_size = vertices->packed_size;
            u64 size = fn_7100140990(packed_size, data);
            if (size <= 0x100000)
                self->unpacked = g_unk_716e353c19;
            else
                self->unpacked = GetDefaultAllocator()->Allocate(size, 8, 0x32);
            self->unpacked_total += size;
            self->packed_total += packed_size;
            fn_71001409a0(packed_size, data, &size, self->unpacked);
            data = self->unpacked;
        }
        CreateBuffer_l1acd88(&vertices->buffer, vertices->size, data,
                             UnkBufferUsage_l1acd88(planar ? 4 : FirstZero_ovb0224().value));
        fn_7100161d70(vertices->buffer);
        const u32 stride = total_size / count;
        for (s32 i = 0; i < vertices->attribute_count; ++i) {
            const UnkVertexAttribute_l1acd88& attribute = vertices->attributes[i];
            const u32 size = fn_7100162300(attribute.format);
            const u32 bytes = vertices->count * size;
            if (planar) {
                fn_7100161e60(vertices->buffer, attribute.slot, stride, attribute.offset, attribute.format, nullptr,
                              bytes, 0);
            } else {
                fn_7100161e60(vertices->buffer, attribute.slot, size, attribute.offset, attribute.format,
                              static_cast<const u8*>(data) + attribute.offset, bytes, 0);
            }
        }
        fn_7100161dc0(vertices->buffer);
        self->FreeUnpacked();
    }

    for (auto* link = self->source->indices; link;) {
        UnkIndexData_l1acd88* indices = link->object;
        link = link->next;
        const u32 kind = indices->kind;
        const u32 count = indices->count;
        const u32 buffer_size = IndexSize_l1acd88(kind) * count;
        const u32 primitive = kind >> 16;
        const u32 type = kind & 0xffff;
        void* data = indices->data;
        if (fn_71001409f0(static_cast<const u16*>(data))) {
            const u32 packed_size = indices->packed_size;
            u64 size = fn_7100140990(packed_size, data);
            if (size <= 0x100000)
                self->unpacked = g_unk_716e353c19;
            else
                self->unpacked = GetDefaultAllocator()->Allocate(size, 8, 0x32);
            self->unpacked_total += size;
            self->packed_total += packed_size;
            fn_71001409a0(packed_size, data, &size, self->unpacked);
            data = self->unpacked;
        }
        CreateIndexBuffer_l1acd88(&indices->buffer, buffer_size,
                                  UnkBufferUsage_l1acd88(UnkCount_710016e75c::GetDefault().field_0x0), data, primitive,
                                  type);
        self->FreeUnpacked();
    }

    for (auto* link = self->source->vertices; link;) {
        UnkVertexData_l1acd88* vertices = link->object;
        link = link->next;
        fn_7100161d60(vertices->buffer);
    }

    // walks the materials to their end (the original does, and uses nothing from it)
    auto* last = self->source->materials;
    if (last) {
        do
            last = last->next;
        while (last);
    }

    for (auto* link = self->source->nodes; link;) {
        UnkModelNode_l1acd88* node = link->object;
        link = link->next;
        const Matrix44 xform = fn_71000791a8(node->translation, node->angle, node->scale);
        CopyMatrix(&node->xform, xform);
    }

    // looks each mesh's material up (the original does, and uses nothing from it)
    for (auto* link = self->source->meshes; link;) {
        UnkMesh_l1acd88* mesh = link->object;
        link = link->next;
        UnkLink_l1acd88<void>** position = &self->source->materials;
        while (UnkLink_l1acd88<void>* material = *position) {
            position = &material->next;
            if (material->object == mesh->material)
                break;
        }
    }

    ++path->data->reads;
    UnkTunableLine text(path->data->String());
    const s32 dot = CRntString_FindLastChar(text.Str(), '.', -1);
    const u32 length = dot == -1 ? text.Length() : dot;
    const UnkResType* animation = reinterpret_cast<const UnkResType*>(g_unk_7101d4b418);
    text = Concat_l1acd88(UnkTunableLine(text.Data(), length), animation->extensions.data[0]);
    const AssetID key(animation->name, UnkBuiltPath_l1acd88(*text.Str()).id);
    self->animation = fn_71000173e0(self->resolver, &key);
    self->active = true;
}
