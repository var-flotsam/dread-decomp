// UnkTU1501 (CSamusMovement's unit, tools/tu_map.py unit 1501): picks Samus's stealth animation. While a
// schedule-stealth track runs, only sets the flag at +0x51d4; otherwise asks the tweak-stealth (or
// tweak-stealth-end) track to fill in a request and plays it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "types.h"

struct UnkStealthTunable_l9e4598 {
    u8 pad_0x0[0x38];
    bool field_0x38;
    bool field_0x39 : 1;
};

struct UnkStealthState_l9e4598 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};

struct UnkStealthMovement_l9e4598 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x3a8 - 0x38];
    bool field_0x3a8;
    u8 pad_0x3a9[0x7e4 - 0x3a9];
    bool stealth;  // 0x7e4
    u8 pad_0x7e5[0x2d08 - 0x7e5];
    UnkStealthState_l9e4598* field_0x2d08;
    u8 pad_0x2d10[0x51d4 - 0x2d10];
    bool scheduled;  // 0x51d4
};

// Whether a query found a track with an action.
static inline bool HasSources_l9e4598(const UnkTrackQuery& query) {
    return query.result && static_cast<UnkTrackRecord*>(query.result)->sAction.data != &g_string_pool->empty;
}

static inline UnkTrackRecord_ovb0082* Track_l9e4598(const UnkTrackQuery& query) {
    return reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result);
}

void fn_71009e4598(UnkSamusMovementUpdate* movement) {
    UnkStealthMovement_l9e4598* self = reinterpret_cast<UnkStealthMovement_l9e4598*>(movement);
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, fn_7100d263b8())) {
        self->scheduled = true;
        return;
    }
    self->scheduled = false;

    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    request.insertFlags.bits |= 1;

    if (self->stealth) {
        if (fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) && self->field_0x3a8) {
            UnkStealthState_l9e4598* state = self->field_0x2d08;
            if (!state || state->field_0x10 != 3)
                request.action = 0xf646dbcca84b1693;
        }
        UnkTrackQuery query = {fn_7100d33d28(), nullptr, -1.0f};
        if (UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220)) {
            fn_710117b08c(animation, &query);
            if (HasSources_l9e4598(query)) {
                const UnkStealthTunable_l9e4598* tunable =
                    reinterpret_cast<const UnkStealthTunable_l9e4598*>(&g_tunable_player_movement);
                if (!fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xc5528c327ce1413a,
                                   false) ||
                    (!tunable->field_0x38 && tunable->field_0x39))
                    Track_l9e4598(query)->vf_0x18(&request);
            }
        }
    } else {
        UnkTrackQuery query = {fn_7100d342c8(), nullptr, -1.0f};
        if (UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220)) {
            fn_710117b08c(animation, &query);
            if (HasSources_l9e4598(query))
                Track_l9e4598(query)->vf_0x18(&request);
        }
    }

    if (request.action != -1)
        CAnimationComponent_SendActionRequestRecordToTrack(static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220),
                      reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}
