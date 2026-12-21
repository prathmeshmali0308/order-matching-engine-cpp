"""Run from the repository root with Python 3.8+ and g++ on PATH.

    python3 tests/test_cli.py
"""

import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class ConsoleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.build.cleanup)
        cls.engine = Path(cls.build.name) / "engine"
        sources = sorted((ROOT / "src").glob("*.cpp"))
        subprocess.run(["g++", "-std=c++17", *sources, "-o", cls.engine], check=True)

    def console(self, commands):
        return subprocess.run(
            [self.engine], input=commands, text=True, stdout=subprocess.PIPE,
            check=True, timeout=2,
        ).stdout

    def test_equal_prices_preserve_fifo_after_partial_fill(self):
        for side, other, label in ((1, 2, "Buyer : "), (2, 1, "Seller: ")):
            with self.subTest(side=side):
                orders = " ".join(f"{side} {i} 100 2" for i in range(11, 15))
                out = self.console(f"{orders} {other} 20 100 1 {other} 21 100 7 3 5")
                ids = [line[len(label):] for line in out.splitlines() if line.startswith(label)]
                self.assertEqual(ids, ["11", "11", "12", "13", "14"])
                self.assertIn("No Buy Orders", out)
                self.assertIn("No Sell Orders", out)

    def test_uncrossed_orders_remain_open(self):
        out = self.console("1 10 99 3 2 20 100 3 3 5")
        self.assertNotIn("TRADE EXECUTED", out)
        self.assertEqual(out.count("Remaining: 3"), 2)

    def test_eof_at_menu_or_during_order(self):
        for commands in ("", "1", "2 101", "1 101 510", "invalid"):
            with self.subTest(commands=commands):
                self.assertNotIn("TRADE EXECUTED", self.console(commands))

    def test_nonpositive_orders_leave_book_empty(self):
        for side in (1, 2):
            for price, quantity in ((0, 1), (-1, 1), (1, 0), (1, -1)):
                with self.subTest(side=side, price=price, quantity=quantity):
                    output = self.console(f"{side} 101 {price} {quantity} 3 5")
                    self.assertIn("Order rejected", output)
                    self.assertIn("No Buy Orders", output)
                    self.assertIn("No Sell Orders", output)

    def test_buy_fills_cheapest_sell_first_across_price_levels(self):
        # Submit the higher ask first. The buy reaches it only after filling the lower ask.
        output = self.console("2 201 105 4  2 202 100 2  1 101 105 5  3 5")
        first = "Buyer : 101\nSeller: 202\nPrice : 100\nQty   : 2"
        second = "Buyer : 101\nSeller: 201\nPrice : 105\nQty   : 3"
        self.assertEqual(output.count("TRADE EXECUTED"), 2)
        self.assertIn(first, output)
        self.assertIn(second, output)
        self.assertLess(output.index(first), output.index(second))
        self.assertIn("No Buy Orders", output)
        self.assertIn("Best SELL", output)
        self.assertIn("Remaining: 1", output)

    def test_retry_bad_fields_and_complete_partial_fill(self):
        # Retry the menu, user ID, overflowing price and fractional quantity.
        output = self.console("x 2 201 505 3 1 bad 101 1e999 510 2.5 5 3 5")
        self.assertEqual(output.count("Invalid number"), 4)
        self.assertEqual(output.count("TRADE EXECUTED"), 1)
        self.assertIn("Buyer : 101\nSeller: 201\nPrice : 505\nQty   : 3", output)
        self.assertIn("Remaining: 2", output)
        self.assertIn("No Sell Orders", output)
        self.assertIn("Exiting", output)


if __name__ == "__main__":
    unittest.main()
