import unittest

from tools.export_ragdoll import SOURCE, Packfile, bone_name, export, to_godot


class ExportRagdollTest(unittest.TestCase):
    def test_axes_and_names(self) -> None:
        self.assertEqual(to_godot((1.0, 2.0, 3.0)), [1.0, 3.0, -2.0])
        self.assertEqual(bone_name("Ragdoll_Bip L Wrist"), "Bip L ForeTwist")
        self.assertEqual(bone_name("Ragdoll_Bip R Ankle"), "Bip R CalfTwist")
        self.assertEqual(bone_name("Ragdoll_Bip Spine1"), "Bip Spine1")

    def test_rejects_other_files(self) -> None:
        with self.assertRaisesRegex(ValueError, "not a Havok packfile: magic 00010203"):
            Packfile(bytes(range(64)))

    @unittest.skipUnless(SOURCE.exists(), "extracted game files not present")
    def test_original_ragdoll(self) -> None:
        bodies = {body["bone"]: body for body in export()}
        self.assertEqual(len(bodies), 27)
        self.assertEqual(list(bodies)[:2], ["Bip", "Bip Pelvis"])  # parents first
        thigh = bodies["Bip L Thigh"]
        self.assertEqual((thigh["parent"], thigh["mass"], len(thigh["capsules"])), ("Bip Pelvis", 10.0, 3))
        self.assertAlmostEqual(thigh["capsules"][0][6], 0.0922, places=3)
        knee = bodies["Bip L Calf"]["joint"]
        self.assertEqual((knee["kind"], knee["min"], knee["max"]), ("hinge", -1.1868, 1.3963))
        self.assertAlmostEqual(knee["pivot_in_parent"][0], 0.4087, places=3)  # thigh length
        self.assertEqual([round(v) for v in knee["frame_in_child"][0]], [0, 1, 0])  # hinge axis: bone Y
        hand = bodies["Bip L Hand"]["joint"]
        self.assertEqual((hand["twist"], hand["cone"]), ([0.0, 0.0], 0.7854))
        self.assertTrue(all(value > 0.0 for body in bodies.values() for value in body["inertia"]))
        self.assertEqual(len(bodies["Bip Head"]["capsules"]), 11)
        hand_body = bodies["Bip L Hand"]  # the running game's tensor, not the file's
        self.assertAlmostEqual(hand_body["inertia"][0] / hand_body["file_inertia"][0], 10.0, places=1)
        self.assertEqual(bodies["Bip L ForeTwist"]["inertia"], [0.156196, 0.156196, 0.156196])
        self.assertTrue(all(b["inertia"][i] > 1.9 * b["file_inertia"][i] for b in bodies.values() for i in range(3)))
        self.assertEqual({body["friction"] for body in bodies.values()}, {0.3})
        self.assertEqual({bone for bone, body in bodies.items() if body["restitution"] > 0.0}, {"Bip Spine2"})
        self.assertEqual(bodies["Bip Spine2"]["restitution"], 0.8)


if __name__ == "__main__":
    unittest.main()
