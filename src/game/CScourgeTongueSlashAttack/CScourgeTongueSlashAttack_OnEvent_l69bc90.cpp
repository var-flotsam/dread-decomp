// CScourgeTongueSlashAttack unit: handles an animation event: on kind 3 picks the attack's phase from the
// event's id, on kind 1 plays the slash action that goes with the id (or runs the follow-up step).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "types.h"

struct UnkScourgeEventId_l69bc90 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkScourgeEventDef_l69bc90 {
    u8 pad_0x0[0x38];
    UnkScourgeEventId_l69bc90* def;  // 0x38
};

struct UnkScourgeEventData_l69bc90 {
    u8 pad_0x0[0x10];
    UnkScourgeEventDef_l69bc90* source;  // 0x10
};

struct UnkScourgeEvent_l69bc90 {
    s32 kind;                          // 0x0
    UnkScourgeEventData_l69bc90* data;  // 0x8
};

struct UnkScourgeOwner_l69bc90 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkScourgeSlash_l69bc90 {
    u8 pad_0x0[0x8];
    UnkScourgeOwner_l69bc90* owner;  // 0x8
    u8 pad_0x10[0x34 - 0x10];
    s32 phase;  // 0x34
};

// The three slash events.
__attribute__((visibility("hidden"))) extern UnkScourgeEventId_l69bc90* g_unk_7172704950;
__attribute__((visibility("hidden"))) extern UnkScourgeEventId_l69bc90* g_unk_7172704958;
__attribute__((visibility("hidden"))) extern UnkScourgeEventId_l69bc90* g_unk_7172704960;

void fn_710069bfe8(UnkScourgeSlash_l69bc90* self);

static const u64 kActionSlashA = 0xeae407a9663038b1;
static const u64 kActionSlashB = 0x5be4e30ac47ed5c2;
static const u64 kActionSlashC = 0xe89c493d56876bf8;

inline bool IsSlashEvent(u64 id) {
    return g_unk_7172704950->id == id || g_unk_7172704958->id == id || g_unk_7172704960->id == id;
}

inline bool IsSlashAction(u64 id) {
    return id == kActionSlashC || id == kActionSlashB || id == kActionSlashA;
}

inline s64 SlashActionFor(u64 id) {
    if (g_unk_7172704950->id == id)
        return kActionSlashA;
    if (g_unk_7172704958->id == id)
        return kActionSlashB;
    return g_unk_7172704960->id == id ? kActionSlashC : -1;
}

bool fn_710069bc90(UnkScourgeSlash_l69bc90* self, UnkScourgeEvent_l69bc90* event) {
    if (!event->data || !event->data->source)
        return false;
    u64 id = event->data->source->def->id;

    if (event->kind == 3) {
        if (id == 0x30efb9c47241e57e)
            self->phase = 3;
        else if (IsSlashEvent(id))
            self->phase = 4;
        else if (IsSlashAction(id))
            self->phase = 5;
    }

    if (event->kind == 1) {
        if (IsSlashEvent(id)) {
            UnkStruct_7101176ea8* animation = self->owner->animation;
            if (animation) {
                ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                            base::global::timeline::AllLayers().bits);
                request.action = SlashActionFor(id);
                CAnimationComponent_SendActionRequestRecordToTrack(
                    animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
            }
        } else if (IsSlashAction(id)) {
            fn_710069bfe8(self);
        }
    }
    return true;
}
