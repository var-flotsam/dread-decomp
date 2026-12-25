// Unit 2569 (the play report, src/game/UnkPlayReport.cpp): builds a report of the given kind and ids, fills its
// header and appends `extra`'s entries, keeps a copy in the owner's list, then sends it as an nn::prepo play
// report (each entry as an integer, a float or a string) for the current user.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/prepo.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

// A report entry: its key, a string value and the integer and float values; the first of these that is set
// (not negative, not empty) is the one sent.
struct UnkReportEntry_lec4454 {
    CStrId key;
    CStrId value;
    s64 int_value;
    f32 float_value;
};
static_assert(sizeof(UnkReportEntry_lec4454) == 0x20, "");

// The report's copy (src/game/UnkPlayReport_Copy_b49.cpp) and its reset (src/game/UnkTU2569/
// UnkTU2569_Clear_lec4d1c.cpp), declared with those definitions' exact types.
struct UnkPlayReportCopy;
void fn_7100ec536c(UnkPlayReportCopy* self, const UnkPlayReportCopy* other);
struct UnkIdRecord_lec4d1c;
void fn_7100ec4d1c(UnkIdRecord_lec4d1c* self);

// The report (0x40 bytes): its kind, two ids and its entries. Its copy constructor and destructor call the
// out-of-line copy and reset; its constructor, header fill and entry append are free functions defined
// elsewhere under their own names for the record (declared below with those definitions' exact types).
struct UnkReportBody_lec4454 {
    u32 kind;
    CStrId field_0x8;
    CStrId field_0x10;
    base::global::CRntVector<UnkReportEntry_lec4454> entries;  // 0x18
};

struct UnkReport_lec4454 {
    union {
        UnkReportBody_lec4454 body;
    };

    UnkReport_lec4454(const UnkReport_lec4454& other) {
        fn_7100ec536c(reinterpret_cast<UnkPlayReportCopy*>(this), reinterpret_cast<const UnkPlayReportCopy*>(&other));
    }
    ~UnkReport_lec4454() { fn_7100ec4d1c(reinterpret_cast<UnkIdRecord_lec4d1c*>(this)); }
};
static_assert(sizeof(UnkReport_lec4454) == 0x40, "");

// The record as the constructor names it (src/game/UnkTU2569/UnkTU2569_Construct_lec489c.cpp).
struct UnkIdRecord_lec489c;
void fn_7100ec489c(UnkIdRecord_lec489c* self, u32 kind, const CStrId* a, const CStrId* b);

// The record as the header fill names it (src/game/UnkPlayReport.cpp).
struct UnkPlayReport;
bool fn_7100ec32c0(UnkPlayReport* self, bool fixed_mode);

// Appends a copy of each of `src`'s entries to the record's (src/game/UnkTU2569/UnkTU2569_Index_ovb0245.cpp).
// Its first argument carries nothing: the call leaves that register as it was.
template <bool kSwapped>
struct UnkIdEntryT_ovb0245;
using UnkIdVec_ovb0245 = base::global::CRntVector<UnkIdEntryT_ovb0245<true>>;
struct UnkIdOwner_ovb0245;
void fn_7100ec4ad8(void* unused, UnkIdOwner_ovb0245* owner, UnkIdVec_ovb0245* src);
using AppendEntriesNoArg_lec4454 = void (*)(UnkNoArg, UnkIdOwner_ovb0245*, UnkIdVec_ovb0245*);

// Holds a report built by fn_7100ec489c and destroys it at the end of the scope.
struct UnkReportHolder_lec4454 {
    union {
        UnkReport_lec4454 report;
    };
    UnkReportHolder_lec4454(u32 kind, CStrId a, CStrId b) {
        fn_7100ec489c(reinterpret_cast<UnkIdRecord_lec489c*>(&report), kind, &a, &b);
    }
    ~UnkReportHolder_lec4454() { report.~UnkReport_lec4454(); }
};

// nn::prepo::PlayReport::Add with a float value (in the SDK this game links; lib/nnsdk's header lacks it).
nn::Result PlayReportAddFloat_lec4454(nn::prepo::PlayReport* report, const char* key, f32 value) asm(
    "_ZN2nn5prepo10PlayReport3AddEPKcf");

// The current user (src/engine/UnkUnit110/UnkUnit110_Ids_b65a1.cpp).
// (Named as src/game/UnkTU2621/UnkTU2621_Save_ovb0235.cpp declares it.)
#include "game/UnkUserId_b0235.h"

// Adds one entry to the play report: its integer value when that is not negative, else its float value when
// that is not negative, else its string value unless that is empty.
inline void AddEntry_lec4454(nn::Result* result, nn::prepo::PlayReport& play_report, UnkReportEntry_lec4454 entry) {
    if (entry.int_value >= 0)
        *result = play_report.Add(entry.key.Text(), entry.int_value);
    else if (entry.float_value >= 0.0f)
        *result = PlayReportAddFloat_lec4454(&play_report, entry.key.Text(), entry.float_value);
    else if (entry.value.data == &g_string_pool->empty)
        *result = nn::ResultSuccess();
    else
        *result = play_report.Add(entry.key.Text(), entry.value.Text());
}

struct UnkReporter_lec4454 {
    base::global::CRntVector<UnkReport_lec4454> reports;
    bool enabled;  // 0x28
};

bool fn_7100ec4454(UnkReporter_lec4454* self, u32 kind, CStrId a, CStrId b,
                   base::global::CRntVector<UnkReportEntry_lec4454>* extra) {
    if (!self->enabled)
        return false;
    UnkReportHolder_lec4454 holder(kind, a, b);
    UnkReport_lec4454& report = holder.report;
    if (!fn_7100ec32c0(reinterpret_cast<UnkPlayReport*>(&report), kind == 0))
        return false;
    if (extra)
        reinterpret_cast<AppendEntriesNoArg_lec4454>(&fn_7100ec4ad8)(
            UnkNoArg(), reinterpret_cast<UnkIdOwner_ovb0245*>(&report), reinterpret_cast<UnkIdVec_ovb0245*>(extra));
    self->reports.PushBackCopy(report);

    nn::prepo::PlayReport play_report(a.Text());
    char buffer[0x20b];
    play_report.SetBuffer(buffer, sizeof(buffer));
    for (const UnkReportEntry_lec4454& entry : report.body.entries) {
        nn::Result result;
        AddEntry_lec4454(&result, play_report, entry);
        if (result.IsFailure())
            break;
    }
    UnkUserId_b0235 user = fn_71001329f0();
    return play_report.Save(reinterpret_cast<const nn::account::Uid&>(user)).IsSuccess();
}
