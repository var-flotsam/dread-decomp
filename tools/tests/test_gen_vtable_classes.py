"""tools/gen_vtable_classes.py on made-up code and tables: each kind of evidence, its order, the conflicts it
reports, the constructor store tracking on hand-encoded instructions, and the --function view (no game data)."""

import struct
import unittest

from tools.tests import _path  # noqa: F401
import gen_vtable_classes as g
import vtables

B = vtables.BASE


# --- a tiny AArch64 encoder for the tracker's tests ------------------------------------------------------------

def adrp(rd, pc, target):
    imm = ((target & ~0xFFF) - (pc & ~0xFFF)) >> 12
    return 0x90000000 | ((imm & 3) << 29) | (((imm >> 2) & 0x7FFFF) << 5) | rd


def add_imm(rd, rn, imm):
    return 0x91000000 | (imm << 10) | (rn << 5) | rd


def ldr(rt, rn, off):
    return 0xF9400000 | ((off // 8) << 10) | (rn << 5) | rt


def str_(rt, rn, off):
    return 0xF9000000 | ((off // 8) << 10) | (rn << 5) | rt


def mov(rd, rm):
    return 0xAA0003E0 | (rm << 16) | rd


def bl(pc, target):
    return 0x94000000 | (((target - pc) >> 2) & 0x3FFFFFF)


def b(pc, target):
    return 0x14000000 | (((target - pc) >> 2) & 0x3FFFFFF)


RET = 0xD65F03C0


def assemble(start, words_at):
    """{address: [word or callable(pc)]} -> one segment of code and the functions' sizes."""
    end = max(a + 4 * len(ws) for a, ws in words_at.items())
    blob = bytearray(end - start)
    for a, ws in words_at.items():
        for k, w in enumerate(ws):
            pc = a + 4 * k
            struct.pack_into("<I", blob, pc - start, w(pc) if callable(w) else w)
    return [(start, bytes(blob))], {a: 4 * len(ws) for a, ws in words_at.items()}


TEXT = B + 0x1000
BASE_TABLE, OWN_TABLE, GOT_SLOT = B + 0x80010, B + 0x80110, B + 0x90000


class Tracker(unittest.TestCase):
    def setUp(self):
        base_ctor, ctor, via_got, member = TEXT, TEXT + 0x100, TEXT + 0x200, TEXT + 0x300
        segs, sizes = assemble(TEXT, {
            # the base constructor stores its table at [x0]
            base_ctor: [lambda pc: adrp(8, pc, BASE_TABLE), add_imm(8, 8, BASE_TABLE & 0xFFF), str_(8, 0, 0), RET],
            # the class's constructor: keeps the object in x19, calls the base's, then stores its own table
            ctor: [mov(19, 0), lambda pc: bl(pc, base_ctor), lambda pc: adrp(8, pc, OWN_TABLE),
                   add_imm(8, 8, OWN_TABLE & 0xFFF), str_(8, 19, 0), RET],
            # the table's object through a GOT slot, plus 0x10 to its address point
            via_got: [lambda pc: adrp(8, pc, GOT_SLOT), ldr(8, 8, GOT_SLOT & 0xFFF), add_imm(8, 8, 0x10),
                      str_(8, 0, 0), RET],
            # a member's table at offset 8, and one stored through another register: neither is the object's
            member: [lambda pc: adrp(8, pc, BASE_TABLE), add_imm(8, 8, BASE_TABLE & 0xFFF), str_(8, 0, 8),
                     add_imm(1, 0, 0x20), str_(8, 1, 0), lambda pc: b(pc, base_ctor)],
        })
        self.addr = dict(base_ctor=base_ctor, ctor=ctor, via_got=via_got, member=member)
        code = g.Code(segs, sizes)
        self.stores = g.Stores(code, {GOT_SLOT: OWN_TABLE - 0x10}, {BASE_TABLE, OWN_TABLE})

    def test_constructor_stores_base_table_then_its_own(self):
        self.assertEqual(self.stores(self.addr["ctor"]), [BASE_TABLE, OWN_TABLE])

    def test_got_slot_and_address_point_offset(self):
        self.assertEqual(self.stores(self.addr["via_got"]), [OWN_TABLE])

    def test_other_offsets_and_registers_are_not_the_object_but_a_tail_call_passes_it_on(self):
        self.assertEqual(self.stores(self.addr["member"]), [BASE_TABLE])

    def test_branch_targets(self):
        code = self.stores.code
        self.assertEqual(g.branch_targets(code.insns(self.addr["ctor"])), [self.addr["base_ctor"]])


class Evidence(unittest.TestCase):
    NAMES = {0x10: "CFoo::refl_GetClass", 0x20: "CBar::refl_GetClass", 0x30: "fn_30"}

    def test_getter_is_the_lowest_short_slot_calling_one_named_getter(self):
        tables = [(0x1000, [0x100, 0x101, 0x102]), (0x2000, [0x200, 0x201]), (0x3000, [0x300])]
        targets = {0x100: [0x30], 0x101: [0x10], 0x102: [0x20],   # slot 1 names CFoo
                   0x200: [0x10, 0x20], 0x201: [None],          # two calls, an indirect one: neither
                   0x300: [0x10]}
        sizes = {0x100: 28, 0x101: 28, 0x102: 4, 0x200: 28, 0x201: 8, 0x300: 400}  # 0x300 is too long
        got = g.getter_evidence(tables, targets.get, sizes, self.NAMES)
        self.assertEqual(got, {0x1000: (1, 0x101, "CFoo")})

    def test_names_need_own_functions_of_one_class(self):
        rows = {0x100: {"name": "nn::atk::Player::vf_0x0", "name_source": "rtti"},
                0x101: {"name": "nn::atk::Player::vf_0x8", "name_source": "rtti"},
                0x102: {"name": "nn::atk::Base::vf_0x10", "name_source": "rtti"},  # shared: not counted
                0x200: {"name": "CThing_Reset", "name_source": "inferred"},
                0x300: {"name": "A::f", "name_source": "symbol"}, 0x301: {"name": "B::g", "name_source": "symbol"}}
        tables = [(0x1000, [0x100, 0x101, 0x102]), (0x2000, [0x200, 0x102]), (0x3000, [0x300, 0x301])]
        self.assertEqual(g.names_evidence(tables, rows), {0x1000: ("nn::atk::Player", 0x100)})

    def test_constructor_class(self):
        self.assertEqual(g.constructor_class("ns::CFoo::refl_MoveConstruct"), "ns::CFoo")
        self.assertIsNone(g.constructor_class("ns::CFoo::refl_Destroy"))


class Assign(unittest.TestCase):
    PARENT = {"CLeaf": "CMid", "CMid": "CRoot", "CRoot": "", "COther": ""}

    def rows(self, **kw):
        args = dict(tables=[], getter={}, constructs={}, source={}, names={}, parent=self.PARENT)
        args.update(kw)
        return g.assign(**args)

    def test_order_of_evidence_and_columns(self):
        tables = [(0x1010, [1, 2, 3]), (0x2010, [4, 5, 6]), (0x3010, [7, 8, 9]), (0x4010, [1, 2, 3, 4])]
        rows, conflicts = self.rows(
            tables=tables, getter={0x1010: (0, 0xa, "CLeaf")},
            constructs={0xc: ("CMid", [0x2010]), 0xd: ("CLeaf", [0x1010])},
            source={0x2010: "CIgnored", 0x3010: "CSourced"}, names={0x4010: ("nn::X", 0xe)})
        self.assertEqual(conflicts, [])
        self.assertEqual(rows, [
            {"table": "0x1010", "vtable": "0x1000", "slots": 3, "class": "CLeaf", "evidence": "getter", "by": "0xa",
             "sourced": "yes"},
            {"table": "0x2010", "vtable": "0x2000", "slots": 3, "class": "CMid", "evidence": "construct",
             "by": "0xc", "sourced": "yes"},
            {"table": "0x3010", "vtable": "0x3000", "slots": 3, "class": "CSourced", "evidence": "source",
             "by": "data", "sourced": "yes"},
            {"table": "0x4010", "vtable": "0x4000", "slots": 4, "class": "nn::X", "evidence": "names", "by": "0xe",
             "sourced": "yes"}])

    def test_base_order_names_ancestors_without_a_table_of_their_own(self):
        tables = [(0x1010, [1]), (0x2010, [2]), (0x3010, [3])]
        # CLeaf's constructor stores the root's, the middle's (twice in a row: one store) and its own table.
        rows, conflicts = self.rows(tables=tables, getter={0x1010: (0, 0xa, "CLeaf")},
                                    constructs={0xd: ("CLeaf", [0x3010, 0x2010, 0x2010, 0x1010])})
        self.assertEqual(conflicts, [])
        got = {r["table"]: (r["class"], r["evidence"], r["sourced"]) for r in rows}
        self.assertEqual(got, {"0x1010": ("CLeaf", "getter", "yes"), "0x2010": ("CMid", "base-order", "inferred"),
                               "0x3010": ("CRoot", "base-order", "inferred")})

    def test_conflicts_are_reported_and_the_getter_wins(self):
        tables = [(0x1010, [1]), (0x2010, [2])]
        rows, conflicts = self.rows(
            tables=tables, getter={0x1010: (0, 0xa, "CMid")},
            # a subclass whose own store was not seen ends on its base's table: no conflict; an unrelated one is
            constructs={0xb: ("CLeaf", [0x1010]), 0xc: ("COther", [0x1010]),
                        0xd: ("CRoot", [0x2010]), 0xe: ("COther", [0x2010])})
        self.assertEqual([r["class"] for r in rows], ["CMid"])
        self.assertEqual(len(conflicts), 2)
        self.assertIn("COther", conflicts[0])
        self.assertNotIn("CLeaf", conflicts[0])
        self.assertIn("left out", conflicts[1])

    def test_constructors_of_unreflected_wrappers_are_not_evidence(self):
        rows, _ = self.rows(tables=[(0x1010, [1])], constructs={0xb: ("KeyElementValue<CLeaf>", [0x1010])})
        self.assertEqual(rows, [])

    def test_render_is_the_header_and_rows(self):
        rows, _ = self.rows(tables=[(0x1010, [1])], getter={0x1010: (0, 0xa, "CLeaf")})
        self.assertEqual(g.render(rows), "table,vtable,slots,class,evidence,by,sourced\n"
                                         "0x1010,0x1000,1,CLeaf,getter,0xa,yes\n")


    def test_a_stale_check_prints_the_lines_that_differ(self):
        committed = "table,class\n0x10,CA\n0x20,CB\n"
        derived = "table,class\n0x10,CA\n0x18,CNew\n0x20,CB2\n"
        lines = g.stale_lines(committed, derived)
        self.assertEqual([x for x in lines if x[:1] in "+-" and x[:3] not in ("---", "+++")],
                         ["-0x20,CB", "+0x18,CNew", "+0x20,CB2"])
        self.assertEqual(g.stale_lines(derived, derived), [])


class FunctionView(unittest.TestCase):
    def test_slot_is_traced_to_the_ancestor_that_introduces_it(self):
        rows = [{"table": "0x1010", "class": "CLeaf", "evidence": "getter", "sourced": "yes"},
                {"table": "0x2010", "class": "CMid", "evidence": "getter", "sourced": "yes"},
                {"table": "0x3010", "class": "CRoot", "evidence": "getter", "sourced": "yes"}]
        slots = [{"table": 0x1010, "slot": s, "function": f} for s, f in enumerate([0xa0, 0xa1, 0xa2])]
        slots += [{"table": 0x2010, "slot": s, "function": f} for s, f in enumerate([0xb0, 0xb1, 0xb2])]
        slots += [{"table": 0x3010, "slot": s, "function": f} for s, f in enumerate([0xc0, 0xc1])]
        fn_rows = {0xa2: {"name": "fn_a2", "size": "16", "status": "O"}, 0xb2: {"name": "fn_b2", "size": "8",
                                                                               "status": "U"}}
        out = g.function_view(0xa2, rows, slots, {"CLeaf": "CMid", "CMid": "CRoot", "CRoot": ""}, fn_rows)
        self.assertEqual(out[0], "0xa2 fn_a2 (16 bytes, O): in 1 table slots")
        self.assertIn("  table 0x1010 slot 2: CLeaf (getter, yes)", out)
        self.assertIn("  CLeaf, slot 2: introduced by CMid", out)
        self.assertIn("    CMid: 0xb2 fn_b2 (8 bytes, U)", out)
        self.assertIn("    CRoot: 2 slots, not this one", out)


if __name__ == "__main__":
    unittest.main()
