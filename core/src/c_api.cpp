#include "ps4arch/ps4arch_c.h"

#include "ps4arch/compatibility.hpp"
#include "ps4arch/model_catalog.hpp"

#include <cstdio>
#include <cstring>
#include <string>

namespace {

template <std::size_t N>
void copy_text(char (&destination)[N], const std::string& source) {
    std::snprintf(destination, N, "%s", source.c_str());
}

static_assert(
    static_cast<int>(ps4arch::CompatibilityStatus::Confirmed) == PS4ARCH_COMPAT_CONFIRMED,
    "C ABI compatibility status values must remain stable");
static_assert(
    static_cast<int>(ps4arch::CompatibilityStatus::Incompatible) == PS4ARCH_COMPAT_INCOMPATIBLE,
    "C ABI compatibility status values must remain stable");
static_assert(
    static_cast<int>(ps4arch::Southbridge::Baikal) == PS4ARCH_SOUTHBRIDGE_BAIKAL,
    "C ABI southbridge values must remain stable");

} // namespace

extern "C" {

int32_t ps4arch_query_compatibility(
    const char* model,
    const char* firmware,
    const char* southbridge,
    ps4arch_compatibility_result* out_result
) {
    if (model == nullptr || firmware == nullptr ||
        southbridge == nullptr || out_result == nullptr) {
        return PS4ARCH_SDK_ERROR_INVALID_ARGUMENT;
    }

    std::memset(out_result, 0, sizeof(*out_result));
    try {
        const ps4arch::ConsoleProfile profile{
            model,
            firmware,
            ps4arch::parse_southbridge(southbridge)
        };
        const auto report = ps4arch::evaluate_compatibility(profile);

        out_result->status = static_cast<int32_t>(report.status);
        out_result->safe_to_launch = report.safe_to_launch ? 1 : 0;
        copy_text(out_result->headline, report.headline);
        return PS4ARCH_SDK_OK;
    } catch (...) {
        std::memset(out_result, 0, sizeof(*out_result));
        return PS4ARCH_SDK_ERROR_INTERNAL;
    }
}

int32_t ps4arch_identify_model(
    const char* model,
    ps4arch_model_identification* out_result
) {
    if (model == nullptr || out_result == nullptr) {
        return PS4ARCH_SDK_ERROR_INVALID_ARGUMENT;
    }

    std::memset(out_result, 0, sizeof(*out_result));
    try {
        const auto identification = ps4arch::identify_model(model);
        out_result->inferred_southbridge =
            static_cast<int32_t>(identification.inferred_southbridge);
        out_result->family_mapping_available =
            identification.family_mapping_available ? 1 : 0;
        copy_text(out_result->normalized_model, identification.normalized_model);
        copy_text(out_result->explanation, identification.explanation);
        return PS4ARCH_SDK_OK;
    } catch (...) {
        std::memset(out_result, 0, sizeof(*out_result));
        return PS4ARCH_SDK_ERROR_INTERNAL;
    }
}

const char* ps4arch_sdk_version(void) {
    return "0.2.0";
}

} // extern "C"
