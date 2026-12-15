// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eee1f8 applies the setup an id
// names to a sub-area: the default sub-area for the reserved id, otherwise the sub-area of the array at +0x860
// that the id's key names. When the current sub-area took it, its settings are handed on again; a sub-area that
// is up and still has the player's flag (or none to take) may be taken over, else the sub-area the player's actor
// or the actor whose shape holds the player's position names becomes the current one. Names and layouts are
// placeholders.
#include <algorithm>
#include "../../../src/game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMask.h"
#include "game/UnkTU2577.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;

struct UnkSubareaSetupState;
struct UnkSubAreaMgr_lee2aa0;
struct UnkSubAreaEntry_lee2aa0;
struct UnkRecB_b189;
struct UnkObjMgrB_b189;

bool fn_7100fabd60(UnkSubareaSetupState* self, const CStrId& id, bool a, bool b);
void fn_7100fad6b0(UnkSubareaSetupState* state, const CStrId& from, const CStrId& to);
void fn_7100faca84(void* self, char* source);
UnkRecB_b189* fn_7100ee2d84(UnkObjMgrB_b189* manager, const CStrId* id);
UnkSubAreaEntry_lee2aa0* fn_7100ee2aa0(UnkSubAreaMgr_lee2aa0* self, const CStrId* id);
void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);
void CSubAreaManager_ChangeSubAreaResources(CSubAreaManager* self, UnkSubArea* prev, UnkSubArea* cur, UnkIdSet* set,
                                            bool flag);

struct UnkSubAreaRec_leee1f8 {
    CStrId field_0x0;
    u8 pad_0x8[0x30];
    char field_0x38[0x18];
    CStrId field_0x50;
    u8 pad_0x58[0xad];
    u8 field_0x105;
    u8 pad_0x106[0x82];
};
static_assert(sizeof(UnkSubAreaRec_leee1f8) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkSubAreaRec_leee1f8, field_0x105) == 0x105, "layout");

// The sub-area's shape (a polygon collection when it says 0x10), whose area is at +0xa8.
struct UnkShape_leee1f8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    u8 pad_0x8[0xa0];
    u8 field_0xa8[0x10];
};

struct UnkActor_leee1f8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
    u8 pad_0x8[0x18];
    CStrId field_0x20;
    u8 pad_0x28[0x130];
    UnkShape_leee1f8* field_0x158;
};
static_assert(__builtin_offsetof(UnkActor_leee1f8, field_0x20) == 0x20, "layout");
static_assert(__builtin_offsetof(UnkActor_leee1f8, field_0x158) == 0x158, "layout");

struct UnkActorSlot_leee1f8 {
    u8 pad_0x0[0x10];
    UnkActor_leee1f8* actor;
};

struct UnkActorList_leee1f8 {
    u8 pad_0x0[8];
    UnkActorSlot_leee1f8** items;
    u32 count;
};

struct UnkPlayer_leee1f8 {
    u8 pad_0x0[0xc38];
    UnkActorSlot_leee1f8* field_0xc38;
};

struct UnkSubAreaMgr_leee1f8 {
    u8 pad_0x0[0x110];
    u32 field_0x110;
    u8 pad_0x114[0x134];
    u8 field_0x248;
    u8 pad_0x249[0x1a7];
    UnkSubAreaRec_leee1f8* field_0x3f0;
    u8 pad_0x3f8[0x460];
    UnkSubAreaRec_leee1f8* field_0x858;
    UnkSubAreaRec_leee1f8* entries;
    u32 count;
    u8 pad_0x86c[0xc4];
    UnkActorList_leee1f8* field_0x930;
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, field_0x858) == 0x858, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, count) == 0x868, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leee1f8, field_0x930) == 0x930, "layout");

static inline UnkActor_leee1f8* PlayerActor(UnkPlayer_leee1f8* player) {
    return player->field_0xc38 ? player->field_0xc38->actor : nullptr;
}

void fn_7100eee1f8(void* manager, CStrId* subArea, const CStrId* setup, bool a, bool b) {
    UnkSubAreaMgr_leee1f8* self = static_cast<UnkSubAreaMgr_leee1f8*>(manager);
    CSubAreaManager* mgr = static_cast<CSubAreaManager*>(manager);
    if (*subArea == GameManagerIdTable().field_0x11a8) {
        CSubAreaManager_ChangeSubAreaResources(mgr, nullptr, reinterpret_cast<UnkSubArea*>(self->field_0x858),
                                               reinterpret_cast<UnkIdSet*>(&self->field_0x248), false);
        fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->field_0x858), self->field_0x858->field_0x50,
                      *setup);
        fn_7100fabd60(reinterpret_cast<UnkSubareaSetupState*>(self->field_0x858), *setup, a, true);
        return;
    }
    UnkSubAreaRec_leee1f8* it =
        std::find_if(UnkIter<UnkSubAreaRec_leee1f8>{self->entries},
                     UnkIter<UnkSubAreaRec_leee1f8>{self->entries + self->count},
                     [subArea](const UnkSubAreaRec_leee1f8& r) { return r.field_0x0.data->Key() == subArea->data->Key(); })
            .p;
    if (it == self->entries + self->count)
        return;
    CStrId prev = it->field_0x50;
    if (fn_7100fabd60(reinterpret_cast<UnkSubareaSetupState*>(it), *setup, a, it == self->field_0x3f0)) {
        if (it == self->field_0x3f0) {
            SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(it), true,
                                             self->field_0x110 == 2, UnkMask(0x1c0));
            SubArea_ApplyCameraSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(self->field_0x3f0),
                                        self->field_0x110 == 2);
            if (b)
                CSubAreaManager_SetCurrentSubArea(mgr, reinterpret_cast<UnkSubArea*>(self->field_0x3f0), true, false);
            else if (prev.data != &g_string_pool->empty)
                fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->field_0x3f0), prev, *setup);
        }
        if (!it->field_0x105)
            fn_7100faca84(it, it->field_0x38);
        if (it == self->field_0x3f0 && it->field_0x105) {
            UnkPlayer_leee1f8* player = static_cast<UnkPlayer_leee1f8*>(fn_7100defcec(g_unk_7101d47310));
            if (player) {
                UnkActor_leee1f8* own = PlayerActor(player);
                if (own) {
                    UnkSubAreaRec_leee1f8* rec = reinterpret_cast<UnkSubAreaRec_leee1f8*>(
                        fn_7100ee2d84(reinterpret_cast<UnkObjMgrB_b189*>(self), &own->field_0x20));
                    if (rec) {
                        CSubAreaManager_SetCurrentSubArea(mgr, reinterpret_cast<UnkSubArea*>(rec), false, false);
                    } else if (g_unk_7101d47310->field_0x608) {
                        base::math::CVector2D pos;
                        fn_710007b430(&pos, static_cast<const base::math::CVector3D*>(fn_71010e537c(player)));
                        UnkActor_leee1f8* playerActor = PlayerActor(player);
                        UnkActor_leee1f8* best = nullptr;
                        UnkActorList_leee1f8* list = self->field_0x930;
                        UnkActorSlot_leee1f8** end_slot = list->items + list->count;
                        for (UnkActorSlot_leee1f8** slot = list->items; slot != end_slot; ++slot) {
                            UnkActor_leee1f8* actor = *slot ? (*slot)->actor : nullptr;
                            u32 flags = actor->vf_0x58();
                            if (actor != playerActor && (flags & 4)) {
                                UnkShape_leee1f8* shape = actor->field_0x158;
                                UnkShape_leee1f8* poly = shape->vf_0x18() == 0x10 ? shape : nullptr;
                                if (fn_7100d65fb0(poly->field_0xa8, &pos)) {
                                    UnkSubAreaRec_leee1f8* found = reinterpret_cast<UnkSubAreaRec_leee1f8*>(
                                        fn_7100ee2aa0(reinterpret_cast<UnkSubAreaMgr_lee2aa0*>(self),
                                                      &actor->field_0x20));
                                    if (found && !found->field_0x105)
                                        best = actor;
                                }
                            }
                        }
                        if (best) {
                            UnkSubAreaRec_leee1f8* target = reinterpret_cast<UnkSubAreaRec_leee1f8*>(
                                fn_7100ee2d84(reinterpret_cast<UnkObjMgrB_b189*>(self), &best->field_0x20));
                            if (target)
                                CSubAreaManager_SetCurrentSubArea(mgr, reinterpret_cast<UnkSubArea*>(target), false,
                                                                  false);
                        }
                    }
                }
            }
        }
    }
}
