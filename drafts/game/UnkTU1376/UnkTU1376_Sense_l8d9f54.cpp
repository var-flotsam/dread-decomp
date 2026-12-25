// UnkTU1376 (CDoorLifeComponent's unit): the door's player sensing. While the player's shape touches the door's
// first box and the door's own collision shape does not, it starts the door (once); once the player leaves
// it clears the started flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharacterMovement.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "game/UnkContactPointA5_b61.h"
#include "game/malloc.h"
#include "types.h"

struct UnkPlayer;
struct UnkFlagged;
struct UnkShape;
struct UnkBox2D;
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPointA5_b61 points[N];
};

extern const u64 g_unk_710164b0d8;
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172731720;

bool fn_71008d4e14(void* self);

struct UnkSenseShape_l8d9f54 {
    virtual void vf_0x0();
    u8 pad_0x8[0x40 - 0x8];
    u8 geometry[0x10];
    u8 alt_geometry[0x10];
    bool dirty;
    u8 pad_0x61[8];
    bool use_alt;
    void Update() {
        typedef void (*Fn)(UnkSenseShape_l8d9f54*);
        (*reinterpret_cast<Fn**>(this))[0x98 / 8](this);
    }
};

struct UnkSensePlayer_l8d9f54 {
    u8 pad_0x0[0x200];
    UnkFlagged* field_0x200;
};

struct UnkSenseOwner_l8d9f54 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;
};

struct UnkSenseFlag_l8d9f54 {
    u8 pad_0x0[0x128];
    bool enabled;
};

struct UnkSenseDoor_l8d9f54 {
    u8 pad_0x0[0x30];
    UnkSenseOwner_l8d9f54* owner;
    u8 pad_0x38[0x7a4 - 0x38];
    u8 box_inner[0x10];  // 0x7a4
    u8 box_outer[0x10];  // 0x7b4
    u8 pad_0x7c4[0x9f8 - 0x7c4];
    UnkSenseFlag_l8d9f54* flag;
    u8 pad_0xa00[0xaf8 - 0xa00];
    u8 timer[0x41b - 0x0 + 0xaf8 - 0xaf8];
};

static inline bool Touches(const u8* box, UnkSenseShape_l8d9f54* shape, UnkContactBuffer<4>& contacts) {
    contacts.count = 0;
    if (shape->dirty)
        shape->Update();
    return fn_710012b330(reinterpret_cast<const UnkBox2D*>(box), shape->geometry, &contacts, true);
}

void fn_71008d9f54(UnkSenseDoor_l8d9f54* self) {
    if (!self->flag->enabled)
        return;
    auto* player = reinterpret_cast<UnkSensePlayer_l8d9f54*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->field_0x200)
        return;
    auto* shape = reinterpret_cast<UnkSenseShape_l8d9f54*>(fn_7100976588(player->field_0x200));
    if (!shape)
        return;
    UnkContactBuffer<4> contacts;
    bool* started = reinterpret_cast<bool*>(reinterpret_cast<u8*>(self) + 0x41b);
    if (Touches(self->box_outer, shape, contacts)) {
        if (fn_7100df5740(g_unk_7101d47310))
            return;
        if (!fn_71008d4e14(self))
            return;
        UnkCollisionContainer* collision = self->owner->collision;
        if (!collision)
            return;
        auto* own = reinterpret_cast<UnkSenseShape_l8d9f54*>(fn_71008640a4(collision, &g_unk_7172731720));
        if (!own)
            return;
        if (Touches(own->geometry, shape, contacts))
            return;
        if (fn_710002fb70(reinterpret_cast<u8*>(self) + 0xaf8))
            return;
        fn_71008d2c28(reinterpret_cast<UnkTimelineUserA5_b61*>(self), &g_unk_710164b0d8);
        fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(self), 0, 0, 0);
        *started = true;
    } else if (*started) {
        contacts.count = 0;
        if (shape->dirty)
            shape->Update();
        const u8* box = shape->use_alt ? shape->alt_geometry : shape->geometry;
        if (!fn_710012b330(reinterpret_cast<const UnkBox2D*>(self->box_outer), box, &contacts, true))
            return;
        if (Touches(self->box_inner, shape, contacts))
            *started = false;
    }
}
