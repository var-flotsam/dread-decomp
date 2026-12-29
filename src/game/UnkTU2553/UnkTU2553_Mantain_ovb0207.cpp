// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): copies a string into the game
// manager's +0xe88, calls the object at +0xd40, marks two blackboard sections (named by the id table) and the
// current scenario's section as locked, then runs fn_7100dfc0c8 with the "[MANTAIN]" tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;

struct UnkGroup_ovb0207 {
    u8 pad_0x0[0x60];
    bool field_0x60;
};

struct UnkTunable_ovb0207;
struct UnkTunableVtbl_ovb0207 {
    void* slots[3];
    void (*vf_0x18)(UnkTunable_ovb0207* self);
};
struct UnkTunable_ovb0207 {
    UnkTunableVtbl_ovb0207* vtbl;
};

static inline void Lock_ovb0207(CBlackboard* blackboard, const CStrId& id) {
    CBlackboard::CSection* s = fn_71010472e0(blackboard, id);
    s->data.field_0x38 = true;
    if (auto* group = static_cast<UnkGroup_ovb0207*>(s->field_0x10))
        group->field_0x60 = true;
}

bool fn_7100dfbe78(UnkGameManager* self, void* text) {
    u8* raw = reinterpret_cast<u8*>(self);
    CRntString_Assign(reinterpret_cast<base::global::CRntString*>(raw + 0xe88),
                  static_cast<const base::global::CRntString*>(text));
    UnkTunable_ovb0207* tunable = reinterpret_cast<UnkTunable_ovb0207*>(&self->field_0xd40);
    UnkTunableVtbl_ovb0207* vtbl = tunable->vtbl;
    CBlackboard* blackboard = &self->field_0x968;
    vtbl->vf_0x18(tunable);
    Lock_ovb0207(blackboard, GameManagerIdTable().field_0x1148);
    Lock_ovb0207(blackboard, GameManagerIdTable().field_0x1bd0);
    {
        CStrId id = self->field_0x608 ? fn_71011a2fbc(self->field_0x608) : base::global::CStrId::Empty();
        Lock_ovb0207(blackboard, id);
    }
    base::UnkNamedEntry a, b;
    CRntString_ConstructFromCString(&a, "[MANTAIN]");
    CRntString_ConstructFromCString(&b, "[MANTAIN]");
    bool r = fn_7100dfc0c8(self, &a, &b, false, false, true, false, false, 3);
    CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(&b));
    CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(&a));
    return r;
}
