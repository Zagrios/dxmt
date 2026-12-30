#pragma once
// Custom swizzled DXGI view formats and cubemap seam flag for Direct3D 9 on D3D11
// (ported from Mullion's mullion_swizzled_format.h, LGPL-2.1+).
// Encodes a DXGI base format (<= 255) plus a 12-bit Metal view swizzle and optional
// sRGB flag in a value outside standard DXGI_FORMAT range.
#include <stdint.h>

#ifndef MAKEFOURCC
#define MAKEFOURCC(ch0, ch1, ch2, ch3)                                                                                 \
  ((uint32_t)(uint8_t)(ch0) | ((uint32_t)(uint8_t)(ch1) << 8) | ((uint32_t)(uint8_t)(ch2) << 16) |                     \
   ((uint32_t)(uint8_t)(ch3) << 24))
#endif

// Storage format outside standard DXGI_FORMAT for D3DFMT_A2R10G10B10 (BGR10A2).
#define MULLION_FORMAT_B10G10R10A2_UNORM static_cast<DXGI_FORMAT>(MAKEFOURCC('B', 'G', '1', '0'))

#define MULLION_SWIZZLED_FORMAT_TAG 0x4D000000u
#define MULLION_SWIZZLED_FORMAT_MASK 0xFF000000u
#define MULLION_SWIZZLED_FORMAT_SRGB 0x00100000u

// Sampler filter flag requesting non-seamless cubemap filtering (D3D9 behavior).
#define MULLION_FILTER_CUBE_SEAMS 0x40000000u

enum MullionSwizzle : uint32_t {
  MullionSwizzleZero = 0,
  MullionSwizzleOne = 1,
  MullionSwizzleR = 2,
  MullionSwizzleG = 3,
  MullionSwizzleB = 4,
  MullionSwizzleA = 5,
};

static inline uint32_t
mullion_swizzle_bits(uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
  const uint32_t sources[4] = {r, g, b, a};
  uint32_t bits = 0;
  for (uint32_t c = 0; c < 4; c++)
    bits |= ((sources[c] + 6 - (2 + c)) % 6) << (9 - 3 * c);
  return bits;
}

static inline uint32_t
mullion_swizzled_format(uint32_t base, uint32_t r, uint32_t g, uint32_t b, uint32_t a, int srgb) {
  const uint32_t bits = mullion_swizzle_bits(r, g, b, a);
  return bits || srgb ? (MULLION_SWIZZLED_FORMAT_TAG | (srgb ? MULLION_SWIZZLED_FORMAT_SRGB : 0) | (bits << 8) |
                         (base & 0xFF))
                      : base;
}

static inline int
mullion_is_swizzled_format(uint32_t format) {
  return (format & MULLION_SWIZZLED_FORMAT_MASK) == MULLION_SWIZZLED_FORMAT_TAG;
}

static inline uint32_t
mullion_swizzled_base(uint32_t format) {
  return mullion_is_swizzled_format(format) ? (format & 0xFF) : format;
}

static inline uint32_t
mullion_swizzled_bits(uint32_t format) {
  return mullion_is_swizzled_format(format) ? ((format >> 8) & 0xFFF) : 0;
}

static inline int
mullion_swizzled_target(uint32_t format) {
  const uint32_t bits = mullion_swizzled_bits(format);
  return !bits || bits == mullion_swizzle_bits(MullionSwizzleR, MullionSwizzleG, MullionSwizzleB, MullionSwizzleOne);
}

static inline int
mullion_swizzled_srgb(uint32_t format) {
  return mullion_is_swizzled_format(format) && (format & MULLION_SWIZZLED_FORMAT_SRGB) != 0;
}
