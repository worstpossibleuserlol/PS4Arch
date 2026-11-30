#ifndef PS4ARCH_C_H
#define PS4ARCH_C_H

#include <stdint.h>

#if defined(_WIN32)
    #if defined(PS4ARCH_SDK_BUILD)
        #define PS4ARCH_API __declspec(dllexport)
    #else
        #define PS4ARCH_API __declspec(dllimport)
    #endif
#elif defined(__GNUC__) || defined(__clang__)
    #define PS4ARCH_API __attribute__((visibility("default")))
#else
    #define PS4ARCH_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define PS4ARCH_SDK_TEXT_CAPACITY 384
#define PS4ARCH_SDK_MODEL_CAPACITY 64

typedef enum ps4arch_sdk_error {
    PS4ARCH_SDK_OK = 0,
    PS4ARCH_SDK_ERROR_INVALID_ARGUMENT = -1,
    PS4ARCH_SDK_ERROR_INTERNAL = -2
} ps4arch_sdk_error;

/* Numeric values intentionally match ps4arch::CompatibilityStatus. */
typedef enum ps4arch_compatibility_status {
    PS4ARCH_COMPAT_CONFIRMED = 0,
    PS4ARCH_COMPAT_PARTIAL = 1,
    PS4ARCH_COMPAT_UNTESTED = 2,
    PS4ARCH_COMPAT_UNKNOWN = 3,
    PS4ARCH_COMPAT_INCOMPATIBLE = 4
} ps4arch_compatibility_status;

/* Numeric values intentionally match ps4arch::Southbridge. */
typedef enum ps4arch_southbridge {
    PS4ARCH_SOUTHBRIDGE_UNKNOWN = 0,
    PS4ARCH_SOUTHBRIDGE_AEOLIA = 1,
    PS4ARCH_SOUTHBRIDGE_BELIZE = 2,
    PS4ARCH_SOUTHBRIDGE_BAIKAL = 3
} ps4arch_southbridge;

typedef struct ps4arch_compatibility_result {
    int32_t status;
    int32_t safe_to_launch;
    char headline[PS4ARCH_SDK_TEXT_CAPACITY];
} ps4arch_compatibility_result;

typedef struct ps4arch_model_identification {
    int32_t inferred_southbridge;
    int32_t family_mapping_available;
    char normalized_model[PS4ARCH_SDK_MODEL_CAPACITY];
    char explanation[PS4ARCH_SDK_TEXT_CAPACITY];
} ps4arch_model_identification;

/*
 * Query the existing read-only compatibility engine.
 *
 * Returns PS4ARCH_SDK_OK on success. A successful call may still report
 * UNTESTED, UNKNOWN, or INCOMPATIBLE; safe_to_launch remains false unless
 * the exact compatibility engine has confirmed the supplied profile.
 */
PS4ARCH_API int32_t ps4arch_query_compatibility(
    const char *model,
    const char *firmware,
    const char *southbridge,
    ps4arch_compatibility_result *out_result
);

/* Return the conservative model-family hint; this is not live hardware probing. */
PS4ARCH_API int32_t ps4arch_identify_model(
    const char *model,
    ps4arch_model_identification *out_result
);

/* Returns a static, library-owned version string. Do not free it. */
PS4ARCH_API const char *ps4arch_sdk_version(void);

#ifdef __cplusplus
}
#endif

#endif
