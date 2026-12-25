// Unit 2702 (hint CAIComponent): builds a request from a hit (its collider, the other object and nine of its
// settings, with no kind and the flags 0x38) and answers it with the hit's source (fn_7101100e04).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CTakumakuAIComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace base::global {
class CFilePathStrId;
}

// The settings of a hit, as fn_71006d4d4c copies them.
struct UnkHitSettings_l100d0c {
    s32 kind;
    base::math::Vector3 origin;     // 0x4
    base::math::Vector3 direction;  // 0x10
    base::math::Vector3 normal;     // 0x1c
    u32 field_0x28;
    u32 flags;

    UnkHitSettings_l100d0c(s32 kind_, base::math::Vector3 origin_, base::math::Vector3 direction_,
                           base::math::Vector3 normal_, u32 field_0x28_, u32 flags_)
        : kind(kind_),
          origin(origin_),
          direction(direction_),
          normal(normal_),
          field_0x28(field_0x28_),
          flags(flags_) {}
};

struct UnkHitLink_l100d0c {
    u8 pad_0x0[0x10];
    void* actor;  // 0x10
};

struct UnkHitView_l100d0c {
    u8 pad_0x0[0x10];
    UnkHitLink_l100d0c* source;  // 0x10
    u8 pad_0x18[0x48];
    UnkWeakTarget* collider;          // 0x60
    UnkHitSettings_l100d0c settings;  // 0x68
    UnkWeakTarget* other;             // 0x98
};
static_assert(__builtin_offsetof(UnkHitView_l100d0c, other) == 0x98, "UnkHitView_l100d0c layout");

// A counted reference to a weak handle, dropped when it goes out of scope.
struct UnkRef_l100d0c {
    WeakHandle* handle;

    ~UnkRef_l100d0c() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

// What fn_71006d4d4c builds: weak references to the collider and the other object, and the settings.
struct UnkRequest_l100d0c {
    UnkRef_l100d0c owner;
    UnkRef_l100d0c other;
    u8 settings[0x30];
    u32 field_0x40;
};

struct UnkHitAnswer;
struct UnkHit_l167aec;

void fn_7101100e04(UnkHitAnswer* self, void* actor, UnkRequest_l100d0c* request,
                   base::global::CFilePathStrId* path);

void fn_7101100d0c(UnkHitAnswer* answer, UnkHit_l167aec* hit, base::global::CFilePathStrId* path) {
    const UnkHitView_l100d0c* view = reinterpret_cast<const UnkHitView_l100d0c*>(hit);
    const UnkHitSettings_l100d0c settings(-1, view->settings.origin, view->settings.direction,
                                          view->settings.normal, 0, 0x38);
    UnkRequest_l100d0c request;
    fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(&request), view->collider,
                  reinterpret_cast<const UnkTakumakuSettings*>(&settings), view->other);
    fn_7101100e04(answer, view->source ? view->source->actor : nullptr, &request, path);
}
