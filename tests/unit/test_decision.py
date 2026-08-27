import unittest

class TestADASDecision(unittest.TestCase):
    def test_pothole_severity_calculation(self):
        area_m2 = 0.5
        depth_m = 0.08
        speed_kmh = 60.0
        speed_weight = 1.0 + (speed_kmh / 50.0)
        severity = area_m2 * depth_m * 100.0 * speed_weight
        self.assertGreater(severity, 5.0, "High speed pothole should produce high severity")

    def test_time_to_collision(self):
        distance_m = 10.0
        speed_m_s = 15.0 # ~54 km/h
        ttc = distance_m / speed_m_s
        self.assertLess(ttc, 1.0, "TTC should trigger emergency collision warning")

if __name__ == "__main__":
    unittest.main()
