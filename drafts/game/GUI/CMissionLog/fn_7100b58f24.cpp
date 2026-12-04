// GUI::CMissionLog (unit 1706): records a mission log entry. With a target it hands the target the
// entry's ids; otherwise a new entry is shown and stored, a new goal (kind 2) is appended to the log's
// text. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkMissionLog.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;

char* fn_7100067204(char* p0, char* p1);
bool CMissionLog_StoreEntryListsInBlackboards(UnkMissionLog* self, bool flag);
struct UnkMissionLogSelf;
struct UnkMissionLogRequest;
void fn_7100b59574(UnkMissionLogSelf* self, UnkMissionLogRequest* request, bool flag);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71727650a8;

// A growable list of string ids (CRntVector's layout).
struct UnkIdList_lb58f24 {
    CStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkIdList_lb58f24(const UnkIdList_lb58f24& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        if (other.count != 0) {
            const CStrId* end = other.data + other.count;
            for (const CStrId* p = other.data; p != end; ++p)
                PushBack(*p);
        }
    }
    ~UnkIdList_lb58f24() {
        if (data) {
            CStrId* p = data;
            for (u32 n = count; n != 0; --n, ++p)
                p->Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    void Reserve(u32 n) {
        if (capacity < n) {
            CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)n * sizeof(CStrId), 8, flags));
            if (CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void PushBack(const CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) CStrId(id);
        ++count;
    }
};

struct UnkMissionLogRecord_lb58f24 {
    u32 kind;
    CStrId id;                // 0x8
    UnkIdList_lb58f24 ids;  // 0x10
};
static_assert(sizeof(UnkMissionLogRecord_lb58f24) == 0x38, "UnkMissionLogRecord_lb58f24 layout");

using UnkMissionLogRecords_lb58f24 = UnkElemArray<UnkMissionLogRecord_lb58f24>;

// The target's list of ids, which fn_71000ce19c copies another one into.
struct UnkTargetIds_lb58f24 {
    u8 unk_0x0[0x28];

    UnkTargetIds_lb58f24& operator=(const UnkIdList_lb58f24& other) {
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(this), reinterpret_cast<const UnkStruct_0x28*>(&other));
        return *this;
    }
};

struct UnkMissionLogTarget_lb58f24 {
    u8 pad_0x0[0x10];
    UnkTargetIds_lb58f24 ids;  // 0x10
};

struct UnkMissionLogLabel_lb58f24 {
    u8 pad_0x0[0x218];
    UnkGuiText shown_text;  // 0x218
};

// A text built for the label (fn_7100066b38 builds it, fn_7100066e44 destroys it).
struct UnkLogText_lb58f24 : UnkGuiText {
    explicit UnkLogText_lb58f24(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    explicit UnkLogText_lb58f24(const UnkGuiText& other) { fn_7100066cac(this, &other); }
    ~UnkLogText_lb58f24() { fn_7100066e44(this); }
    void Append(UnkLogText_lb58f24&& other) {
        fn_7100067204(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&other));
    }
};

struct UnkMissionLog_lb58f24 {
    u8 pad_0x0[0x230];
    UnkMissionLogTarget_lb58f24* target;  // 0x230
    u8 pad_0x238[0x8];
    UnkMissionLogLabel_lb58f24* label;      // 0x240
    UnkMissionLogRecords_lb58f24 entries;   // 0x248
    UnkMissionLogRecords_lb58f24 goals;     // 0x270
    u8 pad_0x298[0xc];
    bool field_0x2a4;
};

inline bool Contains(const UnkMissionLogRecords_lb58f24& records, const CStrId& id) {
    const UnkMissionLogRecord_lb58f24* begin = records.data;
    for (const UnkMissionLogRecord_lb58f24* p = begin + records.count; p != begin;) {
        --p;
        if (p->id == id)
            return true;
    }
    return false;
}

// Shows a new entry (fn_7100b59574 takes its own copy of the record).
inline void ShowEntry(UnkMissionLog_lb58f24* self, UnkMissionLogRecord_lb58f24 record) {
    fn_7100b59574(reinterpret_cast<UnkMissionLogSelf*>(self), reinterpret_cast<UnkMissionLogRequest*>(&record), true);
}

void fn_7100b58f24(UnkMissionLog_lb58f24* self, const UnkMissionLogRecord_lb58f24* record) {
    if (self->target) {
        self->target->ids = record->ids;
    } else {
        switch (record->kind) {
        case 0:
            if (Contains(self->entries, record->id))
                break;
            // fallthrough
        default:
            ShowEntry(self, *record);
            fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(&self->entries), reinterpret_cast<const UnkElem38*>(record));
            break;
        case 2:
            if (Contains(self->goals, record->id))
                break;
            {
                UnkLogText_lb58f24 text(record->id.Text());
                text.Append(UnkLogText_lb58f24("+"));
                if (self->goals.count != 0) {
                    text.Append(UnkLogText_lb58f24("\n\n"));
                    text.Append(UnkLogText_lb58f24(self->label->shown_text));
                }
                fn_71011ec468(reinterpret_cast<UnkGuiDisplayObject*>(self->label), text, false);
                fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(&self->goals), reinterpret_cast<const UnkElem38*>(record));
            }
            break;
        }
    }
    if (!self->field_0x2a4) {
        self->field_0x2a4 = record->id == g_unk_71727650a8;
        CMissionLog_StoreEntryListsInBlackboards(reinterpret_cast<UnkMissionLog*>(self), false);
    }
}
