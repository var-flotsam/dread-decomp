// CFrozenComponent's unit (tools/tu_map.py unit 1260): starts the unfreeze. It stops the frozen track; with a
// freeze-in-frame track playing it only blends the other layer back in, otherwise it plays the tweak-unfreeze
// action request (filled in by the track, by the component's filter or from the char class's ids), first
// starting the thaw blend layer's fade in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CFrozenComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::reflection::ReflectedObject;

extern char g_unk_7172721128[] __attribute__((visibility("hidden")));

// The track that fills the request in.
struct UnkUnfreezeTrack_l7fa75c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

// The animation's tree nodes by name (parallel key and value arrays).
struct UnkUnfreezeNodeMap_l7fa75c {
    u8 pad_0x0[0x78];
    ReflectedObject** values;  // 0x78
    StringPoolEntry** keys;    // 0x80
    u32 count;                 // 0x88
};

static inline ReflectedObject** FindNode_l7fa75c(UnkUnfreezeNodeMap_l7fa75c* map, StringPoolEntry* const& key) {
    for (u32 i = 0; i < map->count; ++i)
        if (map->keys[i] == key)
            return &map->values[i];
    return &map->values[map->count];
}

struct UnkUnfreezeCharClass_l7fa75c {
    u8 pad_0x0[0x80];
    CStrId unfreeze_id;         // 0x80
    CStrId unfreeze_moving_id;  // 0x88
};

struct UnkUnfreezeOwner_l7fa75c {
    u8 pad_0x0[0x218];
    void* movement;                    // 0x218
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkFrozenComponent_l7fa75c {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
    UnkUnfreezeOwner_l7fa75c* owner;  // 0x30
    u8 pad_0x38[0x2d8 - 0x38];
    UnkUnfreezeCharClass_l7fa75c* char_class;  // 0x2d8
    u8 pad_0x2e0[0x388 - 0x2e0];
    void* filter_object;                                         // 0x388
    bool (*filter)(void* object, ActionInsertRequest* request);  // 0x390
    bool playing;                                                // 0x398
    f32 value;                                                   // 0x39c
    f32 start;                                                   // 0x3a0
    f32 target;                                                  // 0x3a4
    f32 duration;                                                // 0x3a8
    f32 time;                                                    // 0x3ac

    bool GetTrackIds(CStrId* track, CStrId* blend) {
        typedef bool (*Fn)(UnkFrozenComponent_l7fa75c*, CStrId*, CStrId*);
        return (*reinterpret_cast<Fn**>(this))[0x1f8 / 8](this, track, blend);
    }
};
static_assert(__builtin_offsetof(UnkFrozenComponent_l7fa75c, char_class) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkFrozenComponent_l7fa75c, filter) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkFrozenComponent_l7fa75c, value) == 0x39c, "layout");

// The key of the empty id.
static constexpr u64 kEmptyKey = 0xf4061ff25a2163d6ull;

inline bool IsEmpty_l7fa75c(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

inline u64 Key_l7fa75c(const CStrId& id) {
    return IsEmpty_l7fa75c(id) ? kEmptyKey : id.data->Key();
}

// An id nothing has set yet: a null entry, released as CStrId is.
struct UnkUnsetId_l7fa75c {
    StringPoolEntry* data;

    UnkUnsetId_l7fa75c() : data(nullptr) {}
    ~UnkUnsetId_l7fa75c() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// Blends the layer named `layer` to the empty track, then to `track` when there is one.
inline void Blend_l7fa75c(UnkAnimationComponent* animation, char* layer, const CStrId& track) {
    fn_710117abfc(animation, true, layer, kEmptyKey);
    if (!IsEmpty_l7fa75c(track))
        fn_710117abfc(animation, true, layer, track.data->Key());
}

// CLEANUP(steering): unused local: the unset id keeps the ids' release in the place the original has it
void fn_71007fa75c(UnkFrozenComponent_l7fa75c* self) {
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation || !self->char_class)
        return;
    void* movement = self->owner->movement;
    CStrId track = base::global::CStrId::Empty();
    CStrId blend = track;
    self->GetTrackIds(&track, &blend);
    fn_710117abfc(animation, false, g_unk_7172721120, Key_l7fa75c(track));
    if (fn_710117b348(animation, fn_7100cfb828())) {
        Blend_l7fa75c(animation, g_unk_7172721128, track);
        return;
    }

    // The original has an object here that ends as an unset string id does; which one is not known.
    UnkUnsetId_l7fa75c unset;
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    request.insertFlags.bits = 2;

    UnkTrackQuery query = {fn_7100c63528(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    if (query.result) {
        reinterpret_cast<UnkUnfreezeTrack_l7fa75c*>(query.result)->vf_0x18(&request);
    } else if (!self->filter || !self->filter(self->filter_object, &request)) {
        // The moving id when the owner is moving and there is one.
        if (movement && (fn_71010cc3a4(movement) == 2 || fn_71010cc3a4(movement) == 3) &&
            !IsEmpty_l7fa75c(self->char_class->unfreeze_moving_id))
            request.action = self->char_class->unfreeze_moving_id.data->Key();
        else
            request.action = self->char_class->unfreeze_id.data->Key();
    }
    if (request.action == -1)
        return;
    StringPool* pool = g_string_pool;
    if (track.data != &pool->empty && blend.data != &pool->empty) {
        UnkUnfreezeNodeMap_l7fa75c* map = reinterpret_cast<UnkUnfreezeNodeMap_l7fa75c*>(animation->field_0x40);
        ReflectedObject** it = FindNode_l7fa75c(map, blend.data);
        if (it != &map->values[map->count]) {
            ReflectedObject* node = *it;
            if (node && fn_710009d50c(node->refl_GetDynamicClass(), fn_71002df4ec()) &&
                fn_710009d50c(node->refl_GetDynamicClass(), fn_71002e43a4())) {
                self->start = self->value;
                self->target = 1.0f;
                self->duration = 0.1f;
                self->time = 0.0f;
            }
        }
    }
    self->playing = CAnimationComponent_SendActionRequestRecordToTrack(
        reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
        Key_l7fa75c(track));
}
