/*
 * Amlogic Meson Video Firmware Package Format Definitions
 * 
 * Extracted from vendor firmware_priv.h - contains only the essential
 * structures needed for parsing firmware packages, without the vendor's
 * firmware manager infrastructure.
 *
 * Copyright (C) 2017 Amlogic, Inc. All rights reserved.
 * Copyright (C) 2025 Jean-François Lessard
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef __MESON_FIRMWARE_PACKAGE_FORMAT_H_
#define __MESON_FIRMWARE_PACKAGE_FORMAT_H_

#include <stdint.h>

/*
 * VENDOR VALIDATED: Firmware Package Format Structures
 * Source: media_modules-aml/drivers/common/firmware/firmware_priv.h
 * Pattern: Binary format for video_ucode.bin packages
 * Verified: 2025-01-15
 * 
 * NOTE: Only includes structures needed for package parsing.
 * Excludes vendor firmware manager infrastructure (fw_mgr_s, fw_files_s, etc.)
 */

/**
 * struct fw_head_s - Individual firmware header (512 bytes)
 * @magic: Magic number (0x45444F43 = 'EDOC')
 * @checksum: CRC32 checksum of firmware data
 * @name: Firmware name (e.g., "mpeg12", "mh264_mmu")
 * @cpu: Target CPU type ("AMRISC", "HEVC")
 * @format: Codec format ("MPEG12", "H264", "VP9", "HEVC")
 * @version: Firmware version string
 * @maker: Firmware maker/vendor
 * @date: Build date
 * @commit: Git commit ID
 * @data_size: Size of firmware code in bytes
 * @time: Build timestamp (Unix time)
 * @change_id: Change/patch ID
 * @duplicate: Whether this is a duplicate entry
 * @dup_from: Source of duplication
 * @reserved: Reserved space (total header = 512 bytes)
 */
struct fw_head_s {
	uint32_t magic;
	uint32_t checksum;
	char name[32];
	char cpu[16];
	char format[32];
	char version[32];
	char maker[32];
	char date[32];
	char commit[16];
	uint32_t data_size;
	uint32_t time;
	char change_id[16];
	uint32_t duplicate;
	char dup_from[16];
	char reserved[92];
} __attribute__((packed));

/**
 * struct firmware_s - Complete firmware entry
 * @head: Firmware header
 * @buf: Alternative access as byte array
 * @data: Firmware code data (variable length)
 */
struct firmware_s {
	union {
		struct fw_head_s head;
		char buf[512];
	};
	char data[0];
} __attribute__((packed));

/**
 * struct package_head_s - Package header (256 bytes)
 * @magic: Package magic number (0x4B434150 = 'PACK')
 * @size: Total package size in bytes
 * @checksum: Package checksum
 * @total: Number of firmware entries in package
 * @version: Package version
 * @submit_count: Submit count
 * @change_id: Package change ID
 * @commit: Package git commit
 * @history_change_id: Change history
 * @reserved: Reserved space (total header = 256 bytes)
 */
struct package_head_s {
	uint32_t magic;
	uint32_t size;
	uint32_t checksum;
	uint32_t total;
	uint32_t version;
	uint32_t submit_count;
	char change_id[16];
	char commit[16];
	char history_change_id[30];
	char reserved[62];
} __attribute__((packed));

/**
 * struct package_s - Package container
 * @head: Package header
 * @buf: Alternative access as byte array
 * @data: Package data (variable length)
 */
struct package_s {
	union {
		struct package_head_s head;
		char buf[256];
	};
	char data[0];
} __attribute__((packed));

/**
 * struct info_head_s - Firmware info header (256 bytes)
 * @name: Firmware name within package
 * @format: Codec format
 * @cpu: Target CPU type
 * @length: Length of firmware data
 */
struct info_head_s {
	char name[32];
	char format[32];
	char cpu[32];
	uint32_t length;
	char reserved[156];  /* Pad to 256 bytes */
} __attribute__((packed));

/**
 * struct package_info_s - Package info container
 * @head: Info header
 * @buf: Alternative access as byte array
 * @data: Info data (variable length)
 */
struct package_info_s {
	union {
		struct info_head_s head;
		char buf[256];
	};
	char data[0];
} __attribute__((packed));

#endif /* __MESON_FIRMWARE_PACKAGE_FORMAT_H_ */