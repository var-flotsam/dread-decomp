// CAbilitySonar's unit (tools/tu_map.py unit 434): copies the registered sonar targets into the ability's own
// list, sorts it nearest first, offers each target's component the pulse until 64 were hit, and empties the
// list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilitySonar.h"
#include "game/UnkGameManager.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkAbilitySonar_l335b58;
struct UnkSonarPulses_l335b58;
struct UnkSonarTarget_l335b58;
struct UnkSonarHits_l335b58 : base::UnkCountedArray<UnkSonarTarget_l335b58*, 64> {};

// Signature as src/game/CActor/UnkRefPtrSlotReserve_b42.cpp defines it.
template <class Tag>
struct UnkSlotArray;
struct UnkTag_7100336b54;
void fn_7100336b54(UnkSlotArray<UnkTag_7100336b54>* self, u32 capacity);

UnkGameManagerIdList* fn_7100a107e4();  // The objects registered as sonar targets.

struct UnkSonarPos_l335eb8 {
    f32 x;
    f32 y;
};

// A position with a depth.
struct UnkSonarPoint_l335eb8 {
    f32 x;
    f32 y;
    f32 z;

    UnkSonarPoint_l335eb8(const UnkSonarPos_l335eb8& pos, f32 z) : x(pos.x), y(pos.y), z(z) {}
};

// A sonar target's component (CSonarTargetComponent).
struct UnkSonarComponent_l335eb8 : base::reflection::ReflectedObject {
    // Whether the pulse, spreading from `center`, reaches it.
    bool IsReached(const UnkSonarPos_l335eb8* center, f32 radius) {
        return Slot<bool (*)(UnkSonarComponent_l335eb8*, const UnkSonarPos_l335eb8*, f32)>(0x168)(this, center, radius);
    }
    void Collect(const UnkSonarPos_l335eb8* center, f32 radius, UnkSonarPulses_l335b58* pulses,
                 UnkSonarHits_l335b58* hits) {
        Slot<void (*)(UnkSonarComponent_l335eb8*, const UnkSonarPos_l335eb8*, f32, UnkSonarPulses_l335b58*,
                      UnkSonarHits_l335b58*)>(0x170)(this, center, radius, pulses, hits);
    }

private:
    template <class F>
    F Slot(u32 offset) {
        return reinterpret_cast<F>((*reinterpret_cast<void***>(this))[offset / 8]);
    }
};

// The counted handle of a target.
struct UnkSonarHandle_l335eb8 : UnkRefObject {
    UnkSonarComponent_l335eb8* component;  // 0x10
};

// base::global::CRntVector's layout, its reserve out of line.
struct UnkSonarHandles_l335eb8 : base::global::CRntVector<UnkRefPtr> {
    void Append(const UnkRefPtr& value) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        // A capacity that doesn't grow past the count (no step) hangs, as in the original.
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100336b54(reinterpret_cast<UnkSlotArray<UnkTag_7100336b54>*>(this), new_capacity);
        new (&data[count]) UnkRefPtr(value);
        ++count;
    }
};

// Orders handles by the distance of their objects from a point.
struct UnkSonarNearer_l335eb8 {
    const UnkSonarPoint_l335eb8* target;
};

// std::sort of a handle list (defined as an alias in fn_7100336ca0.cpp).
extern "C" void fn_7100336ca0();
using SortHandles_l335eb8 = void (*)(UnkRefPtr* first, UnkRefPtr* last, UnkSonarNearer_l335eb8* nearer);

struct UnkSonarActor_l335eb8 {
    u8 pad_0x0[0x64];
    f32 z;  // 0x64
};

struct UnkSonarOwner_l335eb8 {
    u8 pad_0x0[0x30];
    UnkSonarActor_l335eb8* actor;  // 0x30
};

struct UnkAbilitySonar_l335eb8 {
    u8 pad_0x0[0xc0];
    UnkSonarOwner_l335eb8* owner;  // 0xc0
    u8 pad_0xc8[0x3a0 - 0xc8];
    UnkSonarHandles_l335eb8 handles;  // 0x3a0
    u8 pad_0x3c8[0x6e0 - 0x3c8];
    UnkSonarPos_l335eb8 position;  // 0x6e0
};
static_assert(__builtin_offsetof(UnkAbilitySonar_l335eb8, handles) == 0x3a0, "layout");
static_assert(__builtin_offsetof(UnkAbilitySonar_l335eb8, position) == 0x6e0, "layout");

// Sorts the handles, nearest to the comparator's point first.
static inline void SortHandles(UnkRefPtr* first, UnkRefPtr* last, UnkSonarNearer_l335eb8 nearer) {
    reinterpret_cast<SortHandles_l335eb8>(fn_7100336ca0)(first, last, &nearer);
}

// The component the handle's object registered, when it is a sonar target's.
static inline UnkSonarComponent_l335eb8* ComponentOf(const UnkRefPtr& ref) {
    UnkSonarHandle_l335eb8* handle = static_cast<UnkSonarHandle_l335eb8*>(ref.ptr);
    UnkSonarComponent_l335eb8* component = handle ? handle->component : nullptr;
    if (component && !fn_710009d50c(component->refl_GetDynamicClass(), fn_7100a10580()))
        component = nullptr;
    return component;
}

void fn_7100335eb8(UnkAbilitySonar_l335b58* ability, UnkSonarPulses_l335b58* pulses, UnkSonarHits_l335b58& hits) {
    auto* self = reinterpret_cast<UnkAbilitySonar_l335eb8*>(ability);
    auto* targets = reinterpret_cast<UnkSonarHandles_l335eb8*>(fn_7100a107e4());
    for (UnkRefPtr* it = targets->begin(); it != targets->end(); ++it)
        self->handles.Append(*it);

    UnkSonarPoint_l335eb8 center(self->position, self->owner->actor->z);
    SortHandles(self->handles.begin(), self->handles.end(), UnkSonarNearer_l335eb8{&center});

    for (UnkRefPtr* it = self->handles.begin(); it != self->handles.end() && hits.count < 64; ++it) {
        UnkSonarComponent_l335eb8* component = ComponentOf(*it);
        if (component->IsReached(&self->position, g_tunable_ability_sonar.max_radius))
            component->Collect(&self->position, g_tunable_ability_sonar.max_radius, pulses, &hits);
    }
    self->handles.Clear();
}
