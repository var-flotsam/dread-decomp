// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): restores the door from the
// scenario blackboard after the base step: reads its flags and state from the section the game manager
// names, applies the pending flags, starts or stops the animation and the state machine accordingly.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game/UnkSmRequest_A5_b73.h"
#include "base/UnkCloneHelpers.h"
#include "base/reflection/TypeObject.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/CItemLifeComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU1730.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkActionSend.h"
#include "types.h"
#include "game/CAbilityShinespark.h"

using base::global::CStrId;

struct UnkDoorFlow_b0251;
void fn_71008d2690(UnkDoorFlow_b0251* self);

struct UnkEnumType;
namespace CDoorLifeComponent { enum class SState : u32; }
template <> UnkEnumType base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object asm("g_type_CDoorLifeComponent_SState");

// The state read from the section is converted to the door's state type.
struct UnkStateTag_l8d1e1c;
template <>
struct base::reflection::UnkFieldTraits<UnkStateTag_l8d1e1c> {
    static const CType* type() {
        return reinterpret_cast<const CType*>(
            &base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object);
    }
};

struct UnkDoorName_l8d1e1c {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkDoorAnimOwner_l8d1e1c {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

struct UnkDoorDef_l8d1e1c {
    u8 pad_0x0[0x128];
    bool field_0x128;
    u8 pad_0x129[2];
    bool field_0x12b;
    bool field_0x12c;
    bool field_0x12d;
};

struct UnkDoorLife_l8d1e1c {
    u8 pad_0x0[0x30];
    UnkDoorAnimOwner_l8d1e1c* owner;  // 0x30
    u8 pad_0x38[0x408 - 0x38];
    bool field_0x408;
    u8 pad_0x409[3];
    s32 state;  // 0x40c
    u8 pad_0x410[0x418 - 0x410];
    bool field_0x418;
    u8 pad_0x419[5];
    bool field_0x41e;
    u8 pad_0x41f[1];
    UnkSmMachine_A5_b73 machine;  // 0x420
    u8 pad_0x4d0[0x644 - 0x4d0];
    u32 flags_a;  // 0x644
    u32 flags_b;  // 0x648
    u32 saved_a;  // 0x64c
    u32 saved_b;  // 0x650
    u8 pad_0x654[0x670 - 0x654];
    UnkDoorName_l8d1e1c* values;  // 0x670
    u64* keys;                    // 0x678
    u32 count;                    // 0x680
    u8 pad_0x684[0x9f8 - 0x684];
    UnkDoorDef_l8d1e1c* def;  // 0x9f8
    u8 pad_0xa00[0xaef - 0xa00];
    bool field_0xaef;
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d1e1c, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d1e1c, def) == 0x9f8, "layout");

// Reads the door state stored under `key` in the section's keyed values (a copy of the section reader of
// base/UnkCloneHelpers.h, which this function inlines).
static inline void ReadState(CBlackboard::CSection* section, const base::UnkStrIdMember* key, s32* out) {
    using namespace base::reflection;
    auto* a = reinterpret_cast<base::UnkKeyedValueLookup<UnkStateTag_l8d1e1c>*>(&section->data.properties);
    UnkReflValue* v = a->Find(*key);
    if (v == a->End())
        return;
    const CType* type = v->type;
    if (!type)
        return;
    void* p = v->by_reference == 1 || type->m_size > 8 ? v->data : v;
    if (!p)
        return;
    const CType* t = UnkFieldTraits<UnkStateTag_l8d1e1c>::type();
    UnkTypedRef dst{UnkFieldTraits<UnkStateTag_l8d1e1c>::type(), out};
    UnkTypedRef src;
    fn_71000a16e0(&src, type, p);
    fn_710009d7a8(t, &dst, &src);
}

// Stores `value` under `name` in `section` unless the blackboard is locked.
static inline void SetSectionBool(CBlackboard* blackboard, CBlackboard::CSection* section, UnkPropertyName* name,
                                  bool* value) {
    if (!blackboard->field_0xe8) {
        UnkTypedValue v;
        v.type = base::reflection::ValueType<bool>();
        v.value = value;
        fn_7100332c80(section, name, &v);
    }
}

static inline u64 IndexOf(UnkDoorLife_l8d1e1c* self, const UnkProperty& property) {
    u64 i = 0;
    u32 n = self->count;
    if (n) {
        u64* k = self->keys;
        u64 key = (u64)property.name.data;
        for (; i != n; ++i) {
            if (k[i] == key)
                break;
        }
    }
    return i;
}

// Closes the door again after its flags are restored, at once when one of `mask` is set. A door with no flag
// set stays as it is unless fn_71008d89b0 says otherwise.
static inline void CloseRestored(UnkDoorLife_l8d1e1c* self, u32 mask) {
    u32 a = self->flags_a;
    u32 b = self->flags_b;
    if (!(a & mask)) {
        if (!(((b & mask) | (a & 1)) | (b & 1))) {
            if (!fn_71008d89b0(self->owner))
                return;
            a = self->flags_a;
        }
    }
    f32 target = 0.3f;
    if ((a & mask) || (self->flags_b & mask))
        target = 0.0f;
    fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), target, 0.0f);
}

// CLEANUP(steering): barrier: RequestState_A5_b73's, which keeps its two exits apart.
void fn_71008d1e1c(UnkDoorLife_l8d1e1c* self, CBlackboard* blackboard) {
    fn_71008e0adc(reinterpret_cast<UnkPowerUpLifeBase_ovb0126*>(self), blackboard);
    CBlackboard::CSection* section;
    {
        CStrId id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
        section = fn_71010472e0(blackboard, id);
    }
    if (section) {
        bool flag = false;
        u64 index = IndexOf(self, g_unk_71727310c0);
        bool found = fn_710006d11c(section, reinterpret_cast<const CStrId*>(&self->values[index].name), &flag);
        if (flag && found) {
            const u32 mask = 0x8000400;
            if (self->flags_a & mask) {
                u32 saved = self->saved_a;
                self->saved_a = 0;
                self->flags_a = saved;
            }
            if (self->flags_b & mask) {
                u32 saved = self->saved_b;
                self->saved_b = 0;
                self->flags_b = saved;
            }
            if (self->field_0x418) {
                if (void* animation = self->owner->animation) {
                    u64 track = reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x1b20)[3].data->Key();
                    UnkSendAction(animation, track, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
                }
                RequestState_A5_b73<15, 0x7fffffff>(&self->machine, 1);
                fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.0f, 0.0f);
            } else {
                CloseRestored(self, mask);
            }
        }
        self->field_0x408 = false;
        index = IndexOf(self, g_unk_7172731138);
        fn_710006d11c(section, reinterpret_cast<const CStrId*>(&self->values[index].name), &self->field_0x408);
        self->state = 0x7fffffff;
        index = IndexOf(self, g_unk_7172731160);
        ReadState(section, reinterpret_cast<const base::UnkStrIdMember*>(&self->values[index].name), &self->state);
        if (self->def->field_0x12d && self->state == 0x7fffffff) {
            self->state = self->machine.current ? (s32)self->machine.current->id : 0x7fffffff;
            CStrId id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
            index = IndexOf(self, g_unk_7172731160);
            UnkDoorName_l8d1e1c* name = &self->values[index];
            if (CBlackboard::CSection* target = fn_71010472e0(blackboard, id)) {
                if (!blackboard->field_0xe8) {
                    UnkTypedValue typed;
                    typed.type = base::reflection::UnkFieldTraits<UnkStateTag_l8d1e1c>::type();
                    typed.value = &self->state;
                    fn_7100332c80(target, &name->name, &typed);
                }
            }
        }
        self->field_0xaef = false;
        index = IndexOf(self, g_unk_7172731188);
        fn_710006d11c(section, reinterpret_cast<const CStrId*>(&self->values[index].name), &self->field_0xaef);
        if (self->field_0x41e) {
            index = IndexOf(self, g_unk_71727311d8);
            UnkDoorName_l8d1e1c* name = &self->values[index];
            bool value = true;
            SetSectionBool(blackboard, section, &name->name, &value);
        }
    }
    if (self->def->field_0x128)
        RequestState_A5_b73<15, 0x7fffffff>(&self->machine, 1);
    if (!self->field_0x408 && (self->def->field_0x12c || self->def->field_0x12b))
        fn_71008d2690(reinterpret_cast<UnkDoorFlow_b0251*>(self));
}
