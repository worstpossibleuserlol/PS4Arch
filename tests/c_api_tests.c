#include "ps4arch/ps4arch_c.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    ps4arch_compatibility_result compatibility;
    ps4arch_model_identification identification;

    assert(ps4arch_sdk_version() != NULL);
    assert(strcmp(ps4arch_sdk_version(), "0.2.0") == 0);

    assert(ps4arch_query_compatibility(
        "CUH-1000A", "14.00", "aeolia", &compatibility) == PS4ARCH_SDK_OK);
    assert(compatibility.status == PS4ARCH_COMPAT_UNTESTED);
    assert(compatibility.safe_to_launch == 0);
    assert(compatibility.headline[0] != '\0');

    assert(ps4arch_identify_model("CUH-1000A", &identification) == PS4ARCH_SDK_OK);
    assert(identification.inferred_southbridge == PS4ARCH_SOUTHBRIDGE_AEOLIA);
    assert(identification.family_mapping_available == 1);
    assert(strcmp(identification.normalized_model, "CUH-1000A") == 0);

    assert(ps4arch_query_compatibility(
        NULL, "14.00", "aeolia", &compatibility) ==
        PS4ARCH_SDK_ERROR_INVALID_ARGUMENT);
    assert(ps4arch_identify_model(NULL, &identification) ==
        PS4ARCH_SDK_ERROR_INVALID_ARGUMENT);

    puts("All PS4Arch C API tests passed.");
    return 0;
}
