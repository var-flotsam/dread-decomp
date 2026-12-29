// CAbilityShinespark's unit (tools/tu_map.py unit 433): sends the owner actor's animation component the
// shinespark launch animation, chosen by the launch angle in its property bag unless one is already set (+0x438),
// then makes the link at +0x3d8 listen to the component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../../src/game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU56.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09c0;  // the launch angle's name

struct UnkAnimation_l3308b0 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkMovement_l3308b0 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkActor_l3308b0 {
    u8 pad_0x0[0x1f8];
    UnkMovement_l3308b0* movement;  // 0x1f8
    u8 pad_0x200[0x20];
    UnkAnimation_l3308b0* animation;  // 0x220
};

struct UnkOwner_l3308b0 {
    u8 pad_0x0[0x30];
    UnkActor_l3308b0* actor;  // 0x30
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkLink_l3308b0 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkShinespark_l3308b0 {
    u8 pad_0x0[0xc0];
    UnkOwner_l3308b0* owner;  // 0xc0
    u8 pad_0xc8[0x3d8 - 0xc8];
    UnkLink_l3308b0 link;  // 0x3d8
    u8 pad_0x3f8[0x438 - 0x3f8];
    u64 launch;  // 0x438, -1 when not chosen
};

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l3308b0(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if_not(first, last, [key](const PropertyRecord& r) { return r.key != key; }).p;
}

// Reads the float named `id` into `out`; leaves `out` as it is when the bag has none.
static inline void ReadFloat_l3308b0(PropertyBag& bag, const CStrId& id, f32* out) {
    PropertyRecord* it = FindRecord_l3308b0(bag, id.data->Key());
    if (it == bag.records.end())
        return;
    if (it->kind == 'f') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 4);
    }
}

// NON_MATCHING(minor): x10 and x11 are swapped in the record search.
void fn_71003308b0(UnkShinespark_l3308b0* self) {
    UnkActor_l3308b0* actor = self->owner->actor;
    UnkAnimation_l3308b0* animation = actor->animation;
    u64 launch = self->launch;
    if (launch == static_cast<u64>(-1)) {
        f32 degrees = 0.0f;
        ReadFloat_l3308b0(animation->bag, g_unk_71726b09c0, &degrees);
        f32 angle = degrees * 3.141592653589793 / 180.0;
        if (angle >= 0.785398163f)
            launch = 0x283fab3df14e21d8;
        else if (angle >= 0.0f)
            launch = 0xe8b06712beee9d34;
        else if (angle == -0.785398163f)
            launch = actor->movement->field_0xf9 ? 0x03028bdbb837ab80 : 0xf2987a821f6613b3;
        else
            launch = 0x001f8c3a783b3429;
    }
    UnkSendAction(animation, launch, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
    self->link.Attach(reinterpret_cast<UnkWeakTarget*>(animation));
    self->launch = static_cast<u64>(-1);
}
