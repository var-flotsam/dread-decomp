// CMeleeComponent's unit: whether a boss's attack-fail track lets the melee block the given object (its
// window and the colliders it names, a ","-separated list).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/ReflectedClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU57.h"
#include "reflected/CCharClassAttackFailActionTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkMeleeBlocker_l92faa4 {
    u8 pad_0x0[0x90];
    bool field_0x90;
    f32 field_0x94;
};
static_assert(__builtin_offsetof(UnkMeleeBlocker_l92faa4, field_0x94) == 0x94, "UnkMeleeBlocker_l92faa4 placeholder layout");

// The object at +0x1610 of the AI component: its first virtual returns its class.
struct UnkClassed_l92faa4 {
    virtual const base::reflection::CClass* vf_0x0();
};

struct UnkAI_l92faa4;
struct UnkAIVtable_l92faa4 {
    void* slots[0x4c8 / 8];
    bool (*vf_0x4c8)(UnkAI_l92faa4* self);
};

struct UnkAI_l92faa4 {
    const UnkAIVtable_l92faa4* vtable;
    u8 pad_0x8[0x1610 - 0x8];
    UnkClassed_l92faa4* field_0x1610;
};
static_assert(__builtin_offsetof(UnkAI_l92faa4, field_0x1610) == 0x1610, "UnkAI_l92faa4 placeholder layout");

struct UnkTuning_l92faa4 {
    u8 pad_0x0[0x28];
    f32 field_0x28;  // the block window when the track has none (-1: no window)
};
static inline const UnkTuning_l92faa4& Tuning() {
    return reinterpret_cast<const UnkTuning_l92faa4&>(g_tunable_ability_component);
}

// A piece of the split string: a string with inline storage, and the next piece.
struct UnkPiece_l92faa4 {
    u8 text[0x88];
    UnkPiece_l92faa4* next;
};

// The list the pieces are collected in, over a block pool.
struct UnkPieceList_l92faa4 {
    char* vtable;
    u32 count;
    UnkPiece_l92faa4* head;
    UnkPiece_l92faa4* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList blocks;  // 0x40
    u32 field_0x68;
    bool field_0x6c;
};
static_assert(__builtin_offsetof(UnkPieceList_l92faa4, blocks) == 0x40, "UnkPieceList_l92faa4 placeholder layout");

// The track the query found, as the attack-fail track it asked for.
inline CCharClassAttackFailActionTrack* Track(const UnkTrackQuery& query) {
    return static_cast<CCharClassAttackFailActionTrack*>(query.result);
}

// Whether the melee is still inside the track's block window (the tuning's own when the track has none).
static inline bool InBlockWindow(const UnkMeleeBlocker_l92faa4* self, const UnkTrackQuery& query) {
    f32 window = Tuning().field_0x28;
    if (window == -1.0f)
        return true;
    f32 own = Track(query)->fSyncBlockWindowTime;
    f32 limit = own;
    if (own < 0.0f || own != own)
        limit = window;
    return self->field_0x94 <= limit;
}

bool fn_710092faa4(UnkMeleeBlocker_l92faa4* self, UnkActor* actor, void* object) {
    UnkAI_l92faa4* ai = static_cast<UnkAI_l92faa4*>(actor->field_0x240);
    if (!ai || !ai->vtable->vf_0x4c8(ai))
        return false;
    if (!self->field_0x90)
        return false;
    UnkClassed_l92faa4* classed = ai->field_0x1610;
    if (!classed)
        return false;

    if (fn_710009d50c(classed->vf_0x0(), fn_71004186ec())) {
        void* animation = actor->field_0x220;
        UnkTrackQuery query = {fn_7100cecf98(), nullptr, -1.0f};
        if (animation) {
            fn_710117b08c(static_cast<UnkAnimationComponent*>(animation), &query);
            if (query.result && InBlockWindow(self, query)) {
                if (Track(query)->sCollider.data == &g_string_pool->empty)
                    return true;
                UnkCollisionContainer* collision;
                if (object && (collision = actor->field_0x2a0)) {
                    CStrId* id = fn_7100864018(collision, object);
                    UnkPieceList_l92faa4 list;
                    list.count = 0;
                    list.head = nullptr;
                    list.tail = nullptr;
                    list.allocator = GetDefaultAllocator();
                    list.flags = 0x13;
                    list.vtable = g_unk_7101a838c8 + 0x10;
                    list.pool_vtable = g_block_pool_vtable + 0x10;
                    list.pool_parent = nullptr;
                    BlockFreeList_Construct(&list.blocks);
                    list.field_0x68 = 0;
                    list.field_0x6c = false;
                    UnkTokenList_0x70* tokens = reinterpret_cast<UnkTokenList_0x70*>(&list);
                    fn_71009319dc(base::reflection::refl_RntStringOf(Track(query)->sCollider).data, ",", tokens);
                    bool found = false;
                    for (UnkPiece_l92faa4* piece = list.head; piece; piece = piece->next) {
                        if (fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&base::reflection::refl_RntStringOf(*id)),
                                          reinterpret_cast<const UnkCompared_0x30*>(piece))) {
                            found = true;
                            break;
                        }
                    }
                    fn_7100931c34(tokens);
                    return found;
                }
            }
        }
    }
    return false;
}
