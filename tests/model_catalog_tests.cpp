#include "ps4arch/model_catalog.hpp"

#include <cassert>
#include <iostream>

int main() {
    using namespace ps4arch;

    const auto exact = identify_model("CUH-1000A");
    assert(exact.normalized_model == "CUH-1000A");
    assert(exact.inferred_southbridge == Southbridge::Aeolia);
    assert(exact.family_mapping_available);

    const auto normalized = identify_model("cuh 1000a");
    assert(normalized.normalized_model == "CUH-1000A");
    assert(normalized.inferred_southbridge == Southbridge::Aeolia);

    const auto unknown_family = identify_model("CUH-1215A");
    assert(unknown_family.inferred_southbridge == Southbridge::Unknown);
    assert(!unknown_family.family_mapping_available);

    const auto empty = identify_model("");
    assert(empty.inferred_southbridge == Southbridge::Unknown);

    std::cout << "All PS4Arch model catalog tests passed.\n";
    return 0;
}
