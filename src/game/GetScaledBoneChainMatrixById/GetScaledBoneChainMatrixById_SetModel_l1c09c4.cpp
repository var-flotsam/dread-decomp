// Unit 253: gives a model owner another model, or none. The old model and its transformer go; the new one is
// made for `model`, the owner's sphere is set around its nodes, the bones start from the model's own matrices
// or from its animation, and each part is shown as the scene's settings say.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The original has several copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x71001c3330, so it is declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_71001c3330");
}  // namespace __1
}  // namespace std
#endif

#include <math.h>

#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"
#include "base/UnkSharedFn.h"
#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/core/CAsset.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkPoolBox.h"
#include "game/UnkSphere.h"
#include "game/UnkTU204.h"
#include "game/UnkTU218.h"
#include "game/UnkTU225.h"
#include "game/UnkTU226.h"
#include "game/UnkTU253.h"
#include "game/UnkTU307.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkBoneHost_ovb0215;
struct UnkRecordsByKeyHolder_7100015250;
struct UnkSlotsInfo_ovb0176;

void fn_7100215dac(UnkPoolBox* self);                  // its default constructor
base::math::Vector3 fn_7100215e38(UnkPoolBox* self);  // its size
void fn_71002169c4(UnkSphere* self, const Vector3* offset);
base::math::Vector3 fn_7100077c70(const base::math::Matrix44& m, const base::math::Vector3& v);
void fn_7100199370(UnkSlotsInfo_ovb0176* info, f32 dt);
void fn_710019927c(UnkBoneHost_ovb0215* self, UnkRecordsByKeyHolder_7100015250* holder);
base::core::CAsset* fn_71001ae318(void* model);
void fn_7100005a88(void* self);
void fn_7100015500(void* matrices);             // empties the matrices kept by id
void fn_7100015370(void* matrices, u32 count);  // makes room for `count`
bool fn_7100015344(void* matrices, u64 id, const Matrix44* matrix);
bool fn_71001d2c54(void* settings, const CStrId* name, s32* value);

// A node whose bounds are eight points.
struct UnkBoundsNode_l1c09c4 {
    u8 pad_0x0[0xa4];
    Vector3 points[8];  // 0xa4
};

struct UnkBoundsItem_l1c09c4 {
    UnkBoundsNode_l1c09c4* node;
    u8 pad_0x8[0x18];
};

struct UnkModelPart_l1c09c4 {
    u8 pad_0x0[0x18];
    CStrId name;  // 0x18
    u8 pad_0x20[4];
    bool visible;  // 0x24
};

struct UnkBoneRef_l1c09c4 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkBoneRecord_l1c09c4 {
    u8 pad_0x0[0x10];
    const Matrix44* matrix;  // 0x10
    u8 pad_0x18[0x68 - 0x18];
    UnkBoneRef_l1c09c4* ref;  // 0x68
    u8 pad_0x70[0x28];
};
static_assert(sizeof(UnkBoneRecord_l1c09c4) == 0x98, "layout");

struct UnkBoneRecords_l1c09c4 {
    u8 pad_0x0[8];
    UnkBoneRecord_l1c09c4* values;  // 0x8
    u8 pad_0x10[8];
    u32 count;  // 0x18
};

struct UnkModelInstance_l1c09c4 {
    u8 pad_0x0[0x30];
    u32 part_count;                  // 0x30
    u32 node_count;                  // 0x34
    UnkBoundsItem_l1c09c4* nodes;    // 0x38
    u8 pad_0x40[0x50 - 0x40];
    UnkModelPart_l1c09c4** parts;  // 0x50
    u8 pad_0x58[0x80 - 0x58];
    UnkBoneRecords_l1c09c4* bones;  // 0x80
    Matrix44 matrix;                // 0x88
};
static_assert(__builtin_offsetof(UnkModelInstance_l1c09c4, matrix) == 0x88, "layout");

// What drives the bones: the skeleton transformer of an animation.
struct UnkTransformer_l1c09c4 {
    virtual void vf_0x0();
    virtual ~UnkTransformer_l1c09c4();
    virtual void SetModel(UnkModelInstance_l1c09c4* model);  // 0x18
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void SetAnimation(std::shared_ptr<void> animation, bool flag, s64 bone_mask_id, f32 time);  // 0x40

    u8 pad_0x8[0x18];
    bool field_0x20;
};

struct UnkModelOwner_l1c09c4 {
    u8 pad_0x0[0x20];
    UnkSphere sphere;  // 0x20
    bool field_0x70;
    u8 pad_0x71[7];
    UnkModelInstance_l1c09c4* model;  // 0x78
    Transform xform;                  // 0x80
    u8 pad_0xdc[4];
    std::unique_ptr<UnkTransformer_l1c09c4> owned_transformer;  // 0xe0
    UnkTransformer_l1c09c4* transformer;                        // 0xe8
    u8 matrices_by_id[0x28];                                    // 0xf0
    u8 pad_0x118[0x358 - 0x118];
    bool field_0x358;
    u8 pad_0x359[2];
    bool field_0x35b;
    u8 pad_0x35c[4];
    bool field_0x360;
    bool field_0x361;
};
static_assert(__builtin_offsetof(UnkModelOwner_l1c09c4, field_0x361) == 0x361, "layout");

struct UnkModel_l1c09c4 {
    u8 pad_0x0[0x70];
    void* animation_source;  // 0x70
};

// The pool of model instances: a set of pointers.
struct UnkModelPool_l1c09c4 {
    u64 field_0x0;
    base::global::CRntDictionary<u64, u64> objects;  // 0x8: each object its own value

    void* Create(void* owner, u32 flags) {
        void* obj = AllocateObject(0x29d0, flags);
        fn_7100198aac(obj);
        if (obj) {
            if (owner)
                fn_710019e95c(obj, owner);
            objects.InsertChecked(reinterpret_cast<u64>(obj), reinterpret_cast<u64>(obj));
        }
        return obj;
    }
};

// The made animation, shared (std::shared_ptr's layout), built from the unique one.
struct UnkSharedAnimation_l1c09c4 {
    UnkSharedFnPointee2* ptr;
    std::__shared_weak_count* ctrl;

    explicit UnkSharedAnimation_l1c09c4(UnkAnimInstancePtr&& made) {
        fn_7100008ea4(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee2>*>(this), &made, nullptr);
    }
    ~UnkSharedAnimation_l1c09c4() {
        if (ctrl)
            ctrl->__release_shared();
    }

    const std::shared_ptr<void>& Get() const { return reinterpret_cast<const std::shared_ptr<void>&>(*this); }
};

// A counted reference to an asset.
static inline UnkAssetResRef RefTo(base::core::CAsset* asset) {
    UnkAssetResRef ref;
    ++asset->ref_count;
    ref.ptr = asset;
    return ref;
}

// Whether the scene's settings show the part.
static inline bool IsShown(const CStrId& name) {
    if (name.data == &g_string_pool->empty)
        return true;
    s32 value = 1;
    bool known = fn_71001d2c54(g_unk_710b372a98, &name, &value);
    return known && value != 0;
}

static inline UnkModelPool_l1c09c4* Pool() {
    return static_cast<UnkModelPool_l1c09c4*>(g_unk_716e34c2e0);
}

static inline void SetOffset(UnkSphere* sphere, const Vector3& offset) {
    fn_71002169c4(sphere, &offset);
}

static inline void SetPosition(UnkSphere* sphere, const Vector3& position) {
    fn_7100216978(sphere, &position);
}

void fn_71001c09c4(UnkSource_710020c780* source, base::reflection::ReflectedObject* model) {
    auto* self = reinterpret_cast<UnkModelOwner_l1c09c4*>(source);
    if (self->model) {
        self->owned_transformer.reset();
        fn_710019e100(static_cast<UnkKeyOwner*>(g_unk_716e34c2e0), reinterpret_cast<u64>(self->model));
        self->model = nullptr;
    }
    self->field_0x360 = true;
    self->field_0x358 = false;
    self->field_0x70 = false;
    if (!model)
        return;

    self->model = static_cast<UnkModelInstance_l1c09c4*>(Pool()->Create(model, 0x1e));

    alignas(8) u8 storage[sizeof(UnkPoolBox)];
    UnkPoolBox* box = reinterpret_cast<UnkPoolBox*>(storage);
    fn_7100215dac(box);
    const u32 node_count = self->model->node_count;
    for (u32 i = 0; i < node_count; ++i) {
        UnkBoundsNode_l1c09c4* node = self->model->nodes[i].node;
        for (u32 k = 0; k < 8; ++k)
            ExtendBoundingBoxToContainPoint(reinterpret_cast<UnkBounded*>(box), &node->points[k]);
    }
    SetOffset(&self->sphere, fn_7100215ef4(box));
    SetPosition(&self->sphere, fn_7100077c70(self->xform.GetMatrix(), self->sphere.offset));
    Vector3 size = fn_7100215e38(box);
    fn_710021693c(&self->sphere, Length(size) * 0.5f);
    base::math::CopyMatrix(&self->model->matrix, self->xform.GetMatrix());
    fn_7100199370(reinterpret_cast<UnkSlotsInfo_ovb0176*>(self->model), 0.0f);

    if (!self->field_0x35b) {
        UnkBoneRecords_l1c09c4* bones = self->model->bones;
        const u32 count = bones->count;
        fn_7100015500(self->matrices_by_id);
        fn_7100015370(self->matrices_by_id, count);
        for (u32 i = 0; i < count; ++i) {
            const UnkBoneRecord_l1c09c4& bone = bones->values[i];
            fn_7100015344(self->matrices_by_id, bone.ref->id, bone.matrix);
        }
        fn_710019927c(reinterpret_cast<UnkBoneHost_ovb0215*>(self->model),
                      reinterpret_cast<UnkRecordsByKeyHolder_7100015250*>(self->matrices_by_id));
    }

    if (base::core::CAsset* asset = fn_71001ae318(reinterpret_cast<UnkModel_l1c09c4*>(model)->animation_source)) {
        auto* transformer = static_cast<UnkTransformer_l1c09c4*>(AllocateObject(0x60, 0xa));
        fn_7100005a88(transformer);
        UnkSharedAnimation_l1c09c4 animation(fn_7100013734(RefTo(asset)));
        transformer->SetAnimation(animation.Get(), true, -1, -1.0f);
        transformer->field_0x20 = true;
        self->owned_transformer.reset(transformer);
        self->transformer = self->owned_transformer.get();
        self->transformer->SetModel(self->model);
        self->field_0x361 = true;
    } else if (self->transformer) {
        self->transformer->SetModel(self->model);
    }

    const u32 part_count = self->model->part_count;
    for (u32 i = 0; i < part_count; ++i) {
        if (UnkModelPart_l1c09c4* part = self->model->parts[i])
            part->visible = IsShown(part->name);
    }
    self->field_0x358 = true;
    self->field_0x70 = true;
    self->field_0x361 = self->transformer || self->model->part_count != 0;
    fn_7100215e1c(box);
}
