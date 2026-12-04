//! Safe Rust wrapper around the PS4Arch C ABI.

use std::ffi::{CStr, CString, NulError};
use std::os::raw::c_char;

const TEXT_CAPACITY: usize = 384;

#[repr(i32)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum CompatibilityStatus {
    Confirmed = 0,
    Partial = 1,
    Untested = 2,
    Unknown = 3,
    Incompatible = 4,
}

impl TryFrom<i32> for CompatibilityStatus {
    type Error = SdkError;

    fn try_from(value: i32) -> Result<Self, Self::Error> {
        match value {
            0 => Ok(Self::Confirmed),
            1 => Ok(Self::Partial),
            2 => Ok(Self::Untested),
            3 => Ok(Self::Unknown),
            4 => Ok(Self::Incompatible),
            other => Err(SdkError::UnknownStatus(other)),
        }
    }
}

#[repr(C)]
struct NativeCompatibilityResult {
    status: i32,
    safe_to_launch: i32,
    headline: [c_char; TEXT_CAPACITY],
}

#[repr(C)]
struct NativeModelIdentification {
    inferred_southbridge: i32,
    family_mapping_available: i32,
    normalized_model: [c_char; 64],
    explanation: [c_char; TEXT_CAPACITY],
}

unsafe extern "C" {
    fn ps4arch_query_compatibility(
        model: *const c_char,
        firmware: *const c_char,
        southbridge: *const c_char,
        out_result: *mut NativeCompatibilityResult,
    ) -> i32;

    fn ps4arch_identify_model(
        model: *const c_char,
        out_result: *mut NativeModelIdentification,
    ) -> i32;
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct CompatibilityResult {
    pub status: CompatibilityStatus,
    pub safe_to_launch: bool,
    pub headline: String,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ModelIdentification {
    pub inferred_southbridge: i32,
    pub family_mapping_available: bool,
    pub normalized_model: String,
    pub explanation: String,
}

#[derive(Debug)]
pub enum SdkError {
    InteriorNul(NulError),
    NativeError(i32),
    UnknownStatus(i32),
    InvalidUtf8,
}

impl std::fmt::Display for SdkError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::InteriorNul(error) => write!(f, "input contains a NUL byte: {error}"),
            Self::NativeError(code) => write!(f, "PS4Arch SDK returned error code {code}"),
            Self::UnknownStatus(value) => write!(f, "unknown compatibility status {value}"),
            Self::InvalidUtf8 => write!(f, "PS4Arch SDK returned invalid UTF-8"),
        }
    }
}

impl std::error::Error for SdkError {}

fn native_string(value: &[c_char]) -> Result<String, SdkError> {
    let bytes = unsafe { CStr::from_ptr(value.as_ptr()) };
    bytes.to_str().map(str::to_owned).map_err(|_| SdkError::InvalidUtf8)
}

pub fn query_compatibility(
    model: &str,
    firmware: &str,
    southbridge: &str,
) -> Result<CompatibilityResult, SdkError> {
    let model = CString::new(model).map_err(SdkError::InteriorNul)?;
    let firmware = CString::new(firmware).map_err(SdkError::InteriorNul)?;
    let southbridge = CString::new(southbridge).map_err(SdkError::InteriorNul)?;
    let mut native = std::mem::MaybeUninit::<NativeCompatibilityResult>::zeroed();

    let code = unsafe {
        ps4arch_query_compatibility(
            model.as_ptr(),
            firmware.as_ptr(),
            southbridge.as_ptr(),
            native.as_mut_ptr(),
        )
    };
    if code != 0 {
        return Err(SdkError::NativeError(code));
    }

    let native = unsafe { native.assume_init() };
    Ok(CompatibilityResult {
        status: CompatibilityStatus::try_from(native.status)?,
        safe_to_launch: native.safe_to_launch != 0,
        headline: native_string(&native.headline)?,
    })
}

pub fn identify_model(model: &str) -> Result<ModelIdentification, SdkError> {
    let model = CString::new(model).map_err(SdkError::InteriorNul)?;
    let mut native = std::mem::MaybeUninit::<NativeModelIdentification>::zeroed();

    let code = unsafe { ps4arch_identify_model(model.as_ptr(), native.as_mut_ptr()) };
    if code != 0 {
        return Err(SdkError::NativeError(code));
    }

    let native = unsafe { native.assume_init() };
    Ok(ModelIdentification {
        inferred_southbridge: native.inferred_southbridge,
        family_mapping_available: native.family_mapping_available != 0,
        normalized_model: native_string(&native.normalized_model)?,
        explanation: native_string(&native.explanation)?,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn untested_profile_stays_blocked() {
        let result = query_compatibility("CUH-1000A", "14.00", "aeolia").unwrap();
        assert_eq!(result.status, CompatibilityStatus::Untested);
        assert!(!result.safe_to_launch);
        assert!(!result.headline.is_empty());
    }

    #[test]
    fn model_family_is_only_a_hint() {
        let result = identify_model("CUH-1000A").unwrap();
        assert_eq!(result.normalized_model, "CUH-1000A");
        assert_eq!(result.inferred_southbridge, 1);
        assert!(result.family_mapping_available);
    }
}
