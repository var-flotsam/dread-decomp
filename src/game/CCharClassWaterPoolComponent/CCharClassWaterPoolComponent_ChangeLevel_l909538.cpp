// CCharClassWaterPoolComponent (unit 1396): moves the pool `delta` levels up or down, plays the matching
// "move" action on every entry's object and nav mesh item, and stores the level in the scenario's blackboard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkActionSend.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU341.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "game/UnkTU57.h"
#include "game/UnkTU83.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"

#include <string>

using base::global::CRntString;
using base::global::CStrId;

extern UnkProperty g_unk_7172734638;  // "ChangeIdx"

// A callback set (vtable 0x7101a33fa0 over the base 0x7101a20998) with a lazily resolved handle.
struct UnkWaterSet_l909538 {
    void* vtable;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef handle;           // 0x38

    UnkWaterSet_l909538() : vtable(&g_unk_7101a20998[2]), callbacks(), state(0) {
        vtable = &g_unk_7101a33fa0[2];
        handle.ptr = nullptr;
    }

    // The counted object, resolved first when it is pending.
    UnkCountedWater_b51* Counted() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(&callbacks);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkCountedWater_b51*>(handle.ptr);
    }

    void* Object() {
        UnkCountedWater_b51* counted = Counted();
        return counted ? counted->field_0x10 : nullptr;
    }
};

// The set with a level; value-initialised when the array grows.
struct UnkWaterLevelEntry_l909538 {
    UnkWaterSet_l909538 set;
    f32 level = -1.0f;  // 0x40
};
static_assert(sizeof(UnkWaterLevelEntry_l909538) == 0x48);

struct UnkWaterLevelVector_l909538 {
    UnkWaterLevelEntry_l909538* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_710090d00c(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(this), n); }

    // Value-initialises the elements up to `n`.
    void Construct(u32 n) {
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkWaterLevelEntry_l909538();
        count = n;
    }

    // Declared `inline` as CRntVector::GrowAt is: the hint inlines it.
    inline UnkWaterLevelEntry_l909538& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 cap = capacity;
            if (cap <= index && step != 0)
                cap = (index / step + 1) * step;
            Reserve(cap);
            u32 n = index + 1;
            Reserve(n);
            Construct(n);
        }
        return data[index];
    }
};

// What an entry's handle names, seen as the object its actions are sent to.
struct UnkWaterActor_l909538 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

// An action's id, passed by value through memory as the flag sets are.
struct UnkActionKey_l909538 {
    u64 value;
    UnkActionKey_l909538(const CRntString& name) { fn_7100066630(&value, &name); }
    UnkActionKey_l909538(const UnkActionKey_l909538& other) : value(other.value) {}
};

// UnkSendAction (game/UnkActionSend.h) with the id still in its own type.
static inline void SendAction_l909538(void* target, UnkActionKey_l909538 id, u64 track, UnkFlags_7101176ea8 flags,
                                      UnkFlags_7101176ea8 layers) {
    CAnimationComponent_SendActionToTrack(
        target, id.value, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags),
        &g_action_blend_time_default, &g_anim_time_ref_start,
        reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

struct UnkWaterPropId_l909538 {
    u64 words[2];
};

struct UnkWaterPool_l909538 {
    void** vtable;
    u8 pad_0x8[0x28];
    void* owner;  // 0x30
    u8 pad_0x38[0xc90 - 0x38];
    UnkWaterLevelVector_l909538 entries;  // 0xc90
    u8 pad_0xcb8[0xcd0 - 0xcb8];
    base::global::CRntSmallDictionary<CStrId, UnkWaterPropId_l909538> properties;  // 0xcd0
    s32 index;           // 0xcf8
    s32 previous_index;  // 0xcfc
    base::global::CRntVector<f32> levels;  // 0xd00
    CStrId on_change;  // 0xd28, a script function

    void vf_0x230(bool rising) {
        reinterpret_cast<void (*)(UnkWaterPool_l909538*, bool)>(vtable[0x230 / 8])(this, rising);
    }

    f32 Level() {
        return levels.count ? *fn_71000d4a50(reinterpret_cast<UnkFrameVector<f32>*>(&levels), index) : -1.0f;
    }
};
static_assert(__builtin_offsetof(UnkWaterPool_l909538, properties) == 0xcd0, "layout");
static_assert(__builtin_offsetof(UnkWaterPool_l909538, levels) == 0xd00, "layout");
static_assert(__builtin_offsetof(UnkWaterPool_l909538, on_change) == 0xd28, "layout");

void fn_7100909538(UnkWaterPool_l909538* self, s32 delta) {
    if (self->index == 0)
        fn_7100000790(self->on_change.Text(), "o", self->owner);

    f32 before = self->Level();
    self->previous_index = self->index;
    s32 wanted = self->index + delta;
    s32 count = self->levels.count;
    self->index = wanted > 0 ? (wanted < count ? wanted : count) : 0;
    f32 now = self->Level();
    self->vf_0x230(before < now);

    for (u32 i = 0; i < self->entries.count; ++i) {
        CRntString action("move");
        if (self->index >= 2)
            CRntString_AppendCString(&action, std::to_string(self->index).c_str());

        void* animation =
            static_cast<UnkWaterActor_l909538*>(self->entries.GrowAt(i).set.Counted()->field_0x10)->animation;
        if (animation)
            SendAction_l909538(animation, UnkActionKey_l909538(action), 0xf4061ff25a2163d6, 0,
                               base::global::timeline::AllLayers().bits);

        void* item = fn_71002b3b84(static_cast<UnkWeakTarget*>(self->entries.GrowAt(i).set.Object()));
        if (item && fn_71009c0e24(item, CStrId(action, true).data->string.key))
            fn_71009c0f1c(item, CStrId(action, true).data->string.key);
    }

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    UnkWaterPropId_l909538* name = self->properties.Find(reinterpret_cast<const CStrId&>(g_unk_7172734638.name));
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, scenario)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<s32>();
            v.value = &self->index;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(name), &v);
        }
    }
}
