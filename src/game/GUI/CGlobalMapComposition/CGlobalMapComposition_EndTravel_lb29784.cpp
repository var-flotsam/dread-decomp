// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): the end of a travel: fades out the three sounds,
// leaves the two deferred sets, drops the travel line and restarts the markers it joined, resets the travel's
// ids and calls the target back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/UnkSound.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CStrId;

// Reserves an area list.
void fn_7100b2b538(char* p0, u32 p1);

// What an area entry shows on the map.
struct UnkMapMarkerView_lb29784 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78(s32 state, bool flag);
};

// An area entry: its id and two words, the first what shows it.
struct UnkMapAreaEntry_lb29784 {
    CStrId id;
    UnkMapMarkerView_lb29784* view;
    void* field_0x10;

    UnkMapAreaEntry_lb29784() : id("", true), view(nullptr), field_0x10(nullptr) {}
};
static_assert(sizeof(UnkMapAreaEntry_lb29784) == 0x18, "UnkMapAreaEntry_lb29784 size");

// An array of area entries laid out as base::global::CRntVector, its reserve out of line.
struct UnkMapAreaList_lb29784 {
    UnkMapAreaEntry_lb29784* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_7100b2b538(reinterpret_cast<char*>(this), n); }

    // The entry at `index`, growing the list to hold it (CRntVector::GrowAt).
    UnkMapAreaEntry_lb29784& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 grown = capacity;
            if (grown <= index && step != 0)
                grown = (index / step + 1) * step;
            Reserve(grown);
            u32 n = index + 1;
            Reserve(n);
            for (u32 i = count; i < n; ++i)
                new (&data[i]) UnkMapAreaEntry_lb29784();
            count = n;
        }
        return data[index];
    }
};
static_assert(sizeof(UnkMapAreaList_lb29784) == 0x28, "UnkMapAreaList_lb29784 size");

// A region: two area lists and its marker on the map.
struct UnkMapRegion_lb29784 {
    UnkMapAreaList_lb29784 first;   // 0x0
    UnkMapAreaList_lb29784 second;  // 0x28
    void* marker;                   // 0x50
};
static_assert(sizeof(UnkMapRegion_lb29784) == 0x58, "UnkMapRegion_lb29784 size");

// A handle on a sound: the reference and the serial it was taken with.
struct UnkMapSoundRef_lb29784 {
    UnkSound* sound;
    s64 serial;
};
struct UnkMapSoundHandle_lb29784 {
    UnkMapSoundRef_lb29784* ref;
    s64 serial;

    UnkSound* Get() const {
        if (ref && ref->serial == serial && serial != -1)
            return ref->sound;
        return nullptr;
    }
    void FadeOut() const {
        if (UnkSound* sound = Get())
            fn_7100105a80(sound, 0.2f, 0.0f);
    }
};

// A registration in a deferred set: the set, removed from it by the entry's address.
struct UnkMapRegistration_lb29784 {
    base::DeferredSet<void>* set;
    u8 pad_0x8[0x10];

    void Remove() {
        if (set) {
            fn_71004f3ea4(set, this);
            set = nullptr;
        }
    }
};

// Who is told when the travel is over.
struct UnkMapTarget_lb29784 {
    void* object;
    void (*on_end)(void* object, bool flag);
};

using UnkMapRegions_lb29784 = CRntSmallDictionary<CStrId, UnkMapRegion_lb29784>;

// Whether the regions have this key.
static inline bool Contains(UnkMapRegions_lb29784& regions, const CStrId& key) {
    return regions.Find(key) != regions.End();
}

struct UnkMapComposition_lb29784 {
    u8 pad_0x0[0x5b0];
    UnkMapRegions_lb29784 regions;  // 0x5b0
    u8 pad_0x5d8[0x38];
    UnkGuiDisplayObject* line;               // 0x610: the travel line
    s32 from_index;                          // 0x618
    s32 to_index;                            // 0x61c
    u8 pad_0x620[0xf0];
    UnkMapSoundHandle_lb29784 open_sound;       // 0x710
    UnkMapSoundHandle_lb29784 close_sound;      // 0x720
    UnkMapSoundHandle_lb29784 travel_sound;     // 0x730
    UnkMapRegistration_lb29784 registration_a;  // 0x740
    UnkMapRegistration_lb29784 registration_b;  // 0x758
    UnkMapTarget_lb29784 target;                // 0x770
    CStrId scenario;                            // 0x780
    CStrId target_area;                         // 0x788
    CStrId room;                                // 0x790
    CStrId marker;                              // 0x798

    // The region with this key, or null.
    UnkMapRegion_lb29784* Region(CStrId key) {
        if (!Contains(regions, key))
            return nullptr;
        return regions.Find(key);
    }
};
static_assert(__builtin_offsetof(UnkMapComposition_lb29784, line) == 0x610, "UnkMapComposition_lb29784 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb29784, open_sound) == 0x710, "UnkMapComposition_lb29784 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb29784, target) == 0x770, "UnkMapComposition_lb29784 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb29784, marker) == 0x798, "UnkMapComposition_lb29784 layout");

void fn_7100b29784(UnkMapComposition_lb29784* self) {
    self->open_sound.FadeOut();
    self->close_sound.FadeOut();
    self->travel_sound.FadeOut();
    self->registration_a.Remove();
    self->registration_b.Remove();
    if (self->line) {
        fn_71011b57c4(g_unk_717271e8f8, self->line);
        self->line = nullptr;
        UnkMapRegion_lb29784* from = self->Region(self->scenario);
        UnkMapRegion_lb29784* to = self->Region(self->room);
        from->first.GrowAt(self->from_index).view->vf_0x78(0x7fffffff, true);
        to->first.GrowAt(self->to_index).view->vf_0x78(0x7fffffff, true);
        self->from_index = -1;
        self->to_index = -1;
    }
    self->scenario.Reset();
    self->target_area.Reset();
    self->room.Reset();
    self->marker.Reset();
    self->target.on_end(self->target.object, true);
}
