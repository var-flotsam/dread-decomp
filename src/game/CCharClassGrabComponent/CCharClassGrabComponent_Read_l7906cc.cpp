// CCharClassGrabComponent unit (tools/tu_map.py, the name from reflection): the class's read. After the base
// read, it empties the list of grabs at +0x58 and fills it again from the file: for each grab its kind ("Default",
// "Grabber" or "Grabbed"), two names, its flags and two sets of limits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkVtableList.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CCharClassComponent.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;
using base::math::Vector3;

// As src/game/CCharClassGrabComponent/CCharClassGrabComponent_Read_A3_b72.cpp defines it.
struct UnkGrabRecord_A3_b72;
void fn_7100790cbc(UnkGrabRecord_A3_b72* self, CRntFile* file);

// Which of being on the ground and off it a grab wants. The empty set is a guarded static.
struct UnkGroundSet_l7906cc {
    u32 bits;

    UnkGroundSet_l7906cc(u32 bits) : bits(bits) {}
    UnkGroundSet_l7906cc(const UnkGroundSet_l7906cc& other) : bits(other.bits) {}
};

struct UnkGroundSetZero_l7906cc {
    u32 value;
    UnkGroundSetZero_l7906cc() : value(0) {}
};

inline const UnkGroundSetZero_l7906cc& EmptyGroundSet_l7906cc() {
    static UnkGroundSetZero_l7906cc s_value asm("g_unk_7172716dcc");
    return s_value;
}

// A grab (game/GrabDescription.h) with the limits it is checked against.
template <class Limits>
struct UnkGrabOf_l7906cc {
    s32 kind = 1;
    CStrId other_class = CStrId("", true);
    CStrId action = CStrId("", true);
    CStrId other_action;
    bool send_actions = false;
    u32 field_0x24 = 0;
    bool field_0x28 = false;
    bool disabled = false;
    bool field_0x2a = true;
    bool field_0x2b = true;
    bool field_0x2c = true;
    f32 field_0x30 = 0.0f;  // stored here as a float, as CSmartObjectComponent's constructor does
    Limits limits;
    Limits start_limits;

    UnkGrabOf_l7906cc() {}
    UnkGrabOf_l7906cc(const UnkGrabOf_l7906cc& other) = default;
    ~UnkGrabOf_l7906cc();  // fn_7100431cec
};

// Local to this file, so their constructors are inlined into the read.
namespace {

constexpr f32 kUnbounded_l7906cc = 3.40282347e+38f;

inline Vector3 Opposite_l7906cc(const Vector3& v) { return Vector3(-v.x, -v.y, -v.z); }

// Where the other actor has to be for the grab (game/GrabDescription.h): anywhere until it is read.
struct UnkGrabLimits_l7906cc {
    Vector3 min;
    Vector3 max;
    f32 other_max_drop;
    f32 owner_max_drop;
    UnkGroundSet_l7906cc other_ground = EmptyGroundSet_l7906cc().value;
    UnkGroundSet_l7906cc owner_ground = EmptyGroundSet_l7906cc().value;

    explicit UnkGrabLimits_l7906cc(
        const Vector3& extent = Vector3(kUnbounded_l7906cc, kUnbounded_l7906cc, kUnbounded_l7906cc))
        : min(Opposite_l7906cc(extent)), max(extent) {}
};

using UnkGrabDescription_l7906cc = UnkGrabOf_l7906cc<UnkGrabLimits_l7906cc>;
static_assert(sizeof(UnkGrabDescription_l7906cc) == 0x88, "UnkGrabDescription_l7906cc layout");

struct UnkGrabNode_l7906cc {
    UnkGrabDescription_l7906cc value;
    UnkGrabNode_l7906cc* next;

    explicit UnkGrabNode_l7906cc(const UnkGrabDescription_l7906cc& value) : value(value), next(nullptr) {}
};

}  // namespace

struct UnkGrabClass_l7906cc {
    u8 pad_0x0[0x58];
    base::UnkVtableList<UnkGrabNode_l7906cc> grabs;  // 0x58
};

// The kind a name in the file stands for; 0 for none of them.
static inline s32 GrabKind_l7906cc(const char* name) {
    if (!__builtin_strcmp(name, "Default"))
        return 1;
    if (!__builtin_strcmp(name, "Grabber"))
        return 2;
    if (!__builtin_strcmp(name, "Grabbed"))
        return 3;
    return 0;
}

bool fn_71007906cc(UnkGrabClass_l7906cc* self, CRntFile* file) {
    bool result = fn_71011aced4(reinterpret_cast<UnkCollisionClassDef*>(self), file);
    if (result) {
        s32 count = 0;
        CRntFile_Read(file, &count, 4, 1);
        self->grabs.ClearDestroying();
        for (s32 i = 0; i < count; ++i) {
            UnkGrabDescription_l7906cc grab;
            const char* kind;
            const char* other_class;
            const char* action;
            CRntFile_ReadCString(file, &kind);
            CRntFile_ReadCString(file, &other_class);
            CRntFile_ReadCString(file, &action);
            CRntFile_Read(file, &grab.field_0x24, 4, 1);
            CRntFile_Read(file, &grab.field_0x28, 1, 1);
            CRntFile_Read(file, &grab.disabled, 1, 1);
            CRntFile_Read(file, &grab.field_0x2b, 1, 1);
            CRntFile_Read(file, &grab.field_0x2c, 1, 1);
            grab.other_class.ReleaseAndTake(CStrId(other_class, true));
            grab.action.ReleaseAndTake(CStrId(action, true));
            grab.kind = GrabKind_l7906cc(kind);
            fn_7100790cbc(reinterpret_cast<UnkGrabRecord_A3_b72*>(&grab.limits), file);
            fn_7100790cbc(reinterpret_cast<UnkGrabRecord_A3_b72*>(&grab.start_limits), file);
            void* memory = self->grabs.allocator->Allocate(sizeof(UnkGrabNode_l7906cc), 8, self->grabs.flags);
            if (memory)
                self->grabs.PushBack(new (memory) UnkGrabNode_l7906cc(grab));
        }
    }
    return result;
}
