// UnkTU1376 (CDoorLifeComponent's unit): the door's player sensing. Closes the door when the player's shape is
// in the outer box and clear of the door's own shape, and re-arms once it is found further in. Names and
// layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/CCharacterMovement.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkContactPointA5_b61.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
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

bool fn_71008d4e14(UnkDoorLife_b44a2* self);

struct UnkSenseShape_l8d9f54 {
    virtual void vf_0x0();
    u8 pad_0x8[0x40 - 0x8];
    u8 geometry[0x10];  // 0x40
    struct {
        u8 geometry[0x10];
    } previous;  // 0x50
    bool dirty;  // 0x60
    u8 pad_0x61[8];
    bool use_geometry;  // 0x69
    void Update() {
        typedef void (*Fn)(UnkSenseShape_l8d9f54*);
        (*reinterpret_cast<Fn**>(this))[0x98 / 8](this);
    }
    const u8* Geometry() {
        if (dirty)
            Update();
        return geometry;
    }
    const u8* CurrentGeometry() {
        if (dirty)
            Update();
        if (use_geometry)
            return geometry;
        return previous.geometry;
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

struct UnkSenseDef_l8d9f54 {
    u8 pad_0x0[0x128];
    bool enabled;
};

struct UnkSenseDoor_l8d9f54 {
    u8 pad_0x0[0x30];
    UnkSenseOwner_l8d9f54* owner;  // 0x30
    u8 pad_0x38[0x41b - 0x38];
    bool closed;  // 0x41b
    u8 pad_0x41c[0x7a4 - 0x41c];
    u8 box_inner[0x10];  // 0x7a4
    u8 box_outer[0x10];  // 0x7b4
    u8 pad_0x7c4[0x9f8 - 0x7c4];
    UnkSenseDef_l8d9f54* def;  // 0x9f8
    u8 pad_0xa00[0xaf8 - 0xa00];
    u8 timer[8];  // 0xaf8
};

static inline bool Overlaps(const u8* box, const u8* geometry, UnkContactBuffer<4>& contacts) {
    return fn_710012b330(reinterpret_cast<const UnkBox2D*>(box), geometry, &contacts, true);
}

void fn_71008d9f54(UnkDoorLife_b44a2* door) {
    UnkSenseDoor_l8d9f54* self = reinterpret_cast<UnkSenseDoor_l8d9f54*>(door);
    if (!self->def->enabled)
        return;
    auto* player = reinterpret_cast<UnkSensePlayer_l8d9f54*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->field_0x200)
        return;
    auto* shape = reinterpret_cast<UnkSenseShape_l8d9f54*>(fn_7100976588(player->field_0x200));
    if (!shape)
        return;
    UnkContactBuffer<4> contacts;
    contacts.count = 0;
    if (Overlaps(self->box_outer, shape->Geometry(), contacts)) {
        if (fn_7100df5740(g_unk_7101d47310))
            return;
        if (!fn_71008d4e14(door))
            return;
        UnkCollisionContainer* collision = self->owner->collision;
        if (!collision)
            return;
        auto* own = reinterpret_cast<UnkSenseShape_l8d9f54*>(fn_71008640a4(collision, &g_unk_7172731720));
        contacts.count = 0;
        if (!own)
            return;
        if (Overlaps(own->Geometry(), shape->Geometry(), contacts))
            return;
        if (fn_710002fb70(self->timer))
            return;
        fn_71008d2c28(reinterpret_cast<UnkTimelineUserA5_b61*>(door), &g_unk_710164b0d8);
        fn_71008d498c(door, false, false, false);
        self->closed = true;
    } else if (self->closed) {
        contacts.count = 0;
        if (!Overlaps(self->box_outer, shape->CurrentGeometry(), contacts))
            return;
        contacts.count = 0;
        if (Overlaps(self->box_inner, shape->Geometry(), contacts))
            self->closed = false;
    }
}
