// CEmmyGrabSamusAttack unit (tools/tu_map.py): resets the four grab timers, sends the animation id of the
// current kind (14 without a kind source) unless it is the empty id, releases it and plays the grab rumble.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game/CEmmyGrabSamusAttack/fn_71005077f8.cpp"
#include "../../../src/game/CEmmyGrabSamusAttack/CEmmyGrabSamusAttack_Send_b59.cpp"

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
    return reinterpret_cast<const UnkStrId_71005077f8&>(ids[kind]);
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
