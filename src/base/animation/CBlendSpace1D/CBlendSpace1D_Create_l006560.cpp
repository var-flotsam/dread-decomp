// base::animation::CBlendSpace1D's unit: makes the instance of a blend space resource, with an entry per sample
// of the resource (an animation or another blend space, shared).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The original has several copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x7100008bb0, so it is declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100008bb0");
}  // namespace __1
}  // namespace std
#endif

#include <functional>
#include <memory>
#include <new>
#include <utility>

#include "base/UnkAssetResRef.h"
#include "base/UnkBlockArrayPool.h"
#include "base/UnkSharedFn.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/operator_new.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::ReflectedObject;

using UnkBlendInstancePtr = std::unique_ptr<UnkSharedFnPointee, std::function<void(UnkSharedFnPointee*)>>;
using UnkPlayedPtr = std::shared_ptr<UnkSharedFnPointee>;

struct UnkBlendSpace1D13;
void CBlendSpace1D_Construct(UnkBlendSpace1D13* self);

extern UnkBlockArrayPool g_unk_7101d4b858;
extern void* g_unk_7101a191e8[];

UnkBlendInstancePtr fn_7100006560(base::core::CAsset* blend_space);

// A sample of the resource: where it is on the axis, its rate and what it plays.
struct UnkBlendSample_l006560 {
    f32 position;
    f32 rate;
    u64 field_0x8;
    base::core::CAsset* asset;  // 0x10
};

struct UnkBlendSpaceAsset_l006560 {
    u8 pad_0x0[0x58];
    CStrId name;                      // 0x58
    UnkBlendSample_l006560* samples;  // 0x60
    u32 sample_count;                 // 0x68

    const UnkBlendSample_l006560* begin() const { return samples; }
    const UnkBlendSample_l006560* end() const { return samples + sample_count; }
};

// An entry of the instance: the sample with its playing source.
struct UnkBlendEntry_l006560 {
    f32 position;
    f32 rate;
    UnkPlayedPtr source;

    UnkBlendEntry_l006560() : position(0.0f), rate(1.0f) {}
    UnkBlendEntry_l006560(UnkBlendEntry_l006560&&) = default;
};

struct UnkBlendInstance_l006560 {
    u8 pad_0x0[0x28];
    CStrId name;  // 0x28
    u8 pad_0x30[0x18];
    CRntVector<UnkBlendEntry_l006560> entries;  // 0x48
};
static_assert(__builtin_offsetof(UnkBlendInstance_l006560, entries) == 0x48, "entries");

// A new instance from the unit's pool, with the callable that gives it back: UnkBlendInstancePtr's layout, the
// callable written in place in the std::function's buffer.
struct alignas(16) UnkPooledInstance_l006560 {
    UnkBlendSpace1D13* instance;
    u64 pad_0x8;
    void** vtable;  // 0x10
    UnkBlockArrayPool* pool;
    u64 pad_0x20[2];
    void* target;  // 0x30
    u64 pad_0x38;

    explicit UnkPooledInstance_l006560(UnkBlockArrayPool* from) {
        void* block = nullptr;
        if (from->count != 0) {
            --from->count;
            block = BlockFreeList_Pop(reinterpret_cast<UnkVoicePool_b56*>(&from->list));
        }
        instance = static_cast<UnkBlendSpace1D13*>(block);
        CBlendSpace1D_Construct(instance);
        vtable = &g_unk_7101a191e8[2];
        pool = from;
        target = &vtable;
    }
    ~UnkPooledInstance_l006560() { Get().~UnkBlendInstancePtr(); }

    UnkBlendInstancePtr& Get() { return reinterpret_cast<UnkBlendInstancePtr&>(*this); }
};
static_assert(sizeof(UnkPooledInstance_l006560) == sizeof(UnkBlendInstancePtr), "UnkPooledInstance_l006560 layout");

// The made object, shared (std::shared_ptr's layout), built from the unique one.
struct UnkMadeShared_l006560 {
    UnkSharedFnPointee* ptr;
    std::__shared_weak_count* ctrl;

    explicit UnkMadeShared_l006560(UnkBlendInstancePtr&& made) {
        fn_7100008bbc(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee>*>(this), &made, nullptr);
    }
    explicit UnkMadeShared_l006560(UnkAnimInstancePtr&& made) {
        fn_7100008ea4(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee2>*>(this), &made, nullptr);
    }
    ~UnkMadeShared_l006560() {
        if (ctrl)
            ctrl->__release_shared();
    }

    void MoveTo(UnkPlayedPtr& played) { reinterpret_cast<UnkPlayedPtr&>(*this).swap(played); }
};

// shared_ptr's assignment from a unique_ptr.
template <class Unique>
inline void AssignShared_l006560(UnkPlayedPtr& played, Unique&& made) {
    UnkMadeShared_l006560(std::forward<Unique>(made)).MoveTo(played);
}

// The asset when it is an animation, else null.
static inline base::core::CAsset* AsAnimation(base::core::CAsset* asset) {
    if (!asset)
        return nullptr;
    return fn_710009d50c(reinterpret_cast<ReflectedObject*>(asset)->refl_GetDynamicClass(), fn_710000430c())
               ? asset
               : nullptr;
}

// The asset when it is a blend space, else null.
static inline base::core::CAsset* AsBlendSpace(base::core::CAsset* asset) {
    if (!asset)
        return nullptr;
    return fn_710009d50c(reinterpret_cast<ReflectedObject*>(asset)->refl_GetDynamicClass(), fn_71000092e4())
               ? asset
               : nullptr;
}

// A counted reference to the asset.
static inline UnkAssetResRef RefTo(base::core::CAsset* asset) {
    UnkAssetResRef ref;
    if (asset) {
        ++asset->ref_count;
        ref.ptr = asset;
    }
    return ref;
}

// A new entry at the end of the array.
static inline UnkBlendEntry_l006560& AddEntry(CRntVector<UnkBlendEntry_l006560>& entries) {
    u32 n = entries.count + 1;
    entries.Reserve(n);
    for (u32 i = entries.count; i < n; ++i)
        new (&entries.data[i]) UnkBlendEntry_l006560();
    entries.count = n;
    UnkBlendEntry_l006560* end = &entries.data[n];
    return n ? end[-1] : *end;
}

UnkBlendInstancePtr fn_7100006560(base::core::CAsset* blend_space) {
    UnkBlendInstancePtr result;
    if (!blend_space)
        return result;
    result = std::move(UnkPooledInstance_l006560(&g_unk_7101d4b858).Get());

    auto* space = reinterpret_cast<const UnkBlendSpaceAsset_l006560*>(blend_space);
    reinterpret_cast<UnkBlendInstance_l006560*>(result.get())->entries.Reserve(space->sample_count);
    reinterpret_cast<UnkBlendInstance_l006560*>(result.get())->name = space->name;
    for (const UnkBlendSample_l006560& sample : *space) {
        UnkBlendEntry_l006560& entry = AddEntry(reinterpret_cast<UnkBlendInstance_l006560*>(result.get())->entries);
        entry.position = sample.position;
        base::core::CAsset* asset = sample.asset;
        if (asset->asset_id.id == *reinterpret_cast<const CStrId*>(g_unk_7101d4c138))
            AssignShared_l006560(entry.source, fn_7100006560(AsBlendSpace(asset)));
        else
            AssignShared_l006560(entry.source, fn_7100013734(RefTo(AsAnimation(asset))));
        entry.rate = sample.rate;
    }
    return result;
}
