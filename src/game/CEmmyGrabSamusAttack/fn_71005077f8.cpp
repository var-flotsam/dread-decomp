// Builds a string id for a kind: the kind's base id, extended for kinds 7 and 13 with the
// string of the id at field_0x7a0, then with one of two fixed suffixes for each of two flags.
// fn_710050a500 sends the id `id` (mode 0) to the owner's
// (+0x8) animation (+0x220); then, under kind 0x7c5476647f60cdaa, the same id or, when the owner's AI
// component (+0x240) is a CEmmyAIComponent in state 0 (+0x29ef0), the hash of the id's string followed by
// g_unk_71726de700; when the first send went through, also sends the id to the player's animation and
// returns that send's result. Descriptors as UnkSpitSend (src/game_s2/UnkSpitSend.h).
// fn_710050cd98 resets the four grab timers, sends the animation id of the
// current kind (14 without a kind source) unless it is the empty id, releases it and plays the grab rumble.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;

// The pooled data as seen here: the string value at +0x10 and a counter at +0x44 that is
// bumped whenever the string is read.
struct UnkStringData_71005077f8 {
    u8 pad_0x0[0x8];
    s32 ref_count;
    u8 pad_0xc[0x4];
    CRntString str;
    u8 pad_0x40[0x4];
    s32 field_0x44;
};

// A pooled string id. Its destructor is not needed here (the temporaries are emptied by the
// move and the result is returned).
struct UnkStrId_71005077f8 {
    UnkStringData_71005077f8* data;

    UnkStrId_71005077f8(const CRntString& str, bool flag);  // fn_7100000850
    UnkStrId_71005077f8(const UnkStrId_71005077f8& other);
    UnkStrId_71005077f8(const base::global::StrIdBase& other)
        : data(reinterpret_cast<UnkStringData_71005077f8*>(other.data)) {
        if (&g_string_pool->empty != other.data)
            ++other.data->ref_count;
    }

    // Releases `old` (the current id) and takes next's, leaving it the pool's empty id.
    void Replace(UnkStringData_71005077f8* old, UnkStrId_71005077f8&& next) {
        StringPool* pool = g_string_pool;
        if (pool) {
            UnkStringData_71005077f8* empty = reinterpret_cast<UnkStringData_71005077f8*>(&pool->empty);
            if (old && old != empty) {
                if (--old->ref_count == 0) {
                    StringPool_Release(pool, reinterpret_cast<StringPoolEntry*>(old));
                    pool = g_string_pool;
                }
            }
            data = next.data;
            next.data = reinterpret_cast<UnkStringData_71005077f8*>(&pool->empty);
        } else {
            data = next.data;
            next.data = reinterpret_cast<UnkStringData_71005077f8*>(&g_string_pool->empty);
        }
    }

    // Replaces the id with the id of its string followed by `suffix`.
    void Append(const CRntString& suffix);
    void Append(const UnkStrId_71005077f8& suffix);

    // The id's string, counting the read.
    const CRntString& Str() const {
        ++data->field_0x44;
        return data->str;
    }
};

UnkStrId_71005077f8 CEmmyGrabSamusAttack_GetAnimIdOfGrabKind(u32 kind);

inline void UnkStrId_71005077f8::Append(const CRntString& suffix) {
    UnkStringData_71005077f8* old = data;
    ++old->field_0x44;
    Replace(old, UnkStrId_71005077f8(CRntString_Concat(&old->str, &suffix), true));
}

inline void UnkStrId_71005077f8::Append(const UnkStrId_71005077f8& suffix) {
    UnkStringData_71005077f8* old = data;
    ++old->field_0x44;
    Replace(old, UnkStrId_71005077f8(CRntString_Concat(&old->str, &suffix.Str()), true));
}

extern CRntString unk_71726de7d0 __attribute__((visibility("hidden")));
extern CRntString unk_71726de820 __attribute__((visibility("hidden")));

struct UnkStruct_71005077f8 {
    u8 pad_0x0[0x702];
    bool field_0x702;
    bool field_0x703;
    u8 pad_0x704[0x9c];
    UnkStrId_71005077f8 field_0x7a0;
};

void fn_71005096b4(UnkStruct_71005077f8* self, u32 kind);

UnkStrId_71005077f8 CEmmyGrabSamusAttack_BuildAnimationIdForKind(UnkStruct_71005077f8* self, u32 kind) {
    UnkStrId_71005077f8 id = CEmmyGrabSamusAttack_GetAnimIdOfGrabKind(kind);
    if (kind == 13 || kind == 7) {
        fn_71005096b4(self, kind);
        id.Append(self->field_0x7a0);
    }
    if (self->field_0x702)
        id.Append(unk_71726de7d0);
    if (self->field_0x703)
        id.Append(unk_71726de820);
    return id;
}

struct UnkPlayer;
extern CRntString g_unk_71726de700 __attribute__((visibility("hidden")));

// The pooled data of an id: the string at +0x10 (its key at +0x30 is the hash) and a counter at +0x44
// bumped whenever the string is read.
struct UnkGrabIdData_b59a3 {
    u8 pad_0x0[0x10];
    CRntString str;
    u8 pad_0x40[0x4];
    s32 field_0x44;
};

struct UnkGrabId_b59a3 {
    UnkGrabIdData_b59a3* data;

    u64 Hash() const { return static_cast<u64>(data->str.key); }
    const CRntString& Str() const {
        ++data->field_0x44;
        return data->str;
    }
};

struct UnkGrabAI_b59a3 {
    void** vtable;
    u8 pad_0x8[0x29ef0 - 0x8];
    s32 field_0x29ef0;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGrabAI_b59a3*)>(vtable[0])(this);
    }
};

struct UnkGrabAttack_b59a3 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};

bool fn_710050a500(UnkGrabAttack_b59a3* self, const UnkGrabId_b59a3* id) {
    void* target = self->owner->field_0x220;
    void* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))->field_0x220;
    base::reflection::UnkReflTypeIdArg mode1;
    base::reflection::UnkReflTypeIdArg mask1;
    u64 hash1 = id->Hash();
    mode1.id = 0;
    mask1.id = base::global::timeline::AllLayers().bits;
    bool sent = CAnimationComponent_SendActionToTrack(target, hash1, 0xf4061ff25a2163d6, &mode1, &g_action_blend_time_default, &g_anim_time_ref_start,
                              &mask1);
    auto* ai = static_cast<UnkGrabAI_b59a3*>(self->owner->field_0x240);
    // The gotos skip the declarations below, so they get no lifetime markers and keep slots of their own.
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710053b934()) || ai->field_0x29ef0 != 0)
        goto plain;
    u64 hash;
    {
        CRntString s = CRntString_Concat(&id->Str(), &g_unk_71726de700);
        fn_7100066630(&hash, &s);
    }
    base::reflection::UnkReflTypeIdArg mode2;
    base::reflection::UnkReflTypeIdArg mask2;
    base::reflection::UnkReflTypeIdArg mode3;
    base::reflection::UnkReflTypeIdArg mask3;
    base::reflection::UnkReflTypeIdArg mode4;
    base::reflection::UnkReflTypeIdArg mask4;
    {
        u64 hash2 = hash;
        mode2.id = 0;
        mask2.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(target, hash2, 0x7c5476647f60cdaa, &mode2, &g_action_blend_time_default, &g_anim_time_ref_start, &mask2);
    }
    goto player;
plain : {
    u64 hash3 = id->Hash();
    mode3.id = 0;
    mask3.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash3, 0x7c5476647f60cdaa, &mode3, &g_action_blend_time_default, &g_anim_time_ref_start, &mask3);
}
player:
    if (!sent)
        return false;
    {
        u64 hash4 = id->Hash();
        mode4.id = 0;
        mask4.id = base::global::timeline::AllLayers().bits;
        return CAnimationComponent_SendActionToTrack(player, hash4, 0xf4061ff25a2163d6, &mode4, &g_action_blend_time_default, &g_anim_time_ref_start,
                             &mask4);
    }
}

using base::global::StrIdBase;

inline UnkStrId_71005077f8::UnkStrId_71005077f8(const UnkStrId_71005077f8& other) : data(other.data) {
    if (reinterpret_cast<UnkStringData_71005077f8*>(&g_string_pool->empty) != data)
        ++data->ref_count;
}

// An animation id of the table below: copied like CStrId, released in two steps.
struct UnkGrabAnimId_ovb0014 : StrIdBase {
    UnkGrabAnimId_ovb0014(const char* str) : StrIdBase(str, true) {}
    UnkGrabAnimId_ovb0014(const StrIdBase& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkGrabAnimId_ovb0014() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// The animation of each grab kind (the first two have none).
UnkStrId_71005077f8 CEmmyGrabSamusAttack_GetAnimIdOfGrabKind(u32 kind) {
    UnkGrabAnimId_ovb0014 ids[] = {
        base::global::CStrId::Empty(),
        base::global::CStrId::Empty(),
        "impactemmy",
        "grabemmysamusnobarrierfar2",
        "grabemmysamusprep1",
        "grabemmysamusqte1",
        "grabemmysamusqte1earlyfail",
        "grabemmysamusqte1win",
        "grabemmysamusqte1notime",
        "grabemmysamusprep2",
        "grabemmysamusqte2",
        "grabemmysamusqte2earlyfail",
        "grabemmysamusqte2fail",
        "grabemmysamusqte2win",
    };
    return ids[kind];
}

struct UnkKindSource_l50cd98 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkGrabAttack_l50cd98 {
    u8 pad_0x0[0x38];
    UnkKindSource_l50cd98* field_0x38;
    u8 pad_0x40[0x6b4 - 0x40];
    f32 field_0x6b4;
    f32 field_0x6b8;
    f32 field_0x6bc;
    f32 field_0x6c0;
};

struct UnkEmmyGrabAttack_l50ed80;
void CEmmyGrabSamusAttack_PlayGrabHandTwoRumble(UnkEmmyGrabAttack_l50ed80* self);

void fn_710050cd98(UnkSelf_710050ccc8* self_) {
    auto* self = reinterpret_cast<UnkGrabAttack_l50cd98*>(self_);
    self->field_0x6b4 = 0.0f;
    self->field_0x6b8 = -1.0f;
    self->field_0x6bc = -1.0f;
    self->field_0x6c0 = -1.0f;
    u32 kind = self->field_0x38 ? self->field_0x38->field_0x10 : 14;
    UnkStrId_71005077f8 id = CEmmyGrabSamusAttack_BuildAnimationIdForKind(reinterpret_cast<UnkStruct_71005077f8*>(self), kind);
    StringPoolEntry* data = reinterpret_cast<StringPoolEntry*>(id.data);
    if (data != &g_string_pool->empty)
        fn_710050a500(reinterpret_cast<UnkGrabAttack_b59a3*>(self), reinterpret_cast<const UnkGrabId_b59a3*>(&id));
    if (StringPool* pool = g_string_pool) {
        if (data && data != &pool->empty) {
            if (--data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_string_pool;
            }
        }
        id.data = reinterpret_cast<UnkStringData_71005077f8*>(&pool->empty);
    }
    CEmmyGrabSamusAttack_PlayGrabHandTwoRumble(reinterpret_cast<UnkEmmyGrabAttack_l50ed80*>(self));
}
