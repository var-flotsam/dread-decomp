// CCharClassSwarmControllerComponent's unit: the component's read. After the base read, each of its three
// id lists is emptied and refilled from the file (a count, then that many strings), the two groups of path
// resources are set from three texts each, and +0xdc caches the square of +0xd8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;

struct UnkSwarmPaths_l737450;
void fn_7100737450(UnkSwarmPaths_l737450* self, const CRntString* first, const CRntString* second,
                   const CRntString* third);

// Up to ten ids stored in place after their count.
struct UnkSwarmIdList_l7370cc {
    u32 count;
    u8 storage[10 * sizeof(CStrId)];

    CStrId* items() { return reinterpret_cast<CStrId*>(storage); }

    void Clear() {
        for (u64 i = 0; i < count; ++i)
            items()[i].Reset();
        count = 0;
    }

    // Takes the id into the next free slot, leaving it empty.
    void Add(CStrId& id) {
        CStrId::MoveConstruct(&items()[count], id);
        ++count;
    }
};
static_assert(sizeof(UnkSwarmIdList_l7370cc) == 0x54, "UnkSwarmIdList_l7370cc layout");

struct UnkSwarmController_l7370cc {
    u8 pad_0x0[0xd8];
    f32 field_0xd8;
    f32 field_0xdc;
    u8 pad_0xe0[0x180 - 0xe0];
    CRntString sImpactSoundSmallGroup;
    CRntString sImpactSoundMediumGroup;
    CRntString sImpactSoundLargeGroup;
    CRntString sMoveSoundSmallGroup;
    CRntString sMoveSoundMediumGroup;
    CRntString sMoveSoundLargeGroup;
    u8 impact_paths[0x48];
    u8 move_paths[0x48];
    u8 pad_0x330[0x4];
    UnkSwarmIdList_l7370cc field_0x334;
    UnkSwarmIdList_l7370cc field_0x388;
    UnkSwarmIdList_l7370cc field_0x3dc;
};
static_assert(__builtin_offsetof(UnkSwarmController_l7370cc, impact_paths) == 0x2a0, "layout");
static_assert(__builtin_offsetof(UnkSwarmController_l7370cc, field_0x334) == 0x334, "layout");

bool fn_71007370cc(UnkSwarmController_l7370cc* self, CRntFile* file) {
    bool result = fn_71011aced4(reinterpret_cast<UnkCollisionClassDef*>(self), file);
    if (result) {
        self->field_0x334.Clear();
        s32 first_count = 0;
        CRntFile_Read(file, &first_count, sizeof(first_count), 1);
        for (s32 i = 0; i < first_count; ++i) {
            const char* text;
            CRntFile_ReadCString(file, &text);
            CStrId id(text, true);
            self->field_0x334.Add(id);
        }

        self->field_0x388.Clear();
        s32 second_count = 0;
        CRntFile_Read(file, &second_count, sizeof(second_count), 1);
        for (s32 i = 0; i < second_count; ++i) {
            const char* text;
            CRntFile_ReadCString(file, &text);
            CStrId id(text, true);
            self->field_0x388.Add(id);
        }

        self->field_0x3dc.Clear();
        s32 third_count = 0;
        CRntFile_Read(file, &third_count, sizeof(third_count), 1);
        for (s32 i = 0; i < third_count; ++i) {
            const char* text;
            CRntFile_ReadCString(file, &text);
            CStrId id(text, true);
            self->field_0x3dc.Add(id);
        }

        fn_7100737450(reinterpret_cast<UnkSwarmPaths_l737450*>(self->impact_paths), &self->sImpactSoundSmallGroup,
                      &self->sImpactSoundMediumGroup, &self->sImpactSoundLargeGroup);
        fn_7100737450(reinterpret_cast<UnkSwarmPaths_l737450*>(self->move_paths), &self->sMoveSoundSmallGroup,
                      &self->sMoveSoundMediumGroup, &self->sMoveSoundLargeGroup);
        self->field_0xdc = self->field_0xd8 * self->field_0xd8;
    }
    return result;
}
