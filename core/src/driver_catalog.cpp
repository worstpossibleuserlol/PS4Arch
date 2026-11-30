#include "ps4arch/driver_catalog.hpp"

namespace ps4arch {

const std::vector<DriverRecord>& driver_catalog() {
    static const std::vector<DriverRecord> records = {
        {
            "ps4-kernel-platform",
            "PS4 kernel and southbridge support",
            DriverArea::KernelPlatform,
            DriverEvidence::VerifiedForOtherProfile,
            "https://github.com/meerzulee/linux-psx",
            "Current Linux psX PS4 results are reported on Baikal B1; Aeolia remains untested.",
            false
        },
        {
            "amdgpu-mesa-ps4",
            "AMD graphics and Mesa",
            DriverArea::Graphics,
            DriverEvidence::Experimental,
            "https://github.com/DionKill/ps4-video-archlinux",
            "PS4-patched graphics package recipes exist, but the exact hardware/firmware acceleration result is not verified here.",
            false
        },
        {
            "hdmi-display",
            "HDMI display and hotplug",
            DriverArea::Display,
            DriverEvidence::Unknown,
            "https://github.com/danyboy666/ps4-linux-12xx",
            "Requires a matching kernel patch set and real-device validation.",
            false
        },
        {
            "sata-usb-storage",
            "SATA/AHCI and USB storage",
            DriverArea::Storage,
            DriverEvidence::Unknown,
            "https://github.com/meerzulee/linux-psx",
            "Do not write to or repartition storage until the target is positively identified.",
            false
        },
        {
            "dualshock-usb",
            "DualShock 4 over USB",
            DriverArea::Controller,
            DriverEvidence::Unknown,
            "https://github.com/meerzulee/linux-psx",
            "Controller input must be tested on the selected kernel and user-space stack.",
            false
        },
        {
            "hdmi-audio",
            "HDMI audio",
            DriverArea::Audio,
            DriverEvidence::Unknown,
            "https://github.com/meerzulee/linux-psx",
            "The upstream status table marks Aeolia audio behavior untested.",
            false
        },
        {
            "ethernet-wifi",
            "Ethernet and model-specific Wi-Fi",
            DriverArea::Network,
            DriverEvidence::Unknown,
            "https://github.com/danyboy666/ps4-linux-12xx",
            "Wireless chipset and firmware vary by PS4 revision; detect the actual device first.",
            false
        },
        {
            "bluetooth",
            "Bluetooth",
            DriverArea::Bluetooth,
            DriverEvidence::Unknown,
            "https://github.com/danyboy666/ps4-linux-12xx",
            "Do not assume the internal radio or firmware matches another CUH revision.",
            false
        },
        {
            "thermal-fan",
            "Thermal sensors and fan control",
            DriverArea::Thermal,
            DriverEvidence::Unknown,
            "https://github.com/meerzulee/linux-psx",
            "Monitoring and fan control are separate capabilities; neither is enabled by this registry.",
            false
        }
    };
    return records;
}

const char* to_string(DriverArea area) {
    switch (area) {
        case DriverArea::KernelPlatform: return "kernel-platform";
        case DriverArea::Graphics: return "graphics";
        case DriverArea::Display: return "display";
        case DriverArea::Storage: return "storage";
        case DriverArea::Controller: return "controller";
        case DriverArea::Audio: return "audio";
        case DriverArea::Network: return "network";
        case DriverArea::Bluetooth: return "bluetooth";
        case DriverArea::Thermal: return "thermal";
    }
    return "unknown";
}

const char* to_string(DriverEvidence evidence) {
    switch (evidence) {
        case DriverEvidence::VerifiedForExactProfile: return "verified-exact-profile";
        case DriverEvidence::VerifiedForOtherProfile: return "verified-other-profile";
        case DriverEvidence::Experimental: return "experimental";
        case DriverEvidence::NotApplicable: return "not-applicable";
        default: return "unknown";
    }
}

} // namespace ps4arch
