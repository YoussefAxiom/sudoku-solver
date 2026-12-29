import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(tempfile.mkdtemp()) / "program"


def build():
    """Compile main.cpp once with the warnings the project claims to keep clean."""
    return subprocess.run(
        ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2", "-o", str(BINARY), str(ROOT / "main.cpp")],
        capture_output=True, text=True,
    )


def run(stdin_text: str):
    return subprocess.run([str(BINARY)], input=stdin_text, capture_output=True, text=True, cwd=ROOT, timeout=30)


class ProgramTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        result = build()
        if result.returncode != 0:
            raise AssertionError(f"build failed:\n{result.stderr}")

    PUZZLE = "530070000\n600195000\n098000060\n800060003\n400803001\n700020006\n060000280\n000419005\n000080079\n"

    def test_it_builds_without_warnings(self):
        self.assertTrue(BINARY.exists())

    def test_a_known_puzzle_is_solved_and_verified(self):
        result = run(self.PUZZLE)
        self.assertEqual(result.returncode, 0)
        self.assertIn("Solution (", result.stdout)
        self.assertNotIn("No solution exists", result.stdout)

    def test_a_puzzle_that_breaks_the_rules_is_rejected_before_searching(self):
        result = run("112345678\n" + ("000000000\n" * 8))
        self.assertEqual(result.returncode, 1)
        self.assertIn("already breaks the Sudoku rules", result.stdout)
        self.assertNotIn("Solution (", result.stdout)

    def test_a_row_of_the_wrong_length_is_rejected(self):
        result = run("123\n" + ("000000000\n" * 8))
        self.assertNotEqual(result.returncode, 0)


if __name__ == "__main__":
    unittest.main()
