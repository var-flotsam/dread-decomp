// CModelUpdaterComponent's unit: reads a queued model event from a property bag: its position, its three
// times (each stored as a float or an int) and the name of the node it applies to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

struct UnkModelEvent_ovb0032;

// The event as this function fills it.
struct UnkModelEventView_l16ed2c {
    f32 pos_x;      // 0x0
    f32 pos_y;      // 0x4
    f32 pos_z;      // 0x8
    f32 init_time;  // 0xc
    f32 time;       // 0x10
    f32 end_time;   // 0x14
    CStrId node;    // 0x18
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l16ed2c(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = id.data->Key();
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

static inline PropertyRecord* End_l16ed2c(PropertyBag& bag) {
    return &bag.records.data[bag.records.count];
}

// Reads the number named `id`, stored as a float or an int, into `out`; leaves it when there is none.
static inline void ReadNumber_l16ed2c(PropertyBag& bag, const CStrId& id, f32& out) {
    PropertyRecord* it = FindRecord_l16ed2c(bag, id);
    if (it != End_l16ed2c(bag)) {
        switch (it->kind) {
            case 'f':
                CRntFile_Seek(&bag.stream, it->position, 0);
                fn_710007c70c(&bag.stream, &out, 4);
                break;
            case 'i': {
                s32 value;
                CRntFile_Seek(&bag.stream, it->position, 0);
                fn_710007c70c(&bag.stream, &value, 4);
                out = value;
                break;
            }
        }
    }
}

// The text named `id`, or null when there is none.
static inline const char* ReadText_l16ed2c(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* it = FindRecord_l16ed2c(bag, id);
    if (it != End_l16ed2c(bag) && it->kind == 's')
        return reinterpret_cast<const char*>(bag.stream.data) + it->position;
    return nullptr;
}

void fn_710116ed2c(UnkModelEvent_ovb0032* out, void* source) {
    UnkModelEventView_l16ed2c* event = reinterpret_cast<UnkModelEventView_l16ed2c*>(out);
    PropertyBag& bag = *static_cast<PropertyBag*>(source);
    ReadNumber_l16ed2c(bag, CStrId("PosX", true), event->pos_x);
    ReadNumber_l16ed2c(bag, CStrId("PosY", true), event->pos_y);
    ReadNumber_l16ed2c(bag, CStrId("PosZ", true), event->pos_z);
    ReadNumber_l16ed2c(bag, CStrId("InitTime", true), event->init_time);
    ReadNumber_l16ed2c(bag, CStrId("Time", true), event->time);
    ReadNumber_l16ed2c(bag, CStrId("EndTime", true), event->end_time);
    if (const char* node = ReadText_l16ed2c(bag, CStrId("Node", true)))
        event->node.ReleaseAndTake(CStrId(node, true));
}
