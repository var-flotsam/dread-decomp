// UnkTU811 (CEmmyAIComponent's unit): records the entity's transform with the name of its current
// collision shape in a ring of 100 records (+0x27724).
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "types.h"

using base::global::CStrId;

struct UnkMatrixRecord;
void fn_7100569e58(UnkMatrixRecord* self);

namespace {

constexpr u32 kPoseCount = 100;

// A transform, as the words it is copied by.
struct PoseMatrix {
    u32 words[16];
};

// A transform and a name. An empty one (an identity matrix and the empty id) is built in place out of
// line, by fn_7100569e58.
struct PoseRecord {
    PoseMatrix matrix;
    CStrId name;  // 0x40
};
static_assert(sizeof(PoseRecord) == 0x48, "PoseRecord");

struct PoseArray {
    u32 count;
    PoseRecord data[kPoseCount];  // 0x4

    void SetMatrix(const u32& index, const PoseMatrix& value) {
        data[index].matrix.words[0] = value.words[0];
        data[index].matrix.words[1] = value.words[1];
        data[index].matrix.words[2] = value.words[2];
        data[index].matrix.words[3] = value.words[3];
        data[index].matrix.words[4] = value.words[4];
        data[index].matrix.words[5] = value.words[5];
        data[index].matrix.words[6] = value.words[6];
        data[index].matrix.words[7] = value.words[7];
        data[index].matrix.words[8] = value.words[8];
        data[index].matrix.words[9] = value.words[9];
        data[index].matrix.words[10] = value.words[10];
        data[index].matrix.words[11] = value.words[11];
        data[index].matrix.words[12] = value.words[12];
        data[index].matrix.words[13] = value.words[13];
        data[index].matrix.words[14] = value.words[14];
        data[index].matrix.words[15] = value.words[15];
    }

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            data[i].~PoseRecord();
        count = 0;
    }

    void PushBack(const PoseMatrix& matrix, const CStrId& name) {
        u32 index = count;
        SetMatrix(index, matrix);
        new (&data[index].name) CStrId(name);
        ++count;
    }

    // Builds empty records at the end until there are `new_count`.
    void Grow(u32 new_count) {
        PoseRecord* record = &data[count];
        for (u32 left = new_count - count; left != 0; --left, ++record)
            fn_7100569e58(reinterpret_cast<UnkMatrixRecord*>(record));
        count = new_count;
    }

    // Sets the record at `index`, with empty ones built up to it when the array is shorter.
    void Set(u32 index, const PoseMatrix& matrix, const CStrId& name) {
        if (index >= kPoseCount)
            Grow(index + 1);
        SetMatrix(index, matrix);
        data[index].name = name;
    }
} __attribute__((packed, aligned(4)));

struct PoseRing {
    PoseArray poses;
    u32 last;  // 0x1c24

    void Add(const PoseMatrix& matrix, const CStrId& name) {
        if (last == ~0u) {
            poses.Clear();
            poses.PushBack(matrix, name);
            last = 0;
        } else if (poses.count == kPoseCount) {
            u32 next = last + 1;
            last = next < kPoseCount ? next : 0;
            poses.Set(last, matrix, name);
        } else {
            poses.PushBack(matrix, name);
            last = poses.count - 1;
        }
    }
};

struct ShapeView {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
};

struct EntityView {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkFlagged* collision;  // 0x218
};

}  // namespace

struct UnkEmmyAI_l5455e8 {
    u8 pad_0x0[0x30];
    EntityView* entity;  // 0x30
    u8 pad_0x38[0x27724 - 0x38];
    PoseRing poses;  // 0x27724
};
static_assert(__builtin_offsetof(UnkEmmyAI_l5455e8, poses.last) == 0x29348, "layout");

bool fn_71005455e8(UnkEmmyAI_l5455e8* self) {
    UnkFlagged* collision = self->entity->collision;
    if (!collision)
        return false;
    ShapeView* shape = reinterpret_cast<ShapeView*>(fn_7100976588(collision));
    if (!shape)
        return false;
    PoseMatrix matrix;
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(&matrix), fn_710002614c(&self->entity->transform));
    CStrId name(shape->name);
    self->poses.Add(matrix, name);
    return true;
}
