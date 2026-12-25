// CHydrogigaPolypsAttack's unit (tools/tu_map.py unit 877): fires one polyp salvo. Picks the fall pattern for the
// target's distance (far, middle or close, by chance when the last salvo had that one), then sets up the next
// three polyps: the play rate of each one's animation from the pattern, which of them are breakable (the glow,
// the colours and the shown nodes), and the animation it plays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/UnkNoArg.h"
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CFXComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;

struct CPolypFallPatternLists;
void* CCharClassHydrogigaPolypsAttack_PickUnbreakableFarPattern(CPolypFallPatternLists* self);
void* CCharClassHydrogigaPolypsAttack_PickUnbreakableMiddlePattern(CPolypFallPatternLists* self);
void* CCharClassHydrogigaPolypsAttack_PickUnbreakableClosePattern(CPolypFallPatternLists* self);

struct CHydrogigaAIComponent;
u32 CHydrogigaAIComponent_FetchAndAdvanceWrappingIndex(CHydrogigaAIComponent* self);

struct UnkHolder_l5c10e4;
void fn_71005c10e4(UnkHolder_l5c10e4* self, const u64* key, bool flag);

struct UnkPolypsModel_ovb0090;
void fn_71005b63fc(UnkNoArg, UnkPolypsModel_ovb0090* model, bool on);

// How far from the target the salvo falls.
enum UnkPolypsRange_l5b5b04 : u32 { kFar = 0, kMiddle = 1, kClose = 2 };

struct UnkPolypsAttack_l5b55d4;
struct UnkPolypsFire_l5b5b04 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x50];
    CPolypFallPatternLists* patterns;  // 0x60
    f32 timer;                         // 0x68
    s32 remaining;                     // 0x6c
    u32 range;                         // 0x70, the last salvo's
};
static_assert(__builtin_offsetof(UnkPolypsFire_l5b5b04, range) == 0x70, "layout");

// A fall pattern: the play rate of each of the three polyps.
struct UnkPolypsPattern_l5b5b04 {
    u8 pad_0x0[0x8];
    f32 rates[3];
};

// A polyp of the component's map: the names of its nodes, its effects and its animations.
struct UnkPolyp_l5b5b04 {
    f32 time;
    u64 collider;        // 0x8
    u64 track;           // 0x10
    CStrId solid_node;      // 0x18
    CStrId breakable_node;  // 0x20
    u8 pad_0x28[0x8];
    CStrId actions[2];   // 0x30
    CStrId rate_field;   // 0x40, of the tunable
    CStrId glow_part;    // 0x48
    CStrId model_part;   // 0x50
};
static_assert(sizeof(UnkPolyp_l5b5b04) == 0x58, "layout");

struct UnkPolyps_l5b5b04 {
    u8 breakable_count;
    u8 pad_0x1[0x27];
    UnkPolyp_l5b5b04* polyps;  // 0x28
};

struct UnkHydrogigaAI_l5b5b04 {
    u8 pad_0x0[0x149b8];
    UnkPolyps_l5b5b04 polyps;  // 0x149b8
};

struct UnkPolypsPart_l5b5b04 {
    u8 pad_0x0[0xb];
    u8 kind;  // 0xb
    u8 pad_0xc[0x160 - 0xc];
    UnkSlots* slots;  // 0x160
};

// A reflected field (0xb0 bytes).
struct UnkPolypsField_l5b5b04 {
    u8 pad_0x0[0xb0];
};

// A class as the lookup sees it: its fields and their name hashes.
struct UnkPolypsClass_l5b5b04 {
    u8 pad_0x0[0xe8];
    UnkPolypsField_l5b5b04* fields;  // 0xe8
    u64* keys;                       // 0xf0
    u32 count;                       // 0xf8

    UnkPolypsField_l5b5b04* End() { return fields + count; }
    UnkPolypsField_l5b5b04* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkPolypsField_l5b5b04* FindField(u64 key) {
        UnkPolypsField_l5b5b04* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

// A reflected object: its class is vtable slot 0.
struct UnkPolypsObject_l5b5b04 {
    virtual UnkPolypsClass_l5b5b04* GetClass();
};

struct UnkPolypsValue_l5b5b04 {
    const CType* type;
    void* value;
};

// Writes the float at `in` to the object's field named by `key`, if it has one.
static inline void SetTunable(UnkPolypsObject_l5b5b04* obj, u64 key, f32* in) {
    UnkPolypsClass_l5b5b04* cls = obj->GetClass();
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(obj->GetClass());
    typed.ptr = obj;
    UnkPolypsValue_l5b5b04 value = {base::reflection::ValueType<f32>(), in};
    if (UnkPolypsField_l5b5b04* field = cls->FindField(key))
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&typed),
                               reinterpret_cast<UnkReflValueArg*>(&value));
}

static inline f32 Random() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline UnkHydrogigaAI_l5b5b04* AsHydrogiga(ReflectedObject* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ba098())
               ? reinterpret_cast<UnkHydrogigaAI_l5b5b04*>(ai)
               : nullptr;
}

static inline void ShowNode(UnkFlagTarget* model, const CStrId& node) {
    fn_7101172780(model, reinterpret_cast<const char*>(&node));
}

static inline UnkPolypsPart_l5b5b04* FindPart(void* effects, const CStrId& name) {
    return reinterpret_cast<UnkPolypsPart_l5b5b04*>(fn_7101152b90(static_cast<UnkWorld*>(effects), name.data->Key()));
}

// The range of the next salvo: the one of the distance, or one of the others at even odds when that was the last
// one.
static inline u32 PickRange(const UnkPolypsFire_l5b5b04* self, f32 distance) {
    u32 range;
    if (distance < 750.0f) {
        range = kClose;
        if (self->range == kClose)
            range = Random() > 0.5f ? kFar : kMiddle;
    } else if (distance < 1050.0f) {
        range = kMiddle;
        if (self->range == kMiddle) {
            if (Random() > 0.5f)
                range = kFar;
            else
                range = kClose;
        }
    } else {
        range = kFar;
        if (self->range == kFar) {
            if (Random() > 0.5f)
                range = kMiddle;
            else
                range = kClose;
        }
    }
    return range;
}

static inline const UnkPolypsPattern_l5b5b04* PickPattern(const UnkPolypsFire_l5b5b04* self) {
    void* pattern;
    if (self->range == kFar)
        pattern = CCharClassHydrogigaPolypsAttack_PickUnbreakableFarPattern(self->patterns);
    else if (self->range == kMiddle)
        pattern = CCharClassHydrogigaPolypsAttack_PickUnbreakableMiddlePattern(self->patterns);
    else
        pattern = CCharClassHydrogigaPolypsAttack_PickUnbreakableClosePattern(self->patterns);
    return static_cast<const UnkPolypsPattern_l5b5b04*>(pattern);
}

// Colours a polyp's glow by its kind.
static inline void SetGlowColours(UnkPolypsPart_l5b5b04* glow, bool breakable) {
    CColor4F solid_start(0.01f, 1.0f, 0.01f, 1.0f);
    CColor4F solid_end(0.001f, 0.5f, 0.5f, 0.1f);
    CColor4F breakable_start(10.0f, 0.1f, 0.01f, 1.0f);
    CColor4F breakable_end(0.02f, 0.01f, 0.01f, 0.0f);
    const CColor4F* start = breakable ? &breakable_start : &solid_start;
    fn_71001c2a2c(glow->slots, 0, start, 1);
    fn_71001c2a2c(glow->slots, 1, breakable ? &breakable_end : &solid_end, 1);
}

// Whether a polyp takes one of the breakable places left: at even odds, and always once one was skipped.
static inline bool TakesPlace(bool skipped) {
    return skipped || Random() < 0.5f;
}

void fn_71005b5b04(UnkPolypsAttack_l5b55d4* attack) {
    UnkPolypsFire_l5b5b04* self = reinterpret_cast<UnkPolypsFire_l5b5b04*>(attack);
    UnkHydrogigaAI_l5b5b04* ai = AsHydrogiga(static_cast<ReflectedObject*>(self->owner->field_0x240));
    UnkActor* owner = self->owner;
    void* animation = owner->field_0x220;
    UnkFlagTarget* model = static_cast<UnkFlagTarget*>(owner->field_0x228);
    UnkCollisionContainer* collision = owner->field_0x2a0;
    void* effects = owner->field_0x280;
    UnkActor* target = fn_7100d7c990(owner);
    if (target && collision && animation && model && ai) {
        UnkPolyps_l5b5b04& polyps = ai->polyps;
        self->range = PickRange(self, fabsf(target->field_0x44 - self->owner->field_0x44));
        const UnkPolypsPattern_l5b5b04* pattern = PickPattern(self);
        f32 rates[3] = {pattern->rates[0], pattern->rates[1], pattern->rates[2]};

        u32 set = CHydrogigaAIComponent_FetchAndAdvanceWrappingIndex(reinterpret_cast<CHydrogigaAIComponent*>(ai));
        s32 breakable_left = polyps.breakable_count;
        bool skipped = false;
        for (u32 i = 0; i < 3; ++i) {
            const u32 index = set * 3 + i;
            const UnkPolyp_l5b5b04& polyp = polyps.polyps[index];
            SetTunable(reinterpret_cast<UnkPolypsObject_l5b5b04*>(&g_tunable_char_class_tweak_play_rate_track), polyp.rate_field.data->Key(), &rates[i]);

            // The polyp of the range's own number is breakable, and of the others as many as are left.
            bool breakable;
            s32 left = breakable_left;
            if (i == self->range) {
                breakable = true;
            } else if (--left < 0) {
                breakable = false;
            } else if (TakesPlace(skipped)) {
                breakable = true;
            } else {
                breakable = false;
                skipped = true;
            }
            // The node of its kind first, then the other one.
            const CStrId* other;
            if (breakable) {
                ShowNode(model, polyp.breakable_node);
                other = &polyp.solid_node;
                breakable_left = left;
            } else {
                ShowNode(model, polyp.solid_node);
                other = &polyp.breakable_node;
            }
            ShowNode(model, *other);

            fn_71005c10e4(reinterpret_cast<UnkHolder_l5c10e4*>(ai), &polyp.collider, breakable);
            if (UnkCollisionObject* object = fn_71008640a4(collision, reinterpret_cast<const CStrId*>(&polyp.collider)))
                fn_7100d35a98(reinterpret_cast<UnkEntry*>(object), true);

            UnkPolypsPart_l5b5b04* body = FindPart(effects, polyp.model_part);
            if (body && !fn_710114e668(static_cast<UnkObject*>(effects), body->kind))
                body = nullptr;
            fn_7101152c0c(static_cast<UnkObject*>(effects), body, 1, 1);
            fn_71005b63fc(UnkNoArg(), reinterpret_cast<UnkPolypsModel_ovb0090*>(body), breakable);

            UnkPolypsPart_l5b5b04* glow = FindPart(effects, polyp.glow_part);
            if (glow && !fn_710114e680(static_cast<UnkObject*>(effects), glow->kind))
                glow = nullptr;
            fn_7101152c0c(static_cast<UnkObject*>(effects), glow, 1, 1);
            SetGlowColours(glow, breakable);

            const CStrId& action = Random() < 0.5f ? polyp.actions[0] : polyp.actions[1];
            UnkSendAction(animation, action.data->Key(), polyp.track, 1, base::global::timeline::AllLayers().bits);
        }
        UnkSendAction(animation, 0x95853283668283a3, 0x853f6fad912026e1, 1, base::global::timeline::AllLayers().bits);
    }
    --self->remaining;
}
