#include "ps4arch/model_catalog.hpp"

#include <algorithm>
#include <cctype>

namespace ps4arch {
namespace {

std::string normalize_model(const std::string& input) {
    std::string result;
    for (const unsigned char ch : input) {
        if (std::isalnum(ch)) {
            result.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    if (result.rfind("CUH", 0) == 0 && result.size() > 3) {
        result.insert(3, "-");
    }
    return result;
}

bool starts_with(const std::string& value, const std::string& prefix) {
    return value.size() >= prefix.size() &&
           value.compare(0, prefix.size(), prefix) == 0;
}

} // namespace

ModelIdentification identify_model(const std::string& model) {
    ModelIdentification result;
    result.normalized_model = normalize_model(model);

    if (starts_with(result.normalized_model, "CUH-10") ||
        starts_with(result.normalized_model, "CUH-11")) {
        result.inferred_southbridge = Southbridge::Aeolia;
        result.family_mapping_available = true;
        result.explanation =
            "The CUH-10xx/CUH-11xx family is documented as Aeolia in the reviewed "
            "PS4 Linux references. This family mapping is not proof that a specific "
            "kernel or firmware combination boots.";
        return result;
    }

    result.explanation =
        "No conservative southbridge mapping is stored for this model. "
        "Do not guess from the model number; obtain a reliable hardware identification.";
    return result;
}

} // namespace ps4arch
