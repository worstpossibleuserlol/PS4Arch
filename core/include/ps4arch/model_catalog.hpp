#pragma once

#include "ps4arch/compatibility.hpp"

#include <string>

namespace ps4arch {

struct ModelIdentification {
    std::string normalized_model;
    Southbridge inferred_southbridge = Southbridge::Unknown;
    bool family_mapping_available = false;
    std::string explanation;
};

// This is a reference lookup, not low-level hardware probing. A detected PCI
// or southbridge identifier should take precedence over a family-level hint.
ModelIdentification identify_model(const std::string& model);

} // namespace ps4arch
