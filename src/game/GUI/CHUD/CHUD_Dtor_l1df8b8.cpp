// GUI::CHUD's unit (tools/tu_map.py unit 2751): the HUD's destructor. It releases the path slot, unhooks
// its listeners from their sets, frees its two arrays, drops its counted references and runs the base GUI
// object's destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/DeferredSet.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CGunComponent.h"
#include "game/GUI/CHUD.h"
#include "game/UnkGuiDisplayObject.h"
#include "game_s2/UnkOwnedList.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkClone_fn_71011e83dc;
struct UnkClone_fn_71011e824c;
struct UnkClone_fn_71011e80bc;
struct UnkClone_fn_71011e7f2c;
struct UnkClone_fn_710071294c;
extern template void base::DeferredSet<UnkClone_fn_71011e83dc>::Remove(UnkClone_fn_71011e83dc*);
extern template void base::DeferredSet<UnkClone_fn_71011e824c>::Remove(UnkClone_fn_71011e824c*);
extern template void base::DeferredSet<UnkClone_fn_71011e80bc>::Remove(UnkClone_fn_71011e80bc*);
extern template void base::DeferredSet<UnkClone_fn_71011e7f2c>::Remove(UnkClone_fn_71011e7f2c*);
extern template void base::DeferredSet<UnkClone_fn_710071294c>::Remove(UnkClone_fn_710071294c*);

// How a listener leaves the set it is registered in.
struct UnkHudVoidSet {
    using Set = base::DeferredSet<void>;
    static void Remove(Set* set, void* listener) { fn_71004f3ea4(set, listener); }
};

struct UnkHudGunSet {
    using Set = void;
    static void Remove(Set* set, void* listener) { fn_7100840f50(set, static_cast<void**>(listener)); }
};

struct UnkHudAISet {
    using Set = void;
    static void Remove(Set* set, void* listener) { fn_71004567dc(set, static_cast<void**>(listener)); }
};

template <class T>
struct UnkHudCloneSet {
    using Set = base::DeferredSet<T>;
    static void Remove(Set* set, void* listener) { set->Remove(static_cast<T*>(listener)); }
};

// A callback bound to the HUD, registered in a set while `set` is not null.
template <class Kind>
struct UnkHudListener {
    typename Kind::Set* set;
    void* object;
    void (*function)();

    ~UnkHudListener() {
        if (set) {
            Kind::Remove(set, this);
            set = nullptr;
        }
        function = nullptr;
        object = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkHudRef {
    UnkRefObject* ptr;

    ~UnkHudRef() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// A string id and file path with the resource they resolve to.
struct UnkHudPathSlot {
    base::core::CAssetLink value;

    ~UnkHudPathSlot() {
        fn_7100027044(&value);
        if (base::core::CAsset* r = value.resource) {
            if (--r->ref_count == 0)
                fn_710001737c(r);
        }
    }
};

struct UnkHud {
    void** vtable;
    u8 pad_0x8[0x238];
    UnkHudListener<UnkHudAISet> field_0x240;
    bool field_0x258;
    UnkHudRef refs[18];  // 0x260
    base::global::CRntVector<void*> field_0x2f0;
    u8 pad_0x318[0x28];
    UnkOwnedList owned;  // 0x340
    UnkHudListener<UnkHudCloneSet<UnkClone_fn_710071294c>> field_0x368;
    UnkHudListener<UnkHudCloneSet<UnkClone_fn_71011e7f2c>> field_0x380;
    UnkHudListener<UnkHudCloneSet<UnkClone_fn_71011e80bc>> field_0x398;
    UnkHudListener<UnkHudVoidSet> field_0x3b0;
    UnkHudListener<UnkHudCloneSet<UnkClone_fn_71011e824c>> field_0x3c8;
    UnkHudListener<UnkHudGunSet> field_0x3e0;
    UnkHudListener<UnkHudGunSet> field_0x3f8;
    UnkHudListener<UnkHudGunSet> field_0x410;
    UnkHudListener<UnkHudVoidSet> field_0x428;
    UnkHudListener<UnkHudVoidSet> field_0x440;
    UnkHudListener<UnkHudVoidSet> field_0x458;
    UnkHudListener<UnkHudCloneSet<UnkClone_fn_71011e83dc>> field_0x470;
    UnkHudListener<UnkHudVoidSet> field_0x488;
    u32 field_0x4a0;
    bool field_0x4a4;
    UnkHudPathSlot path;  // 0x4a8
};
static_assert(__builtin_offsetof(UnkHud, owned) == 0x340, "layout");
static_assert(__builtin_offsetof(UnkHud, path) == 0x4a8, "layout");

void fn_71011df8b8(UnkHud* self) {
    self->vtable = &g_unk_7101cb6040[2];
    self->path.~UnkHudPathSlot();
    self->field_0x488.~UnkHudListener();
    self->field_0x470.~UnkHudListener();
    self->field_0x458.~UnkHudListener();
    self->field_0x440.~UnkHudListener();
    self->field_0x428.~UnkHudListener();
    self->field_0x410.~UnkHudListener();
    self->field_0x3f8.~UnkHudListener();
    self->field_0x3e0.~UnkHudListener();
    self->field_0x3c8.~UnkHudListener();
    self->field_0x3b0.~UnkHudListener();
    self->field_0x398.~UnkHudListener();
    self->field_0x380.~UnkHudListener();
    self->field_0x368.~UnkHudListener();
    self->owned.~UnkOwnedList();
    self->field_0x2f0.Free();
    for (s32 i = 17; i >= 0; --i)
        self->refs[i].~UnkHudRef();
    self->field_0x240.~UnkHudListener();
    fn_71011d8e90(reinterpret_cast<UnkGuiContainer_l1d8e90*>(self));
}
