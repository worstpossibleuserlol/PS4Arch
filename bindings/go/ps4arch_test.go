package ps4arch

import "testing"

func TestUntestedProfileIsNotLaunchable(t *testing.T) {
	result, err := QueryCompatibility("CUH-1000A", "14.00", "aeolia")
	if err != nil {
		t.Fatal(err)
	}
	if result.Status != Untested {
		t.Fatalf("expected Untested, got %v", result.Status)
	}
	if result.SafeToLaunch {
		t.Fatal("untested hardware must not be launchable")
	}
	if result.Headline == "" {
		t.Fatal("expected a compatibility headline")
	}
}

func TestModelIdentificationIsOnlyAHint(t *testing.T) {
	result, err := IdentifyModel("CUH-1000A")
	if err != nil {
		t.Fatal(err)
	}
	if result.NormalizedModel != "CUH-1000A" {
		t.Fatalf("unexpected normalized model: %s", result.NormalizedModel)
	}
	if !result.FamilyMappingAvailable || result.InferredSouthbridge != 1 {
		t.Fatal("expected the conservative Aeolia family hint")
	}
}
