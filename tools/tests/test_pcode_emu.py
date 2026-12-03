"""tools/pcode_emu.py's compare() on runs cut off by steps, with a per-run step budget
(Machine.scale, which port_lift raises to retry a long loop). No game data: the runs are
stand-ins carrying only what compare reads. Skipped when pyelftools is not installed."""

import unittest
from types import SimpleNamespace

from tools.tests import _path  # noqa: F401

try:
    import pcode_emu
except ImportError:  # pyelftools missing
    pcode_emu = None


def run(end: str, steps: int, scale: int = 1, cut=None, events=None, undef=()):
    return SimpleNamespace(events=events or [(("end", end), ())], steps=steps, scale=scale, cut=cut, clipped=False,
                           undef_mem=set(undef), calls_room=0)


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class CutOff(unittest.TestCase):
    def test_two_cut_off_runs_decide_nothing(self):
        n = pcode_emu.MAX_STEPS
        d = pcode_emu.compare(run("time-out", n + 1, cut="steps"), run("time-out", n + 1, cut="events"), None)
        self.assertTrue(d.startswith("skip: "), d)

    def test_slower_lift_judged_by_its_own_budget(self):
        n = pcode_emu.MAX_STEPS
        short = n // pcode_emu.SLOWER
        # The original ended after `short` steps: a lift cut off at the default budget is too slow.
        d = pcode_emu.compare(run("return", short), run("time-out", n + 1, cut="steps"), None)
        self.assertTrue(d.startswith("the lift ran out of steps"), d)
        # An original that needed more than the default budget / SLOWER is not held to it.
        d = pcode_emu.compare(run("return", short + 1), run("time-out", n + 1, cut="steps"), None)
        self.assertTrue(d.startswith("skip: "), d)
        # With a retry budget, the same original is held to the larger one.
        k = pcode_emu.RETRY_SCALE
        d = pcode_emu.compare(run("return", short + 1), run("time-out", n * k + 1, k, "steps"), None)
        self.assertTrue(d.startswith("the lift ran out of steps"), d)

    CALL = (("call", 0x7100001000, (), ()), ())

    def test_slower_after_a_noreturn_call_or_a_trap(self):
        # The original called a [[noreturn]] callee (or trapped) and ended; the lift made the same
        # call and then spun until its step budget ran out: a difference, not a skip.
        n = pcode_emu.MAX_STEPS
        for end in ("noreturn", "trap"):
            orig = run(end, 10, events=[self.CALL, (("end", end), ())])
            lift = run("time-out", n + 1, cut="steps", events=[self.CALL, (("end", "time-out"), ())])
            d = pcode_emu.compare(orig, lift, None)
            self.assertTrue(d.startswith("the lift ran out of steps"), (end, d))
            # Cut off for another reason (events, snapshot room) it still decides nothing.
            lift.cut = "events"
            d = pcode_emu.compare(orig, lift, None)
            self.assertTrue(d.startswith("skip: "), (end, d))

    def test_a_lift_spinning_where_the_original_hangs(self):
        # The original spins forever on `b .` (ended as a hang); a lift spinning in a loop of its
        # own, cut off with no event past the original's, is not rejected.
        n = pcode_emu.MAX_STEPS
        orig = run("hang", 10, events=[self.CALL, (("end", "hang"), ())])
        lift = run("time-out", n + 1, cut="steps", events=[self.CALL, (("end", "time-out"), ())])
        d = pcode_emu.compare(orig, lift, None)
        self.assertTrue(d.startswith("skip: "), d)
        # One that makes another call first still differs.
        lift = run("time-out", n + 1, cut="steps",
                   events=[self.CALL, (("call", 0x7100002000, (), ()), ()), (("end", "time-out"), ())])
        d = pcode_emu.compare(orig, lift, None)
        self.assertFalse(d.startswith("skip: ") or d == "", d)


if __name__ == "__main__":
    unittest.main()


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class Changes(unittest.TestCase):
    """Events carry the bytes changed since the one before; the memory at an event is all of them."""

    def test_written_follows_the_changes(self):
        events = [(("call", 1, (), ()), ((0x10, 1), (0x11, 2))), (("call", 2, (), ()), ((0x11, None), (0x12, 3))),
                  (("end", "return"), ((0x10, 4),))]
        self.assertEqual(pcode_emu.written(events, 0), {0x10, 0x11})
        self.assertEqual(pcode_emu.written(events, 2), {0x10, 0x12})

    def test_a_byte_written_back_before_the_next_event_is_no_change(self):
        m = SimpleNamespace(dirty={0x10: 5}, _ckpt={0x10: 5}, _touched={0x10}, events=[], snapshot_bytes=0,
                            calls_room=0, scale=1, cut=None, steps=0, putback={}, stale=set(),
                            _loaded=None, _all_loads=set(), _loaded_before=set(), unsure=set())
        m.max_events = lambda: 99
        pcode_emu.Machine.checkpoint(m, ("call", 1, (), ()))
        m.dirty[0x11] = 7
        m._touched = {0x11}
        pcode_emu.Machine.checkpoint(m, ("end", "return"))
        self.assertEqual([e[1] for e in m.events], [(), ((0x11, 7),)])


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class BeforeTheFault(unittest.TestCase):
    """Calls before the original's fault compare a 32-bit argument by its low half, as elsewhere."""

    def runs(self, lift_s0):
        call = lambda v: (("call", 0x71006589cc, ((0, 64), (100, 32)), ((0, 0x5000), (100, v))), ())
        orig = run("fault", 10, events=[call(0xc042a4356d779ff2), (("end", "fault"), ())])
        lift = run("return", 10, events=[call(lift_s0), (("call", 0x7100744e1c, (), ()), ()), (("end", "return"), ())])
        return orig, lift

    def test_upper_half_of_a_32_bit_argument(self):
        self.assertTrue(pcode_emu.compare(*self.runs(0x6d779ff2), None).startswith("skip: "))

    def test_low_half_still_differs(self):
        self.assertEqual(pcode_emu.compare(*self.runs(0x6d779ff3), None), "event 0 before the original's fault")


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class UndefinedBytes(unittest.TestCase):
    """A struct copy's padding, copied from stack the original never wrote, is not compared."""

    def events(self, mem):
        return [(("call", 0x7100001570, (), ()), tuple(sorted(mem.items()))), (("end", "return"), tuple(sorted(mem.items())))]

    def test_padding_copied_by_the_original_only(self):
        orig = run("return", 10, events=self.events({0x1000: 1, 0x1001: 0, 0x1002: 0}), undef={0x1001, 0x1002})
        lift = run("return", 10, events=self.events({0x1000: 1}))
        self.assertEqual(pcode_emu.compare(orig, lift, None), "")

    def test_a_missing_defined_byte_still_differs(self):
        orig = run("return", 10, events=self.events({0x1000: 1, 0x1001: 0}), undef={0x1002})
        lift = run("return", 10, events=self.events({0x1000: 1}))
        self.assertTrue(pcode_emu.compare(orig, lift, None).startswith("memory at event 0"))


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class FloatToInt(unittest.TestCase):
    """Scalar fcvt*s/fcvt*u run directly: unsigned forms saturate to 0 and all ones."""

    def convert(self, w: int, value: float, double: bool = False) -> int:
        import struct
        m = pcode_emu.Machine.__new__(pcode_emu.Machine)
        m.regs, m.undef_vn, m.state, m.lift, m.vnarrow = bytearray(0x10000), set(), {}, None, {}
        m.vnarrow_at, m.steps = {}, 0
        q1 = pcode_emu.Q0 + pcode_emu.QSTRIDE
        m.regs[q1:q1 + 8] = struct.pack("<d", value) if double else struct.pack("<f", value) + bytes(4)
        m.set_reg(pcode_emu.X0, 8, 0xDEADBEEFDEADBEEF)
        self.assertEqual(m.step(0x7100000000, w, *range(6)), ("next", 0))
        return m.x(0)

    def test_saturation_and_rounding(self):
        base = 0x1E200020  # w0 <- s1
        fcvtzu, fcvtzs, fcvtmu, fcvtps, fcvtas, fcvtns = (base | 3 << 19 | 1 << 16, base | 3 << 19, base | 2 << 19 | 1 << 16,
                                                          base | 1 << 19, base | 4 << 16, base)
        self.assertEqual(self.convert(fcvtzu, 5e9), 0xFFFFFFFF)  # (Ghidra's TRUNC: 0x7fffffff)
        self.assertEqual(self.convert(fcvtzu, -3.0), 0)
        self.assertEqual(self.convert(fcvtzu, float("nan")), 0)
        self.assertEqual(self.convert(fcvtzs, -1.5), 0xFFFFFFFF)
        self.assertEqual(self.convert(fcvtzs, 5e9), 0x7FFFFFFF)
        self.assertEqual(self.convert(fcvtzs, float("-inf")), 0x80000000)
        self.assertEqual(self.convert(fcvtmu, 2.7), 2)
        self.assertEqual(self.convert(fcvtps, -2.5), 0xFFFFFFFE)
        self.assertEqual(self.convert(fcvtas, 2.5), 3)
        self.assertEqual(self.convert(fcvtns, 2.5), 2)
        self.assertEqual(self.convert(fcvtzu | 1 << 31 | 1 << 22, 1e20, True), 0xFFFFFFFFFFFFFFFF)  # fcvtzu x0, d1

    def test_rounding_stays_float(self):
        import struct
        m = pcode_emu.Machine.__new__(pcode_emu.Machine)
        m.regs, m.undef_vn, m.state, m.lift, m.vnarrow = bytearray(0x10000), set(), {}, None, {}
        m.vnarrow_at, m.steps = {}, 0
        q1, q2 = pcode_emu.Q0 + pcode_emu.QSTRIDE, pcode_emu.Q0 + 2 * pcode_emu.QSTRIDE
        for rmode, value, want in ((2, 649.7, 649.0), (1, -0.5, -0.0), (0, 2.5, 2.0), (4, 2.5, 3.0), (3, -1.7, -1.0)):
            m.regs[q1:q1 + 4] = struct.pack("<f", value)
            self.assertEqual(m.step(0x7100000000, 0x1E244022 | rmode << 15, *range(6)), ("next", 0))  # frint* s2, s1
            got = struct.unpack("<f", bytes(m.regs[q2:q2 + 4]))[0]
            self.assertEqual((got, str(got)), (want, str(want)), (rmode, value))



@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class Snapshots(unittest.TestCase):
    def test_module_addresses_move_to_ours(self):
        import json
        import os
        import tempfile
        import zlib
        page = bytearray(pcode_emu.PAGE)
        page[8:16] = (pcode_emu.RECOMP_MAIN + 0x1230).to_bytes(8, "little")  # a pointer into the module
        page[16:24] = (0x123456789).to_bytes(8, "little")  # a heap pointer stays
        head = {"x": [hex(pcode_emu.RECOMP_MAIN + 0x40)] + ["0x0"] * 30, "q": ["0x0"] * 32,
                "sp": "0x1000", "stack": "0102", "pages": 2}
        raw = pcode_emu.SNAP_MAGIC + json.dumps(head).encode() + b"\n"
        raw += (pcode_emu.RECOMP_MAIN + 0x2000).to_bytes(8, "little") + bytes(page)  # a module page
        raw += (0x200000000).to_bytes(8, "little") + bytes(page)
        fd, path = tempfile.mkstemp(suffix=".snap")
        os.write(fd, zlib.compress(raw))
        os.close(fd)
        try:
            s = pcode_emu.load_snapshot(path, 0x100000)
        finally:
            os.unlink(path)
        B = pcode_emu.BASE
        self.assertEqual(s.x[0], B + 0x40)
        self.assertEqual(sorted(s.pages), [0x200000000 // pcode_emu.PAGE, (B + 0x2000) // pcode_emu.PAGE])
        p = s.pages[0x200000000 // pcode_emu.PAGE]
        self.assertEqual(int.from_bytes(p[8:16], "little"), B + 0x1230)
        self.assertEqual(int.from_bytes(p[16:24], "little"), 0x123456789)
        self.assertEqual(s.stack, b"\x01\x02")

    def test_calls_beside_the_snapshot(self):
        import json
        import os
        import tempfile
        from types import SimpleNamespace
        R, B = pcode_emu.RECOMP_MAIN, pcode_emu.BASE
        head = {"x": ["0x0"] * 31, "q": ["0x0"] * 32, "sp": "0x7fff0000", "stack": "", "pages": 0}
        vtable = (R + 0x5000).to_bytes(8, "little").hex()
        calls = [{"target": hex(R + 0x100), "x": ["0x5", hex(R + 0x40)], "q": ["0x1"] * 4,
                  "frame": [[-0x34, "0700000000000000"]], "mem": [["0x200000010", vtable]]},
                 {"target": hex(R + 0x200), "x": ["0x0", "0x0"], "q": ["0x0"] * 4, "frame": [], "mem": []}]
        d = tempfile.mkdtemp()
        snap = os.path.join(d, "fn_7100000000.snap")
        with open(snap, "wb") as f:
            f.write(pcode_emu.SNAP_MAGIC + json.dumps(head).encode() + b"\n")
        with open(snap[:-5] + ".calls", "wb") as f:  # (the second line cut short: the game closed)
            f.write(pcode_emu.CALLS_MAGIC + b"\n".join(json.dumps(c).encode() for c in calls)[:-10])
        try:
            s = pcode_emu.load_snapshot(snap, 0x100000)
        finally:
            for n in os.listdir(d):
                os.unlink(os.path.join(d, n))
            os.rmdir(d)
        self.assertEqual(len(s.calls), 1)
        c = s.calls[0]
        self.assertEqual((c.target, c.x), (B + 0x100, [5, B + 0x40]))
        self.assertEqual(c.frame, [(-0x34, bytes([7]) + bytes(7))])
        self.assertEqual(c.mem, [(0x200000010, (B + 0x5000).to_bytes(8, "little"))])
        # Replayed in order while the targets agree; a call elsewhere ends it, a modelled one waits
        m = SimpleNamespace(snap=s, replay_i=0, replay_end=None, calls=0, canonical=lambda a: a)
        rec = pcode_emu.Machine.recorded
        self.assertIsNone(rec(m, B + 0x900, ("import", "memcpy"), True))
        self.assertIsNone(m.replay_end)
        self.assertIs(rec(m, B + 0x100, B + 0x100, False), c)
        self.assertIsNone(rec(m, B + 0x100, B + 0x100, False))
        m.replay_i = 0
        self.assertIsNone(rec(m, B + 0x300, B + 0x300, False))
        self.assertIn("the real run's", m.replay_end)

    def test_a_port_core_snapshot(self):
        # port_link --capture: registers at our addresses (nothing translated) and the writable memory in
        # a core file beside the header, each region at its offset; a hole reads as zero, an address in
        # no region is not captured
        import json
        import os
        import tempfile
        P, B = pcode_emu.PAGE, pcode_emu.BASE
        d = tempfile.mkdtemp()
        heap, image = 0x7F0000000000, B + 0x80000
        core = bytearray(3 * P)  # image: one page (zero); heap: two pages, the second with data
        core[2 * P + 8:2 * P + 16] = (B + 0x1230).to_bytes(8, "little")
        with open(os.path.join(d, "fn_7100000000.core"), "wb") as f:
            f.write(core)
        head = {"format": "port-core", "core": "fn_7100000000.core", "x": [hex(heap + P)] + ["0"] * 30,
                "q": ["0"] * 32, "sp": "7ffd0000", "stack": "", "pages": 0,
                "regions": [[hex(image), hex(image + P), "0"], [hex(heap), hex(heap + 2 * P), hex(P)]]}
        snap = os.path.join(d, "fn_7100000000.snap")
        with open(snap, "wb") as f:
            f.write(pcode_emu.SNAP_MAGIC + json.dumps(head).encode() + b"\n")
        try:
            s = pcode_emu.load_snapshot(snap, 0x100000)
            self.assertEqual(s.x[0], heap + P)
            self.assertIn(image // P, s.pages)
            self.assertEqual(s.pages[image // P], bytes(P))
            self.assertEqual(int.from_bytes(s.pages[heap // P + 1][8:16], "little"), B + 0x1230)
            self.assertNotIn(heap // P + 2, s.pages)
            s.pages._map.close()
            s.pages._file.close()
        finally:
            pcode_emu._snapshots.pop(snap, None)
            for n in os.listdir(d):
                os.unlink(os.path.join(d, n))
            os.rmdir(d)


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class AbiGarbage(unittest.TestCase):
    def test_result_in_the_class_the_function_did_not_read(self):
        # x0 left by a call whose s0 the function read (a float callee): garbage, whatever it holds
        m = SimpleNamespace(res_read={100}, res_written=set())
        self.assertTrue(pcode_emu.abi_garbage(m, 0))
        self.assertFalse(pcode_emu.abi_garbage(m, 100))
        # read in both classes, written since, or no call made: compared
        self.assertFalse(pcode_emu.abi_garbage(SimpleNamespace(res_read={0, 100}, res_written=set()), 0))
        self.assertFalse(pcode_emu.abi_garbage(SimpleNamespace(res_read={100}, res_written={0}), 0))
        self.assertFalse(pcode_emu.abi_garbage(SimpleNamespace(res_read=None, res_written=set()), 0))
        # after a call through x8 (a result in memory), either register unless read or written since
        sret = SimpleNamespace(res_read=set(), res_written={100}, res_sret=True)
        self.assertTrue(pcode_emu.abi_garbage(sret, 0))
        self.assertFalse(pcode_emu.abi_garbage(sret, 100))
        self.assertFalse(pcode_emu.abi_garbage(SimpleNamespace(res_read=set(), res_written=set()), 0))


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class Constants(unittest.TestCase):
    """A constant varnode reads masked to its size. Ghidra's pickle carries an 8-byte constant as a signed Java long
    (all ones arrives as -1); 64-bit `bfxil #0` builds its mask as INT_RIGHT of that constant."""

    def read(self, vn):
        return pcode_emu.Machine.read(None, vn), pcode_emu.Machine.read_quiet(None, vn)

    def test_masked_to_size(self):
        self.assertEqual(self.read((0, -1, 8)), (2**64 - 1,) * 2)
        self.assertEqual(self.read((0, -96, 8)), (2**64 - 96,) * 2)
        self.assertEqual(self.read((0, -1, 4)), (2**32 - 1,) * 2)
        self.assertEqual(self.read((0, 0x55, 1)), (0x55,) * 2)
        self.assertEqual(self.read((0, 0x1ff, 1)), (0xff,) * 2)

    def test_bfxil_mask(self):
        # bfxil x, x, #0, #3: mask = all ones >> (64 - 3)
        ones = pcode_emu.Machine.read(None, (0, -1, 8))
        self.assertEqual(pcode_emu.INT_BINARY["INT_RIGHT"](ones, 64 - 3, 64), 0b111)
