// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eee1f8 applies the setup an id
// names to a sub-area (the default one for the reserved id, else the one the id's key names) and, when it is the
// current one, refreshes its settings and picks the sub-area the camera is in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMask.h"
#include "game/UnkObjBRefArray_7100ee29a0.h"
#include "game/UnkObjB_7100ee29a0.h"
#include "game/UnkObjB_b189.h"
#include "game/UnkStrIdKeyEqual.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkSubArea_7100eee61c.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkSubareaSetupState;
struct UnkSubAreaEntry_lee2aa0;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;

void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);
void CSubAreaManager_ChangeSubAreaResources(CSubAreaManager* self, UnkSubArea* prev, UnkSubArea* cur, UnkIdSet* set,
                                            bool flag);

static inline UnkObjB_b189* ObjectOf(const WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkObjB_b189*>(handle->target) : nullptr;
}

static inline UnkObjB_b189* ObjectOf(const UnkObjBRef_7100ee29a0* node) {
    return node ? node->object : nullptr;
}

static inline UnkSubArea_7100eee61c* FindSubArea(UnkSubAreaMgr_b190* self, const CStrId* id) {
    return reinterpret_cast<UnkSubArea_7100eee61c*>(
        fn_7100ee2d84(reinterpret_cast<UnkObjMgrB_b189*>(self), id));
}

static inline UnkIter<UnkSubArea_7100eee61c> Begin(UnkSubAreaMgr_b190* self) {
    return UnkIter<UnkSubArea_7100eee61c>{reinterpret_cast<UnkSubArea_7100eee61c*>(self->field_0x860.data)};
}
static inline UnkIter<UnkSubArea_7100eee61c> End(UnkSubAreaMgr_b190* self) {
    return UnkIter<UnkSubArea_7100eee61c>{reinterpret_cast<UnkSubArea_7100eee61c*>(self->field_0x860.data) +
                                          self->field_0x860.count};
}

// std::find_if with the predicate by reference.
template <class Iter, class Pred>
inline Iter FindIf_leee1f8(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first) {
        if (pred(*first))
            break;
    }
    return first;
}

// The last sub-area object, other than `followed`, that holds the point and whose sub-area is not disabled.
static inline UnkObjB_7100ee29a0* FindAreaObjectAt(UnkSubAreaMgr_b190* self, const base::math::CVector2D& point,
                                                   const UnkObjB_b189* followed) {
    UnkObjB_7100ee29a0* best = nullptr;
    for (UnkObjBRef_7100ee29a0* node : *self->field_0x930) {
        UnkObjB_b189* named = ObjectOf(node);
        auto* object = static_cast<UnkObjB_7100ee29a0*>(named);
        u32 flags = object->vf_0x58();
        if (named != followed && (flags & 4) && object->Contains(&point)) {
            auto* area = reinterpret_cast<UnkSubArea_7100eee61c*>(fn_7100ee2aa0(self, &object->field_0x20));
            if (area && !area->field_0x105)  // not disabled
                best = object;
        }
    }
    return best;
}

void fn_7100eee1f8(void* manager, CStrId* subArea, const CStrId* setup, bool a, bool b) {
    auto* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    auto* mgr = static_cast<CSubAreaManager*>(manager);
    if (*subArea == GameManagerIdTable().field_0x11a8) {
        CSubAreaManager_ChangeSubAreaResources(mgr, nullptr, self->field_0x858, &self->field_0x248, false);
        fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->field_0x858), self->field_0x858->field_0x50,
                      *setup);
        fn_7100fabd60(reinterpret_cast<UnkSubareaSetupState*>(self->field_0x858), setup, a, true);
        return;
    }

    auto found = FindIf_leee1f8(Begin(self), End(self), UnkStrIdKeyEqual{subArea});
    if (found == End(self))
        return;
    UnkSubArea_7100eee61c* entry = found.p;

    CStrId previous = entry->field_0x50;  // the setup
    if (!fn_7100fabd60(reinterpret_cast<UnkSubareaSetupState*>(entry), setup, a,
                       entry == reinterpret_cast<UnkSubArea_7100eee61c*>(self->field_0x3f0)))
        return;

    if (entry == reinterpret_cast<UnkSubArea_7100eee61c*>(self->field_0x3f0)) {
        SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(entry), true,
                                         self->field_0x110 == 2, UnkMask(0x1c0));
        SubArea_ApplyCameraSettings(UnkSubAreaTag(), self->field_0x3f0, self->field_0x110 == 2);
        if (b) {
            CSubAreaManager_SetCurrentSubArea(mgr, self->field_0x3f0, true, false);
        } else if (previous.data != &g_string_pool->empty) {
            fn_7100fad6b0(reinterpret_cast<UnkSubareaSetupState*>(self->field_0x3f0), previous, *setup);
        }
    }
    if (!entry->field_0x105)
        fn_7100faca84(entry, entry->field_0x38);

    if (entry != reinterpret_cast<UnkSubArea_7100eee61c*>(self->field_0x3f0) || !entry->field_0x105)
        return;
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    if (!holder || !holder->camera_collision || !holder->camera_collision->target)
        return;
    UnkSubArea_7100eee61c* area = FindSubArea(self, &ObjectOf(holder->camera_collision)->field_0x20);
    if (!area) {
        if (!g_unk_7101d47310->field_0x608)
            return;
        base::math::CVector2D point;
        fn_710007b430(&point, static_cast<const base::math::CVector3D*>(fn_71010e537c(holder)));
        UnkObjB_7100ee29a0* object = FindAreaObjectAt(self, point, ObjectOf(holder->camera_collision));
        if (!object)
            return;
        area = FindSubArea(self, &object->field_0x20);
        if (!area)
            return;
    }
    CSubAreaManager_SetCurrentSubArea(mgr, reinterpret_cast<UnkSubArea*>(area), false, false);
}
