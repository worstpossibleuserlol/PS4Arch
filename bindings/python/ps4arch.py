"""Python ctypes binding for the PS4Arch host-side C ABI."""

from __future__ import annotations

import ctypes
import ctypes.util
import os
from dataclasses import dataclass
from enum import IntEnum
from pathlib import Path


class CompatibilityStatus(IntEnum):
    CONFIRMED = 0
    PARTIAL = 1
    UNTESTED = 2
    UNKNOWN = 3
    INCOMPATIBLE = 4


class _NativeCompatibilityResult(ctypes.Structure):
    _fields_ = [
        ("status", ctypes.c_int32),
        ("safe_to_launch", ctypes.c_int32),
        ("headline", ctypes.c_char * 384),
    ]


class _NativeModelIdentification(ctypes.Structure):
    _fields_ = [
        ("inferred_southbridge", ctypes.c_int32),
        ("family_mapping_available", ctypes.c_int32),
        ("normalized_model", ctypes.c_char * 64),
        ("explanation", ctypes.c_char * 384),
    ]


@dataclass(frozen=True)
class CompatibilityResult:
    status: CompatibilityStatus
    safe_to_launch: bool
    headline: str


@dataclass(frozen=True)
class ModelIdentification:
    inferred_southbridge: int
    family_mapping_available: bool
    normalized_model: str
    explanation: str


def _decode(value: bytes) -> str:
    return value.split(b"\0", 1)[0].decode("utf-8", errors="replace")


def _default_library_path() -> str:
    configured = os.environ.get("PS4ARCH_SDK_LIBRARY")
    if configured:
        return configured

    discovered = ctypes.util.find_library("ps4arch_sdk")
    if discovered:
        return discovered

    candidates = [
        Path(__file__).resolve().parents[2] / "build" / "core" / "libps4arch_sdk.so",
        Path(__file__).resolve().parents[2] / "build" / "core" / "libps4arch_sdk.dylib",
        Path(__file__).resolve().parents[2] / "build" / "core" / "ps4arch_sdk.dll",
    ]
    for candidate in candidates:
        if candidate.is_file():
            return str(candidate)

    raise FileNotFoundError(
        "PS4Arch SDK library not found; set PS4ARCH_SDK_LIBRARY to its full path"
    )


class PS4ArchSdk:
    def __init__(self, library_path: str | None = None) -> None:
        self._library = ctypes.CDLL(library_path or _default_library_path())
        self._library.ps4arch_query_compatibility.argtypes = [
            ctypes.c_char_p,
            ctypes.c_char_p,
            ctypes.c_char_p,
            ctypes.POINTER(_NativeCompatibilityResult),
        ]
        self._library.ps4arch_query_compatibility.restype = ctypes.c_int32
        self._library.ps4arch_identify_model.argtypes = [
            ctypes.c_char_p,
            ctypes.POINTER(_NativeModelIdentification),
        ]
        self._library.ps4arch_identify_model.restype = ctypes.c_int32

    @staticmethod
    def _encode(value: str, field_name: str) -> bytes:
        if not isinstance(value, str):
            raise TypeError(f"{field_name} must be a string")
        if "\0" in value:
            raise ValueError(f"{field_name} cannot contain a NUL character")
        return value.encode("utf-8")

    def query_compatibility(
        self, model: str, firmware: str, southbridge: str
    ) -> CompatibilityResult:
        native = _NativeCompatibilityResult()
        code = self._library.ps4arch_query_compatibility(
            self._encode(model, "model"),
            self._encode(firmware, "firmware"),
            self._encode(southbridge, "southbridge"),
            ctypes.byref(native),
        )
        if code != 0:
            raise ValueError(f"PS4Arch SDK query failed with error code {code}")
        try:
            status = CompatibilityStatus(native.status)
        except ValueError as exc:
            raise RuntimeError(f"PS4Arch SDK returned unknown status {native.status}") from exc
        return CompatibilityResult(
            status=status,
            safe_to_launch=bool(native.safe_to_launch),
            headline=_decode(native.headline),
        )

    def identify_model(self, model: str) -> ModelIdentification:
        native = _NativeModelIdentification()
        code = self._library.ps4arch_identify_model(
            self._encode(model, "model"), ctypes.byref(native)
        )
        if code != 0:
            raise ValueError(f"PS4Arch SDK model lookup failed with error code {code}")
        return ModelIdentification(
            inferred_southbridge=native.inferred_southbridge,
            family_mapping_available=bool(native.family_mapping_available),
            normalized_model=_decode(native.normalized_model),
            explanation=_decode(native.explanation),
        )
