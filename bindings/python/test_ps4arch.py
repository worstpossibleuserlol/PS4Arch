import unittest

from ps4arch import CompatibilityStatus, PS4ArchSdk


class PS4ArchBindingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.sdk = PS4ArchSdk()

    def test_untested_console_is_not_launchable(self):
        result = self.sdk.query_compatibility("CUH-1000A", "14.00", "aeolia")
        self.assertEqual(result.status, CompatibilityStatus.UNTESTED)
        self.assertFalse(result.safe_to_launch)
        self.assertTrue(result.headline)

    def test_model_family_hint_is_explicit(self):
        result = self.sdk.identify_model("cuh 1000a")
        self.assertEqual(result.normalized_model, "CUH-1000A")
        self.assertTrue(result.family_mapping_available)
        self.assertEqual(result.inferred_southbridge, 1)

    def test_unknown_profile_stays_unknown(self):
        result = self.sdk.query_compatibility("", "", "")
        self.assertEqual(result.status, CompatibilityStatus.UNKNOWN)
        self.assertFalse(result.safe_to_launch)


if __name__ == "__main__":
    unittest.main()
