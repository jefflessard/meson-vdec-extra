# Amlogic Meson Video Firmware Tools

## Overview

This directory contains tools for working with Amlogic Meson video decoder firmware packages.

## Firmware Extractor

The `firmware-extractor` tool extracts individual codec firmware files from vendor `video_ucode.bin` packages.

### Building

```bash
cd tools/
make
```

### Usage

#### Show Package Metadata
```bash
./firmware-extractor -m /path/to/video_ucode.bin
```

#### Extract Firmware with Vendor Names
```bash
./firmware-extractor -e /path/to/video_ucode.bin output_dir/
```

#### Extract Firmware with Mainline Linux Names
```bash
./firmware-extractor -el /path/to/video_ucode.bin output_dir/
```

#### Extract with CRC Verification
```bash
./firmware-extractor -elc /path/to/video_ucode.bin output_dir/
```

### Output Files

When using `-l` (mainline names), the tool creates firmware files compatible with the mainline Linux driver:

- `meson_mpeg12.bin` - MPEG1/2 decoder firmware
- `meson_h264.bin` - H.264 decoder firmware  
- `meson_h264_mmu.bin` - H.264 decoder firmware with MMU
- `meson_vp9.bin` - VP9 decoder firmware
- `meson_hevc.bin` - HEVC decoder firmware
- `meson_hevc_mmu.bin` - HEVC decoder firmware with MMU
- `meson_hevc_swap.bin` - HEVC decoder firmware with swap

### Installation

To install firmware for use with the mainline driver:

```bash
# Extract firmware
./firmware-extractor -elc /path/to/video_ucode.bin firmware/

# Install to system
sudo mkdir -p /lib/firmware/amlogic/
sudo cp firmware/*.bin /lib/firmware/amlogic/
```

### Firmware Package Sources

Vendor firmware packages can be found in:
- CoreELEC releases: `media_modules-aml/firmware/*/video_ucode.bin`
- Amlogic SDK releases
- Device firmware partitions

### Supported SoCs

The tool works with firmware packages from all Amlogic Meson SoCs:
- GXBB, GXL, GXM (S905/S912 series)
- G12A, G12B (S905X2/S922X series)  
- SM1 (S905X3 series)
- A1 (S905Y4 series)
- S4 (S905Y5 series)
- And newer generations

### File Format

The extracted firmware files contain:
- 512-byte firmware header (vendor format)
- Firmware code data
- Total size varies by codec (~64KB typical)

This format is compatible with the mainline Linux driver's firmware loading system.