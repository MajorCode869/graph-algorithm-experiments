"""Run the real C++ programs with small, independently worked-out graphs."""
from pathlib import Path
import subprocess
import unittest

ROOT = Path(__file__).resolve().parents[1]
PROGRAMS = {
    8: "experiment_08_bfs_dfs",
    9: "experiment_09_prims",
    10: "experiment_10_kruskals",
    11: "experiment_11_euler",
    12: "experiment_12_bellman_ford",
    13: "experiment_13_floyd_warshall",
}


def run(number, data):
    return subprocess.run(
        [str(ROOT / "build" / PROGRAMS[number])],
        input=data, text=True, capture_output=True, timeout=5,
    )


def normalize(text):
    return "\n".join(line.rstrip() for line in text.strip().splitlines())


class ExperimentsTest(unittest.TestCase):
    def output(self, number, data):
        result = run(number, data)
        self.assertEqual(result.returncode, 0, result.stderr)
        return normalize(result.stdout)

    def test_handout_examples(self):
        for number in PROGRAMS:
            with self.subTest(experiment=number):
                base = ROOT / "examples" / f"experiment_{number:02}"
                actual = self.output(number, base.with_suffix(".in").read_text())
                self.assertEqual(actual, normalize(base.with_suffix(".out").read_text()))

    def test_directed_traversal_does_not_reverse_edges(self):
        output = self.output(8, "3 2\n1\n0 1\n1 2\n2\n")
        self.assertIn("BFS Traversal:\n2\nDFS Traversal:\n2", output)

    def test_traversal_cycle_and_unreachable_vertex(self):
        output = self.output(8, "4 3\n0\n0 1\n1 2\n2 0\n0\n")
        self.assertIn("BFS Traversal:\n0 1 2\nDFS Traversal:\n0 1 2", output)

    def test_prim_disconnected(self):
        self.assertIn("disconnected", self.output(9, "2\n0 INF\nINF 0\n0\n"))

    def test_kruskal_disconnected(self):
        self.assertIn("disconnected", self.output(10, "3 1\n0 1 2\n"))

    def test_mst_zero_and_negative_weights(self):
        prim = "3\n0 0 4\n0 0 -2\n4 -2 0\n2\n"
        kruskal = "3 3\n0 1 0\n1 2 -2\n0 2 4\n"
        for number, data in [(9, prim), (10, kruskal)]:
            with self.subTest(experiment=number):
                self.assertIn("Total MST Cost = -2", self.output(number, data))

    def test_kruskal_rejects_cycle_before_tree_is_finished(self):
        data = "4 5\n0 1 1\n1 2 2\n0 2 3\n2 3 4\n0 3 9\n"
        output = self.output(10, data)
        self.assertIn("Total MST Cost = 7", output)
        self.assertNotIn("0 - 2", output)

    def test_single_vertex_mst(self):
        for number, data in [(9, "1\n0\n0\n"), (10, "1 0\n")]:
            self.assertIn("Total MST Cost = 0", self.output(number, data))

    def test_euler_open_path(self):
        self.assertIn("path exists, but Euler circuit does not", self.output(11, "4 3\n0 1\n1 2\n2 3\n"))

    def test_euler_four_odd_vertices(self):
        self.assertIn("Neither", self.output(11, "4 3\n0 1\n0 2\n0 3\n"))

    def test_euler_disconnected_even_components(self):
        data = "6 6\n0 1\n1 2\n2 0\n3 4\n4 5\n5 3\n"
        self.assertIn("Neither", self.output(11, data))

    def test_euler_ignores_isolated_vertices(self):
        self.assertIn("Euler circuit exists", self.output(11, "4 3\n1 2\n2 3\n3 1\n"))

    def test_euler_empty_trail(self):
        self.assertIn("Euler circuit exists\nEuler path exists", self.output(11, "3 0\n"))

    def test_bellman_reachable_negative_cycle(self):
        output = self.output(12, "3 3\n0 1 1\n1 2 -2\n2 1 -2\n0\n")
        self.assertEqual(output, "Negative-weight cycle reachable from source.")

    def test_bellman_unreachable_negative_cycle(self):
        output = self.output(12, "4 3\n0 1 5\n2 3 -2\n3 2 -2\n0\n")
        self.assertIn("2  INF (Unreachable)  -1", output)
        self.assertIn("No negative-weight cycle", output)

    def test_bellman_negative_self_loop(self):
        self.assertEqual(self.output(12, "1 1\n0 0 -1\n0\n"),
                         "Negative-weight cycle reachable from source.")

    def test_floyd_negative_cycle(self):
        output = self.output(13, "2\n0 -2\n1 0\n")
        self.assertTrue(output.startswith("Negative-weight cycle exists."))
        self.assertNotIn("Distance Matrix:", output)

    def test_floyd_negative_cycle_in_separate_component(self):
        self.assertTrue(self.output(13, "3\n0 INF INF\nINF 0 -2\nINF 1 0\n").startswith("Negative-weight cycle exists."))

    def test_floyd_999_input_and_larger_path_cost(self):
        output = self.output(13, "3\n0 600 999\n999 0 600\n999 999 0\n")
        self.assertIn("0 600 1200", output)

    def test_floyd_zero_cost_edge(self):
        self.assertIn("0 0 2", self.output(13, "3\n0 0 8\nINF 0 2\nINF INF 0\n"))

    def test_invalid_inputs(self):
        cases = [
            (8, "0 0 0\n"), (8, "2 1 0\n0 2\n0\n"),
            (9, "2\n0 1\n2 0\n0\n"), (9, "1\nBAD\n0\n"),
            (10, "2 1\n0 3 2\n"), (11, "2 1\n0 0\n"),
            (11, "3 2\n0 1\n1 0\n"), (12, "1 0\n1\n"),
            (13, "1\n5\n"), (13, "1\n"),
        ]
        for number, data in cases:
            with self.subTest(experiment=number, data=data):
                result = run(number, data)
                self.assertEqual(result.returncode, 1)
                self.assertTrue(result.stderr)


if __name__ == "__main__":
    unittest.main(verbosity=2)
