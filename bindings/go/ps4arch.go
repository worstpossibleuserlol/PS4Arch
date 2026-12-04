package ps4arch

/*
#cgo CFLAGS: -I${SRCDIR}/../../core/include
#cgo LDFLAGS: -L${SRCDIR}/../../build/core -lps4arch_sdk
#include <stdlib.h>
#include "ps4arch/ps4arch_c.h"
*/
import "C"

import (
	"fmt"
	"unsafe"
)

type CompatibilityStatus int32

const (
	Confirmed CompatibilityStatus = iota
	Partial
	Untested
	Unknown
	Incompatible
)

type CompatibilityResult struct {
	Status       CompatibilityStatus
	SafeToLaunch bool
	Headline     string
}

type ModelIdentification struct {
	InferredSouthbridge    int32
	FamilyMappingAvailable bool
	NormalizedModel        string
	Explanation            string
}

func cString(value string) (*C.char, error) {
	if containsNul(value) {
		return nil, fmt.Errorf("input contains a NUL byte")
	}
	return C.CString(value), nil
}

func containsNul(value string) bool {
	for _, ch := range value {
		if ch == 0 {
			return true
		}
	}
	return false
}

// QueryCompatibility calls the read-only native compatibility evaluator.
func QueryCompatibility(model, firmware, southbridge string) (CompatibilityResult, error) {
	cModel, err := cString(model)
	if err != nil {
		return CompatibilityResult{}, err
	}
	defer C.free(unsafe.Pointer(cModel))

	cFirmware, err := cString(firmware)
	if err != nil {
		return CompatibilityResult{}, err
	}
	defer C.free(unsafe.Pointer(cFirmware))

	cSouthbridge, err := cString(southbridge)
	if err != nil {
		return CompatibilityResult{}, err
	}
	defer C.free(unsafe.Pointer(cSouthbridge))

	var native C.ps4arch_compatibility_result
	code := C.ps4arch_query_compatibility(cModel, cFirmware, cSouthbridge, &native)
	if code != C.PS4ARCH_SDK_OK {
		return CompatibilityResult{}, fmt.Errorf("PS4Arch SDK query failed with code %d", int32(code))
	}
	if native.status < C.PS4ARCH_COMPAT_CONFIRMED ||
		native.status > C.PS4ARCH_COMPAT_INCOMPATIBLE {
		return CompatibilityResult{}, fmt.Errorf("PS4Arch SDK returned unknown status %d", int32(native.status))
	}

	return CompatibilityResult{
		Status:       CompatibilityStatus(native.status),
		SafeToLaunch: native.safe_to_launch != 0,
		Headline:     C.GoString(&native.headline[0]),
	}, nil
}

// IdentifyModel returns a conservative model-family reference hint, not a live probe.
func IdentifyModel(model string) (ModelIdentification, error) {
	cModel, err := cString(model)
	if err != nil {
		return ModelIdentification{}, err
	}
	defer C.free(unsafe.Pointer(cModel))

	var native C.ps4arch_model_identification
	code := C.ps4arch_identify_model(cModel, &native)
	if code != C.PS4ARCH_SDK_OK {
		return ModelIdentification{}, fmt.Errorf("PS4Arch SDK model lookup failed with code %d", int32(code))
	}

	return ModelIdentification{
		InferredSouthbridge:    int32(native.inferred_southbridge),
		FamilyMappingAvailable: native.family_mapping_available != 0,
		NormalizedModel:        C.GoString(&native.normalized_model[0]),
		Explanation:            C.GoString(&native.explanation[0]),
	}, nil
}
