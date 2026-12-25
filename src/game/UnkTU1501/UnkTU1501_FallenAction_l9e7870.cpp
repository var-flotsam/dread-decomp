// CSamusMovement's unit (tools/tu_map.py, unit 1501): the action that moves a lying Samus away from a near edge, from the
// CCharClassAllowFallendRepositionTrack that is playing: its first one for an edge nearer than 42 units on one side, its
// second one for the other side, none for edges nearer than 84 on both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU363.h"
#include "types.h"

using base::UnkPooledString;

struct UnkMove_b152;

// What the movement found on one side: which (-1: nothing), its layer (0xff: none) and how far away it is.
struct UnkEdge_l9e7870 {
    s16 id;
    u8 layer;
    u8 pad_0x3[9];
    f32 distance;  // 0xc

    UnkEdge_l9e7870() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkEdge_l9e7870() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsSet() const { return id != -1 && layer != 0xff; }
};

struct UnkMovement_l9e7870 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30

    void vf_0x2e8(UnkEdge_l9e7870* front, bool* front_blocked, UnkEdge_l9e7870* back, bool* back_blocked) {
        typedef void (*FindEdgesFn)(UnkMovement_l9e7870*, UnkEdge_l9e7870*, bool*, UnkEdge_l9e7870*, bool*);
        reinterpret_cast<FindEdgesFn>(vtable[0x2e8 / 8])(this, front, front_blocked, back, back_blocked);
    }
};

// The CCharClassAllowFallendRepositionTrack record: two actions.
struct UnkFallenTrack_l9e7870 {
    u8 pad_0x0[0x18];
    UnkPooledString first;   // 0x18
    UnkPooledString second;  // 0x20
};

static inline UnkFallenTrack_l9e7870& TrackOf(const UnkTrackQuery& query) {
    return *reinterpret_cast<UnkFallenTrack_l9e7870*>(query.result);
}

static inline UnkPooledString* NoAction() { return reinterpret_cast<UnkPooledString*>(&g_empty_str_id); }

inline bool IsNamed_l9e7870(const UnkPooledString& id) { return id.data != &g_string_pool->empty; }

UnkPooledString* fn_71009e7870(UnkMove_b152* move) {
    UnkMovement_l9e7870* self = reinterpret_cast<UnkMovement_l9e7870*>(move);
    if (!self->actor->field_0x220)
        return NoAction();
    UnkTrackQuery query = {fn_7100bf1f28(), nullptr, -1.0f};
    fn_710117b08c(static_cast<UnkAnimationComponent*>(self->actor->field_0x220), &query);
    if (!query.result)
        return NoAction();

    UnkEdge_l9e7870 front;
    UnkEdge_l9e7870 back;
    bool front_blocked = false;
    bool back_blocked = false;
    self->vf_0x2e8(&front, &front_blocked, &back, &back_blocked);
    if (back.IsSet() && front.IsSet() && back.distance < 84.0f && front.distance < 84.0f)
        return NoAction();

    // How far to move: positive away from the back edge, negative away from the front one.
    f32 move_by = 0.0f;
    if (back.IsSet() && back.distance < 42.0f) {
        if (!back_blocked)
            move_by = 42.0f - back.distance;
    } else if (front.IsSet() && front.distance < 42.0f) {
        if (!front_blocked)
            move_by = -(42.0f - front.distance);
    }

    UnkPooledString* action = NoAction();
    if (move_by > 0.0f && IsNamed_l9e7870(TrackOf(query).first))
        action = &TrackOf(query).first;
    else if (move_by < 0.0f && IsNamed_l9e7870(TrackOf(query).second))
        action = &TrackOf(query).second;
    return action;
}
