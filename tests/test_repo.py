import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OLD_MARK = "ig" + "nius"


class TestDKCircuit(unittest.TestCase):
    def test_gerbers_firmware_and_guide(self):
        self.assertTrue((ROOT / "docs" / "index.html").is_file())
        self.assertTrue((ROOT / "firmware" / "LineFollower_QTR8A_PID.ino").is_file())
        self.assertTrue((ROOT / "pcb" / "DK_Circuit_V2_Pro.pdsprj").is_file())
        self.assertGreaterEqual(len(list((ROOT / "gerbers").glob("*.GBR"))), 8)
        for p in [ROOT / "docs" / "index.html", ROOT / "firmware" / "LineFollower_QTR8A_PID.ino"]:
            self.assertNotIn(OLD_MARK, p.read_text("utf-8", "replace").lower())


if __name__ == "__main__":
    unittest.main()
