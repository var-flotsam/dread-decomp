// CElectricGeneratorComponent unit: after the base call, reads the generator's property from the current
// scenario's blackboard section, switches the listed sub-area records on or off accordingly, and sets the
// BLACKOUT_LEVEL render parameter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CBlackboard.h"
#include "game/CCubeMapComponent.h"
#include "game/CElectricGeneratorComponent.h"
#include "game/CScenario.h"
#include "game/CUsableComponent.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU315.h"
#include "game/UnkTU365.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;

struct UnkScenarioKey_ovb0032;
struct UnkScenarioLayer_ovb0032;
struct UnkSubArea;

struct UnkSwitchable_la7d13c {
    void** vtable;
    void vf_0x168(bool on) {
        reinterpret_cast<void (*)(UnkSwitchable_la7d13c*, bool)>(vtable[0x168 / 8])(this, on);
    }
};

// A record as this function reads it: its sub-area id first.
struct UnkGeneratorRecordView_la7d13c {
    CStrId id;
};

struct UnkRecordArray_la7d13c {
    UnkGeneratorRecord_ovb0120* data;
    u32 count;
};

struct UnkSubAreaManager_la7d13c {
    u8 pad_0x0[0x860];
    UnkRecordArray_la7d13c records;  // 0x860
};

// What a scenario layer holds under a key: 0x40-byte parts.
struct UnkPart_la7d13c {
    u8 bytes[0x40];
};
struct UnkPartList_la7d13c {
    UnkPart_la7d13c* data;
    u32 count;
};

// A generator property: its name id first.
struct UnkGeneratorValue_la7c8e8 {
    CStrId name;
    u64 field_0x8;
};

struct UnkElectricGenerator_la7c8e8 {
    u8 pad_0x0[0x4d0];
    UnkGeneratorValue_la7c8e8* values;  // 0x4d0
    u64* keys;                          // 0x4d8
    u32 count;                          // 0x4e0
    u8 pad_0x4e4[0x540 - 0x4e4];
    base::global::CRntVector<base::UnkStrIdMember> ids;  // 0x540
    u8 pad_0x568[0x10];
    s32 mode;            // 0x578
    CVector4D blackout;  // 0x57c

    // Sets this generator's component of the BLACKOUT_LEVEL render parameter: full or none.
    void SetBlackout(bool on) {
        u64 hash = StringCrc64("BLACKOUT_LEVEL", 14);
        fn_710021a0bc(g_unk_7101d47300, &hash, &blackout);
        switch (mode) {
        case 0:
            if (on)
                blackout.x = 1.0f;
            else
                blackout.x = 0.0f;
            break;
        case 1:
            if (on)
                blackout.y = 1.0f;
            else
                blackout.y = 0.0f;
            break;
        }
        fn_710021a0b4(g_unk_7101d47300, &hash, &blackout);
    }
};
static_assert(__builtin_offsetof(UnkElectricGenerator_la7c8e8, ids) == 0x540, "layout");
static_assert(__builtin_offsetof(UnkElectricGenerator_la7c8e8, blackout) == 0x57c, "layout");

// The sub-area manager, created on first use.
static inline UnkSubAreaManager_la7d13c* SubAreaManager_la7c8e8() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_la7d13c*>(manager);
}

static inline UnkPartList_la7d13c* Parts_la7c8e8(UnkGeneratorRecord_ovb0120* record, u32 layer, u32 kind) {
    UnkScenarioLayer_ovb0032* layers = reinterpret_cast<UnkScenarioLayer_ovb0032*>(g_unk_7101d47310->field_0x608);
    const CStrId* key = fn_7100fac818(reinterpret_cast<UnkSubArea*>(record), kind);
    return static_cast<UnkPartList_la7d13c*>(
        fn_71011a3234(layers, layer, reinterpret_cast<UnkScenarioKey_ovb0032* const*>(key)));
}

// Reads the generator's property from the current scenario's blackboard section into `used`.
static inline void ReadUsed_la7c8e8(UnkElectricGenerator_la7c8e8* self, bool* used) {
    UnkGameManager* manager = g_unk_7101d47310;
    if (!manager->field_0x608)
        return;
    CBlackboard::CSection* section = fn_71010472e0(&manager->field_0x968, fn_71011a2fbc(manager->field_0x608));
    if (!section)
        return;
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)reinterpret_cast<const UnkProperty*>(g_unk_7172753148)->name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    fn_710006d11c(section, &self->values[index].name, used);
}

void fn_7100a7c8e8(UnkElectricGenerator_la7c8e8* self) {
    fn_7100a9f300(reinterpret_cast<UnkTeleporterSelf_b0233*>(self));

    bool used = false;
    ReadUsed_la7c8e8(self, &used);

    UnkSubAreaManager_la7d13c* manager = SubAreaManager_la7c8e8();
    auto* records = reinterpret_cast<base::global::CRntVector<UnkGeneratorRecord_ovb0120>*>(&manager->records);
    base::global::CRntVector<base::UnkStrIdMember>* ids = &self->ids;
    for (u32 i = 0; i < self->ids.count; ++i) {
        for (u32 j = 0; j < manager->records.count; ++j) {
            UnkGeneratorRecord_ovb0120* record = fn_7100a7cd10(records, j);
            CStrId id = reinterpret_cast<UnkGeneratorRecordView_la7d13c*>(record)->id;
            if (fn_71000ce740(ids, i)->data != id.data)
                continue;
            UnkPartList_la7d13c* switches = Parts_la7c8e8(record, 0, 4);
            for (u64 k = 0; k < switches->count; ++k) {
                UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(&switches->data[k]));
                if (!target)
                    continue;
                void* object = target->field_0x10;
                if (!object)
                    continue;
                if (UnkSwitchable_la7d13c* switchable = fn_7100a7cee8(object))
                    switchable->vf_0x168(used);
            }
            UnkPartList_la7d13c* lights = Parts_la7c8e8(record, 2, 1);
            for (u64 k = 0; k < lights->count; ++k) {
                UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(&lights->data[k]));
                void* object = target ? target->field_0x10 : nullptr;
                if (UnkLight_la7d13c* light = fn_7100a7cfc4(object))
                    fn_710079fc24(light, false, used ? 0.3f : 0.02f, 0.0f);
            }
            break;
        }
    }

    self->SetBlackout(used);
}
