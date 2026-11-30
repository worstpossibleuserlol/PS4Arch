import koffi from "koffi";

export enum CompatibilityStatus {
  Confirmed = 0,
  Partial = 1,
  Untested = 2,
  Unknown = 3,
  Incompatible = 4
}

export interface CompatibilityResult {
  status: CompatibilityStatus;
  safeToLaunch: boolean;
  headline: string;
}

interface NativeCompatibilityResult {
  status: number;
  safe_to_launch: number;
  headline: string;
}

const libraryPath = process.env.PS4ARCH_SDK_LIBRARY;
if (!libraryPath) {
  throw new Error("Set PS4ARCH_SDK_LIBRARY to the built PS4Arch SDK library path");
}

const nativeResultType = koffi.struct("ps4arch_compatibility_result", {
  status: "int32_t",
  safe_to_launch: "int32_t",
  headline: koffi.array("char", 384, "String")
});

const library = koffi.load(libraryPath);
const queryNative = library.func(
  "int32_t ps4arch_query_compatibility(" +
  "const char *model, const char *firmware, const char *southbridge, " +
  "_Out_ ps4arch_compatibility_result *out_result)"
);

export function queryCompatibility(
  model: string,
  firmware: string,
  southbridge: string
): CompatibilityResult {
  if ([model, firmware, southbridge].some((value) => value.includes("\0"))) {
    throw new TypeError("PS4Arch SDK inputs cannot contain NUL characters");
  }

  const native: NativeCompatibilityResult = {
    status: CompatibilityStatus.Unknown,
    safe_to_launch: 0,
    headline: ""
  };

  const code = queryNative(model, firmware, southbridge, native) as number;
  if (code !== 0) {
    throw new Error(`PS4Arch SDK query failed with error code ${code}`);
  }

  if (!Object.values(CompatibilityStatus).includes(native.status)) {
    throw new Error(`PS4Arch SDK returned unknown status ${native.status}`);
  }

  return {
    status: native.status as CompatibilityStatus,
    safeToLaunch: native.safe_to_launch !== 0,
    headline: native.headline
  };
}

// Keep this reference alive and make the expected native layout explicit.
void nativeResultType;
