// CAbilityMultiLockon's unit (tools/tu_map.py, unit 431): has the actordef factory load the five
// lock-on missile marker definitions and, for each that is an entity, deactivates it and keeps its
// weak handle in its aim slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The unit's statics read here: the definitions' type (built by its initialiser, fn_710031d5f0), and the function's
// marker names with their guard.
struct UnkMarkerStatics_l31833c {
    base::global::StrIdBase marker_type;
    u64 guard;              // 0x8
    CRntString markers[5];  // 0x10
};
extern UnkMarkerStatics_l31833c g_unk_71726af980 __attribute__((visibility("hidden")));
void fn_710031d5a0() __attribute__((visibility("hidden")));  // the names' destructor

// The actordef type id a definition is loaded as.
struct alignas(8) UnkMarkerDefType_l31833c {
    u32 id;
    UnkMarkerDefType_l31833c(u32 type) : id(type) {}
    // The factory's view of it.
    operator const UnkPowerUpLifeType_b52&() const { return *reinterpret_cast<const UnkPowerUpLifeType_b52*>(this); }
};

// Has the actordef factory load the marker definition `path` names (actordef type 0xe).
static inline ReflectedObject* LoadMarker(const CRntString& path) {
    return reinterpret_cast<ReflectedObject*>(fn_710119438c(
        g_unk_71726a0220, reinterpret_cast<const char*>(&path), &static_cast<CStrId&>(g_unk_71726af980.marker_type),
        UnkMarkerDefType_l31833c(0xe), nullptr));
}

struct UnkMultiLockon_l31833c {
    u8 pad_0x0[0x3a0];
    WeakHandle* slots[5];  // 0x3a0
};

void fn_710031833c(UnkMultiLockon_l31833c* self) {
    UnkMarkerStatics_l31833c& statics = g_unk_71726af980;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&statics.guard)) {
            new (&statics.markers[0]) CRntString("lockonmissilemarker01");
            new (&statics.markers[1]) CRntString("lockonmissilemarker02");
            new (&statics.markers[2]) CRntString("lockonmissilemarker03");
            new (&statics.markers[3]) CRntString("lockonmissilemarker04");
            new (&statics.markers[4]) CRntString("lockonmissilemarker05");
            __cxa_atexit(reinterpret_cast<void (*)(void*)>(fn_710031d5a0), nullptr, g_unk_7101a19000);
            __cxa_guard_release(&statics.guard);
        }
    }
    for (u32 i = 0; i < 5; ++i) {
        ReflectedObject* marker = LoadMarker(statics.markers[i]);
        if (!marker || !fn_710009d50c(marker->refl_GetDynamicClass(), fn_7100d70c20()))
            continue;
        fn_7100232864(reinterpret_cast<UnkEntityState*>(marker), false);
        AssignRef(&self->slots[i], fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(marker)));
    }
}
