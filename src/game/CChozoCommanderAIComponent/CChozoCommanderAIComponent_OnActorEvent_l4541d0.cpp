// CChozoCommanderAIComponent's unit (665): on event 2 of one of the actors that the component's lazily resolved links
// lead to, runs the reaction for that actor (fn_7100453eec or fn_710045457c), then tells the manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "types.h"

struct CEntity;
struct UnkRecord_453eec;
struct UnkCommanderAI_l45457c;
void fn_7100453eec(UnkRecord_453eec* self);
void fn_710045457c(UnkCommanderAI_l45457c* self);

struct UnkCommanderSource_l4541d0 {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkCommanderLinked_l4541d0 {
    u8 pad_0x0[0x200];
    UnkCommanderSource_l4541d0* source;  // 0x200
};

struct UnkCommanderManager_l4541d0 {
    u8 pad_0x0[0xb13];
    bool field_0xb13;
};

// The target of a link resolved from its path on first use (state 1 becomes 2).
static inline CEntity* Target(CGameLink<CEntity>& link) {
    if (link.state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(&link.path);
            fn_710031d208(&link.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        link.state = 2;
    }
    return link.Target();
}

struct UnkCommanderAI_l4541d0 {
    u8 pad_0x0[0x15d78];
    CGameLink<CEntity> field_0x15d78;
    CGameLink<CEntity> field_0x15db8;
    CGameLink<CEntity> field_0x15df8;
    CGameLink<CEntity> field_0x15e38;
    CGameLink<CEntity> field_0x15e78;
};
static_assert(__builtin_offsetof(UnkCommanderAI_l4541d0, field_0x15e78) == 0x15e78, "layout");

static inline UnkCommanderLinked_l4541d0* Linked(void* target) {
    return static_cast<UnkCommanderLinked_l4541d0*>(fn_71004067a4(target));
}

void fn_71004541d0(UnkCommanderAI_l4541d0* self, UnkCommanderSource_l4541d0* source, s32 event) {
    if (event != 2)
        return;

    bool found = false;
    if (Target(self->field_0x15db8)) {
        UnkCommanderLinked_l4541d0* linked = Linked(Target(self->field_0x15db8));
        found = linked && linked->source == source;
    }
    if (!found && (Target(self->field_0x15e38) || Target(self->field_0x15e78))) {
        UnkCommanderSource_l4541d0* first = nullptr;
        if (Target(self->field_0x15e38)) {
            if (UnkCommanderLinked_l4541d0* linked = Linked(Target(self->field_0x15e38)))
                first = linked->source;
        }
        UnkCommanderSource_l4541d0* second = nullptr;
        if (Target(self->field_0x15e78)) {
            if (UnkCommanderLinked_l4541d0* linked = Linked(Target(self->field_0x15e78)))
                second = linked->source;
        }
        found = first == source || second == source;
    }

    if (found) {
        fn_7100453eec(reinterpret_cast<UnkRecord_453eec*>(self));
    } else {
        if (!Target(self->field_0x15d78))
            return;
        UnkCommanderLinked_l4541d0* linked = Linked(Target(self->field_0x15d78));
        if (!linked || linked->source != source)
            return;
        if (!static_cast<UnkCommanderManager_l4541d0*>(g_unk_7101d47330)->field_0xb13 && source->kind != 4)
            fn_710045457c(reinterpret_cast<UnkCommanderAI_l45457c*>(self));
    }
    fn_7101199818(g_unk_7101d47330, self);
}
