// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): reloads the scenario named at +0x7f0
// with the blackboard at +0xbf8, restoring the saved string list and callback first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerReload.h"
#include "game/UnkPtrList.h"
#include "game/UnkPtrListNode.h"
#include "game/UnkReloadCallback.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntString;

struct UnkUserDataOwner;
struct UnkStrVector;

template <class T, u64 Size, void (*Ctor)(T*)>
static inline T* Singleton_dfeb10(T*& instance) {
    if (!instance) {
        T* p = static_cast<T*>(AllocateObject(Size, 0x3f));
        Ctor(p);
        instance = p;
    }
    return instance;
}

static_assert(__builtin_offsetof(UnkGameManagerReload, field_0x7f0) == 0x7f0, "layout");
static_assert(__builtin_offsetof(UnkGameManagerReload, field_0xbf8) == 0xbf8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerReload, field_0x1ac0) == 0x1ac0, "layout");

s32 fn_7100dfeb10(UnkGameManager* manager, bool flag) {
    auto* self = reinterpret_cast<UnkGameManagerReload*>(manager);
    fn_7101203768(Singleton_dfeb10<UnkUserDataOwner, 0x2b8, fn_710120320c>(g_unk_7101d47308));
    fn_7100dee46c(manager);
    UnkPtrList blackboards;
    blackboards.PushBack(self->field_0xbf8);
    CRntString name(self->field_0x7f0);
    self->SetPending(self->field_0x1ac0, &self->field_0x1ab0);
    UnkUserDataOwner* owner = Singleton_dfeb10<UnkUserDataOwner, 0x2b8, fn_710120320c>(g_unk_7101d47308);
    CRntString none(g_empty_text);
    return fn_71012034b0(owner, 0, &self->field_0x7f0, &name, &blackboards, true,
                         reinterpret_cast<void (*)()>(&fn_7100df7468), flag, &none);
}
