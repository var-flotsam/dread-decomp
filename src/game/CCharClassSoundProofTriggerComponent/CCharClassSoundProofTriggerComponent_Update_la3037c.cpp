// CCharClassSoundProofTriggerComponent unit (tools/tu_map.py unit 1544): the trigger's update. After the
// base trigger's update, while nothing is inside (+0x9b8), each entity other than the player that is (or,
// by the flag at +0xaf5, is not) among the trigger's links and has an audio component (+0x2b8) gets its
// sound groups muffled or restored. Names and layouts are placeholders.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAudioComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::ReflectedObject;

// The link list's entries and the link constructor (CCharClassSoundProofTriggerComponent_Links_ovb0130.cpp).
struct UnkLink_ovb0130;
struct UnkTargetLink_ovb0130;
struct UnkWeakTarget;
bool fn_7100a30948(base::global::CRntVector<UnkLink_ovb0130>* self, UnkLink_ovb0130* link);
void fn_7100a30a9c(UnkTargetLink_ovb0130* self, UnkWeakTarget* target);

struct UnkAudioComponent_ovb0015;
void fn_710071f634(UnkAudioComponent_ovb0015* self, const u32* groups, s32 level, f32 time);

// The base of a link: its callback array and its state.
struct UnkSoundProofLinkBase_la3037c {
    void** vtable;
    ErasedValueVector callbacks;  // 0x8
    u32 state;                  // 0x30: 1 until resolved, then 2

    ~UnkSoundProofLinkBase_la3037c() {
        vtable = &g_unk_7101a20998[2];
        if (callbacks.data) {
            for (u64 i = 0; i < callbacks.count; ++i) {
                ErasedValue& v = callbacks.data[i];
                if (v.type) {
                    v.type->m_destroy(&v);
                    v.type = nullptr;
                }
            }
            callbacks.count = 0;
            callbacks.allocator->Free(callbacks.data);
            callbacks.capacity = 0;
        }
    }
};

// A link to an object of the scene (game/CGameLink.h).
struct UnkSoundProofLink_la3037c : UnkSoundProofLinkBase_la3037c {
    u32 pad_0x34;
    base::CountedRef handle;  // 0x38

    ~UnkSoundProofLink_la3037c() {
        vtable = &g_unk_7101a20950[2];
        if (base::RefCounted* p = handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
static_assert(sizeof(UnkSoundProofLink_la3037c) == 0x40, "UnkSoundProofLink_la3037c layout");

struct UnkSoundProofEntity_la3037c : ReflectedObject {
    u8 pad_0x8[0x1b4 - 0x8];
    bool field_0x1b4;
    u8 pad_0x1b5[0x2b8 - 0x1b5];
    UnkAudioComponent_ovb0015* audio;  // 0x2b8
};

// The game manager's list of entities (its +0x2638).
struct UnkSoundProofEntityNode_la3037c {
    void* field_0x0;
    UnkSoundProofEntity_la3037c* entity;
    UnkSoundProofEntityNode_la3037c* next;
};

struct UnkSoundProofManager_la3037c {
    u8 pad_0x0[0x2638];
    UnkSoundProofEntityNode_la3037c* entities;  // 0x2638
};

struct UnkSoundProofTrigger_la3037c {
    void** vtable;
    u8 pad_0x8[0x9b8 - 0x8];
    s32 inside_count;  // 0x9b8
    u8 pad_0x9bc[0xac0 - 0x9bc];
    base::global::CRntVector<UnkLink_ovb0130> links;  // 0xac0
    u8 pad_after_links[0xaec - 0xac0 - sizeof(base::global::CRntVector<UnkLink_ovb0130>)];
    f32 field_0xaec;
    f32 field_0xaf0;
    bool field_0xaf4;
    bool linked_only;  // 0xaf5
    bool muffle;       // 0xaf6
};
static_assert(__builtin_offsetof(UnkSoundProofTrigger_la3037c, links) == 0xac0, "layout");
static_assert(__builtin_offsetof(UnkSoundProofTrigger_la3037c, muffle) == 0xaf6, "layout");

void fn_7100a47128(UnkSoundProofTrigger_la3037c* self);

extern const u32 g_unk_717274723c __attribute__((visibility("hidden")));  // the sound groups restored

// A channel mask with no channels set (its constructor is not a constant expression); the same helpers and
// statics as in CCharClassSteamJetComponent_Strength_ovb0008.cpp.
struct UnkChannelMask_ovb0008 {
    u32 bits;
    UnkChannelMask_ovb0008() { bits = 0; }
};

inline const UnkChannelMask_ovb0008& NoChannels_ovb0008() {
    static UnkChannelMask_ovb0008 s_none;
    return s_none;
}

// Every channel (the low 11 bits).
inline u32 AllChannels_ovb0008() {
    static const u32 s_all = ~NoChannels_ovb0008().bits & 0x7ff;
    return s_all;
}

// A link already resolved to `entity` (fn_7100a30a9c constructs it in place).
static inline UnkSoundProofLink_la3037c LinkTo(UnkSoundProofEntity_la3037c* entity) {
    UnkSoundProofLink_la3037c link;
    fn_7100a30a9c(reinterpret_cast<UnkTargetLink_ovb0130*>(&link), reinterpret_cast<UnkWeakTarget*>(entity));
    return link;
}

// Whether `links` includes one to the target of `link`.
static inline bool IsLinked(base::global::CRntVector<UnkLink_ovb0130>& links, const UnkSoundProofLink_la3037c& link) {
    return fn_7100a30948(&links, reinterpret_cast<UnkLink_ovb0130*>(const_cast<UnkSoundProofLink_la3037c*>(&link)));
}

void fn_7100a3037c(UnkSoundProofTrigger_la3037c* self) {
    fn_7100a47128(self);
    self->field_0xaf4 = false;
    if (self->inside_count > 0)
        return;

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkSoundProofManager_la3037c* manager = reinterpret_cast<UnkSoundProofManager_la3037c*>(g_unk_7101d47310);
    base::global::CRntVector<UnkLink_ovb0130>& links = self->links;
    const u32 restored = g_unk_717274723c;
    const bool muffle = self->muffle;
    const bool linked_only = self->linked_only;
    for (UnkSoundProofEntityNode_la3037c* node = manager->entities; node; node = node->next) {
        UnkSoundProofEntity_la3037c* entity = node->entity;
        if (!entity || entity == reinterpret_cast<UnkSoundProofEntity_la3037c*>(player))
            continue;
        if (linked_only) {
            if (!IsLinked(links, LinkTo(entity)))
                continue;
        } else if (IsLinked(links, LinkTo(entity))) {
            continue;
        }
        if (!fn_710009d50c(entity->refl_GetDynamicClass(), fn_7100d70c20()))
            continue;
        if (!entity->field_0x1b4)
            continue;
        UnkAudioComponent_ovb0015* audio = entity->audio;
        if (!audio)
            continue;
        if (muffle) {
            u32 mask = AllChannels_ovb0008();
            fn_710071a398(audio, &mask, 1.0f, self->field_0xaf0);
        } else {
            u32 groups = restored;
            fn_710071f634(audio, &groups, 0, self->field_0xaec);
        }
    }
}
