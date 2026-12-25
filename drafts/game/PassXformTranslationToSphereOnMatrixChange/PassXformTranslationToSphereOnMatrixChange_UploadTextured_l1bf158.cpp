// Unit 252 (hint PassXformTranslationToSphereOnMatrixChange): hands a mesh (vertices, colours, texture coordinates and indices) to a slot
// of the object: one colour or coordinate is spread over all vertices, missing indices are generated from the primitive kind, and
// the slot's holder and pass object are made when it has none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU182.h"
#include "game/UnkTU221.h"
#include "game/UnkTU252.h"
#include "game/UnkTrailColor_ovb0137.h"
#include "types.h"

#include "../../../src/game_s7/UnkIter.h"

using base::math::CVector2D;
using base::math::CVector4D;

struct UnkVec3_148190 {
    f32 x;
    f32 y;
    f32 z;
};

template <typename T>
struct UnkSpan_148190 {
    UnkSpan_148190(const T* data_, u64 count_) : data(data_), count(count_) {}

    const T* data;
    u64 count;
};

struct UnkObj_71001541a0;
struct UnkGfxBuffer252;
struct UnkPassOwner252;
struct UnkObject252c;
void fn_71001bef34(UnkPassOwner252* self, u32 index, u32 width, u32 height);
void fn_71001bf068(UnkObject252c* self);
void fn_71001543f0(UnkObj_71001541a0* self, u32 primitive);
void fn_7100154270(UnkObj_71001541a0* self);
void WriteBytesToEnabledBufferAtOffset(UnkObj_71001541a0* self, u32 a, u32 b, const void* data);
void fn_71001542d0(UnkObj_71001541a0* self);
extern const CVector4D g_unk_71016477c4;

struct UnkSlotRef252 {
    void* holder;
    u8 flag;

    UnkSlotRef252() {}
    UnkSlotRef252(const UnkSlotRef252& other) { __builtin_memcpy(this, &other, sizeof(*this)); }
    UnkSlotRef252(UnkSlotRef252&& other) { __builtin_memcpy(this, &other, sizeof(*this)); }
};
static_assert(sizeof(UnkSlotRef252) == 16, "UnkSlotRef252 layout");

struct UnkMeshPass_l1bf158 {
    u8 pad_0x0[0x20];
    u32 vertexCapacity;           // 0x20
    u32 indexCapacity;            // 0x24
    UnkGfxBuffer252* vertices;    // 0x28
    UnkObj_71001541a0* indices;   // 0x30
};

struct UnkMeshRange_l1bf158 {
    u8 pad_0x0[0xc];
    u32 indexCount;  // 0xc
};

struct UnkMeshHolder_l1bf158 {
    UnkObj_71001541a0* indices;   // 0x0
    UnkGfxBuffer252* vertices;    // 0x8
    u8 pad_0x10[0x8];
    UnkMeshRange_l1bf158* range;  // 0x18
};

struct UnkMeshSlot_l1bf158 {
    UnkMeshPass_l1bf158* pass;
    UnkMeshHolder_l1bf158* holder;
    bool used;  // 0x10
};

// The material the object draws with: its blend state follows the alpha of a single colour.
struct UnkMeshMaterial_l1bf158 {
    u8 pad_0x0[0x18];
    u32 layer;  // 0x18
    u8 pad_0x1c[0x14];
    bool blended;  // 0x30
    u8 pad_0x31[0x78];
    bool writesDepth;  // 0xa9
    u8 pad_0xaa[0x9e];
    u32 kind;  // 0x148
};
static_assert(__builtin_offsetof(UnkMeshMaterial_l1bf158, kind) == 0x148, "layout");

struct UnkMeshOwner_l1bf158 {
    u8 pad_0x0[0xe8];
    UnkMeshMaterial_l1bf158* material;              // 0xe8
    base::global::CRntVector<UnkSlotRef252> refs;  // 0xf0
    u8 pad_0x118[0x28];
    UnkMeshSlot_l1bf158 slots[5];  // 0x140

    UnkMeshPass_l1bf158*& Pass(u32 index) { return slots[index].pass; }
    UnkMeshHolder_l1bf158*& Holder(u32 index) { return slots[index].holder; }
    void MarkUsed(u32 index) { slots[index].used = true; }
    void AddRef(void* holder) {
        UnkSlotRef252 ref;
        ref.holder = holder;
        ref.flag = 1;
        refs.PushBackCopy(ref);
    }
};
static_assert(__builtin_offsetof(UnkMeshOwner_l1bf158, slots) == 0x140, "layout");

// A temporary array, freed when the upload is done.
template <class T>
struct UnkScratchVector_l1bf158 : base::global::CRntVector<T> {
    UnkScratchVector_l1bf158() : base::global::CRntVector<T>(0x32) {}
    ~UnkScratchVector_l1bf158() {
        if (void* array = this->data)
            this->allocator->Free(array);
    }

    UnkIter<T> begin() { return UnkIter<T>{this->data}; }
    UnkIter<T> end() { return UnkIter<T>{this->data + this->count}; }

    // Grows to `n` zeroed elements.
    void ResizeZeroed(u32 n) {
        this->Reserve(n);
        for (u32 i = this->count; i < n; ++i)
            new (&this->data[i]) T();
        this->count = n;
    }
};

// The array an upload reads: the caller's own, or the temporary one that replaces it.
template <class T>
struct UnkMeshArray_l1bf158 {
    UnkMeshArray_l1bf158(const T* data_, u32 count_) : data(data_), count(count_) {}

    void Use(UnkScratchVector_l1bf158<T>& from) {
        data = &*from.begin();
        count = from.count;
    }
    const T* Data() const { return data; }
    u32 Size() const { return count * sizeof(T); }

    const T* data;
    u32 count;
};

static inline void Assign(CVector4D& to, const CVector4D& from) {
    fn_710007b518(&to, &from);
}

static inline void Assign(CVector2D& to, const CVector2D& from) {
    to.x = from.x;
    to.y = from.y;
}

template <class T>
static inline void Fill(UnkIter<T> first, UnkIter<T> last, const T& value) {
    for (s64 n = last - first; n > 0; ++first, --n)
        Assign(*first, value);
}

static inline u32 FindFreeSlot(const UnkMeshOwner_l1bf158* self) {
    for (u32 i = 0; i < 5; ++i) {
        if (!self->slots[i].used)
            return i;
    }
    return 5;
}

bool fn_71001bf158(UnkSceneObjectSub* renderer, u32 kind, u32 primitive, UnkSpan_148190<UnkVec3_148190>* vertices,
                   UnkSpan_148190<UnkTrailColor_ovb0137>* colors, UnkSpan_148190<CVector2D>* coords,
                   UnkSpan_148190<u8>* indices) {
    auto* self = reinterpret_cast<UnkMeshOwner_l1bf158*>(renderer);
    u32 index = kind;
    if (kind == 6)
        index = FindFreeSlot(self);
    if (index > 4)
        return false;

    UnkMeshArray_l1bf158<CVector4D> usedColors(reinterpret_cast<const CVector4D*>(colors->data), colors->count);
    UnkScratchVector_l1bf158<CVector4D> spread;
    if (colors->count <= 1) {
        spread.ResizeZeroed(vertices->count);
        if (colors->count != 0) {
            Fill(spread.begin(), spread.end(), *reinterpret_cast<const CVector4D*>(colors->data));
            if (colors->data->a < 1.0f) {
                if (self->material->kind != 1) {
                    self->material->layer = 2;
                    self->material->writesDepth = false;
                    self->material->blended = true;
                }
            } else {
                self->material->layer = self->material->kind != 1 ? 0x10 : 1;
                self->material->writesDepth = true;
                self->material->blended = false;
            }
        } else {
            Fill(spread.begin(), spread.end(), g_unk_71016477c4);
        }
        usedColors.Use(spread);
    }

    UnkMeshArray_l1bf158<CVector2D> usedCoords(coords->data, coords->count);
    UnkScratchVector_l1bf158<CVector2D> spreadCoords;
    if (coords->count <= 1) {
        spreadCoords.ResizeZeroed(vertices->count);
        if (coords->count != 0) {
            Fill(spreadCoords.begin(), spreadCoords.end(),
                      *coords->data);
        } else {
            Fill(spreadCoords.begin(), spreadCoords.end(),
                      g_unk_7101647780);
        }
        usedCoords.Use(spreadCoords);
    }

    UnkMeshArray_l1bf158<u16> usedIndices(reinterpret_cast<const u16*>(indices->data), indices->count);
    UnkScratchVector_l1bf158<u16> generated;
    bool drawn = true;
    if (indices->count == 0) {
        drawn = false;
        u32 count = vertices->count;
        switch (primitive) {
        case 1:
        case 2:
        case 4:
        case 5:
            generated.Reserve(count);
            for (u32 i = 0; i < count; ++i)
                generated.GrowAt(i) = i;
            usedIndices.Use(generated);
            drawn = true;
            break;
        case 3:
            // A fan becomes a list of triangles.
            generated.Reserve(count * 3 - 6);
            for (u32 i = 2; i < count; ++i) {
                generated.PushBack(0);
                generated.PushBack(i - 1);
                generated.PushBack(i);
            }
            primitive = 1;
            usedIndices.Use(generated);
            drawn = true;
            break;
        }
    }

    u32 vertexCount = vertices->count;
    UnkMeshPass_l1bf158* pass = self->Pass(index);
    UnkMeshHolder_l1bf158* holder = self->Holder(index);
    if (!holder) {
        holder = static_cast<UnkMeshHolder_l1bf158*>(AllocateObject(0x128, 0x1e));
        fn_710019a4e8(reinterpret_cast<UnkBillboardDrawable*>(holder), 1, 1);
        self->Holder(index) = holder;
        fn_710019b184(reinterpret_cast<UnkBillboardDrawable*>(holder), 0, 0, &g_unk_7101a1a680);
        self->AddRef(holder);
    }
    u32 vertexSize = vertexCount * 12;
    u32 colorSize = usedColors.Size();
    u32 coordSize = usedCoords.Size();
    u32 indexSize = usedIndices.Size();
    u32 size = vertexSize + colorSize + coordSize;
    if (pass) {
        if (pass->vertexCapacity < size)
            return false;
        if (pass->indexCapacity < indexSize)
            return false;
    } else {
        fn_71001bef34(reinterpret_cast<UnkPassOwner252*>(self), index, size, indexSize);
        pass = self->Pass(index);
    }
    self->MarkUsed(index);
    if (self->refs.count > index) {
        UnkSlot252* element = fn_71001c04bc(reinterpret_cast<UnkSlotArray252*>(&self->refs), index);
        // The element of the holder list is the list's own entry type.
        reinterpret_cast<UnkSlotRef252*>(element)->flag = 1;
    }
    UnkGfxBuffer252* vertexBuffer = pass->vertices;
    UnkObj_71001541a0* indexBuffer = pass->indices;
    fn_7100161d70(vertexBuffer);
    fn_7100161e60(vertexBuffer, 0, 0, 0, fn_71001622f0(3, 3), vertices->data, vertexSize, 0);
    fn_7100161e60(vertexBuffer, 5, 0, vertexSize, fn_71001622f0(4, 3), usedColors.Data(), colorSize, 0);
    fn_7100161e60(vertexBuffer, 2, 0, vertexSize + colorSize, fn_71001622f0(2, 3), usedCoords.Data(), coordSize, 0);
    fn_7100161dc0(vertexBuffer);
    fn_7100161d60(vertexBuffer);
    fn_71001543f0(indexBuffer, primitive);
    fn_7100154270(indexBuffer);
    WriteBytesToEnabledBufferAtOffset(indexBuffer, 0, indexSize, usedIndices.Data());
    fn_71001542d0(indexBuffer);
    holder->vertices = vertexBuffer;
    fn_710019ab0c(reinterpret_cast<UnkStruct_710019ab0c*>(holder));
    holder->indices = indexBuffer;
    holder->range->indexCount = usedIndices.count;
    fn_71001bf068(reinterpret_cast<UnkObject252c*>(self));
    return drawn;
}
