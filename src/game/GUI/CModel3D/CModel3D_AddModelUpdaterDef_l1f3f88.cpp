// GUI::CModel3D unit: creates the model updater component's def, names it "MODELUPDATER" and appends it
// to the character class's component defs. Names and layouts are placeholders.
#include "types.h"
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponentDef.h"
#include "game/UnkKeyId_b0129.h"
#include "reflected/CActorComponentDef.h"

using base::global::CStrId;

namespace base {
namespace core {
class CAsset;
}
}  // namespace base

// A registered class as a factory: the instance size at +0x18 and its constructor at +0x28.
struct UnkRegClassView_l1f3f88 {
    u8 pad_0x0[0x18];
    u64 field_0x18;  // 0x18
    u8 pad_0x20[8];
    void (*field_0x28)(void*);  // 0x28
};

struct UnkCharClass_l1f3f88 {
    u8 pad_0x0[0xa0];
    base::global::CRntVector<CActorComponentDef*> field_0xa0;  // 0xa0
};

// The "MODELUPDATER" id, built on first use and released at exit.
struct UnkModelUpdaterId_l1f3f88 {
    base::global::StrIdBase field_0x0;  // 0x0
    UnkModelUpdaterId_l1f3f88() : field_0x0("MODELUPDATER", true) {
        fn_7100000250(CStrId_Destroy, this, g_unk_7101a19000);
    }
};

inline const CStrId& ModelUpdaterId_l1f3f88() {
    static UnkModelUpdaterId_l1f3f88 s_id;
    return static_cast<const CStrId&>(s_id.field_0x0);
}

// Creates an instance of the registered class when it is an actor component def.
static inline CActorComponentDef* CreateDef(UnkRegClass_b0129* reg) {
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(reg),
                       reinterpret_cast<const base::reflection::CType*>(fn_71002525c0())))
        return nullptr;
    const UnkRegClassView_l1f3f88* c = reinterpret_cast<const UnkRegClassView_l1f3f88*>(reg);
    if (!c->field_0x28)
        return nullptr;
    void* p = GetDefaultAllocator()->Allocate(c->field_0x18, 8, 5);
    if (p)
        c->field_0x28(p);
    return static_cast<CActorComponentDef*>(p);
}

static inline void SetClassName(CActorComponentDef* def, CStrId name) {
    def->type = name;
}

CActorComponentDef* fn_71011f3f88(base::core::CAsset* char_class) {
    UnkCharClass_l1f3f88* self = reinterpret_cast<UnkCharClass_l1f3f88*>(char_class);
    UnkRegClass_b0129* reg = fn_7100253834(reinterpret_cast<const UnkKeyId_b0129*>(&fn_710116f89c()->sName));
    CActorComponentDef* def = CreateDef(reg);
    def->name = ModelUpdaterId_l1f3f88();
    SetClassName(def, fn_710116f89c()->sName);
    self->field_0xa0.PushBack(def);
    return def;
}
