/******************************************************************************
 * The MIT License (MIT)
 *
 * Copyright (c) 2015-2026 Baldur Karlsson
 * Copyright (c) 2014 Crytek
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 ******************************************************************************/

#pragma once

#include "apidefs.h"
#include "rdcarray.h"
#include "rdcpair.h"
#include "replay_enums.h"
#include "resourceid.h"
#include "stringise.h"
#include "structured_data.h"

DOCUMENT(R"(
FloatVector()
FloatVector(other: FloatVector)
FloatVector(x: float, y: float, z: float, w: float)

A floating point four-component vector
)");
struct FloatVector
{
  DOCUMENT("");
  FloatVector() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
  FloatVector(const FloatVector &) = default;
  FloatVector(float X, float Y, float Z, float W) : x(X), y(Y), z(Z), w(W) {}
  FloatVector &operator=(const FloatVector &) = default;
#if defined(RENDERDOC_QT_COMPAT)
  FloatVector(const QColor &col) : x(col.redF()), y(col.greenF()), z(col.blueF()), w(col.alphaF())
  {
  }
#endif
  bool operator==(const FloatVector &o) const
  {
    return x == o.x && y == o.y && z == o.z && w == o.w;
  }
  bool operator!=(const FloatVector &o) const { return !(*this == o); }
  bool operator<(const FloatVector &o) const
  {
    if(!(x == o.x))
      return x < o.x;
    if(!(y == o.y))
      return y < o.y;
    if(!(z == o.z))
      return z < o.z;
    if(!(w == o.w))
      return w < o.w;
    return false;
  }
  DOCUMENT(R"(The x component.

:type: float
)")
  float x;
  DOCUMENT(R"(The y component.

:type: float
)")
  float y;
  DOCUMENT(R"(The z component.

:type: float
)")
  float z;
  DOCUMENT(R"(The w component.

:type: float
)")
  float w;
};

DECLARE_REFLECTION_STRUCT(FloatVector);

DOCUMENT(R"(
AxisMapping()
AxisMapping(other: AxisMapping)
AxisMapping(xAxis: FloatVector, yAxis: FloatVector, zAxis: FloatVector)

A transform to map the x, y, and z axes to new directions.
)");
struct AxisMapping
{
  AxisMapping()
      : xAxis(1.0f, 0.0f, 0.0f, 0.0f), yAxis(0.0f, 1.0f, 0.0f, 0.0f), zAxis(0.0f, 0.0f, 1.0f, 0.0f)
  {
  }
  AxisMapping(const FloatVector &XAxis, const FloatVector &YAxis, const FloatVector &ZAxis)
      : xAxis(XAxis), yAxis(YAxis), zAxis(ZAxis)
  {
  }
  AxisMapping(const AxisMapping &) = default;
  AxisMapping &operator=(const AxisMapping &) = default;
  DOCUMENT(R"(The mapping of the x axis.

:type: FloatVector
)");
  FloatVector xAxis;

  DOCUMENT(R"(The mapping of the y axis.

:type: FloatVector
)");
  FloatVector yAxis;

  DOCUMENT(R"(The mapping of the z axis.

:type: FloatVector
)");
  FloatVector zAxis;
};

DECLARE_REFLECTION_STRUCT(AxisMapping);

DOCUMENT(R"(
PathEntry()
PathEntry(other: PathEntry)
PathEntry(filename: str, flags: PathProperty)

Properties of a path on a remote filesystem.
)");
struct PathEntry
{
  DOCUMENT("");
  PathEntry() : flags(PathProperty::NoFlags), lastmod(0), size(0) {}
  PathEntry(const PathEntry &) = default;
  PathEntry(const rdcstr &fn, PathProperty f) : filename(fn), flags(f), lastmod(0), size(0) {}
  PathEntry &operator=(const PathEntry &) = default;
  bool operator==(const PathEntry &o) const
  {
    return filename == o.filename && flags == o.flags && lastmod == o.lastmod && size == o.size;
  }
  bool operator<(const PathEntry &o) const
  {
    if(!(filename == o.filename))
      return filename < o.filename;
    if(!(flags == o.flags))
      return flags < o.flags;
    if(!(lastmod == o.lastmod))
      return lastmod < o.lastmod;
    if(!(size == o.size))
      return size < o.size;
    return false;
  }
  DOCUMENT(R"(The filename of this path. This contains only the filename, not the full path.

:type: str
)");
  rdcstr filename;

  DOCUMENT(R"(The :class:`PathProperty` flags for this path.

:type: PathProperty
)");
  PathProperty flags;

  DOCUMENT(R"(The last modified date of this path, as a unix timestamp in UTC.

:type: int
)");
  uint32_t lastmod;

  DOCUMENT(R"(The size of the path in bytes.

:type: int
)");
  uint64_t size;
};

DECLARE_REFLECTION_STRUCT(PathEntry);

DOCUMENT(R"(
SectionProperties()
SectionProperties(other: SectionProperties)

Properties of a section in a renderdoc capture file.
)");
struct SectionProperties
{
  DOCUMENT("");
  SectionProperties() = default;
  SectionProperties(const SectionProperties &) = default;
  SectionProperties &operator=(const SectionProperties &) = default;

  DOCUMENT(R"(The name of this section.

:type: str
)");
  rdcstr name;

  DOCUMENT(R"(The type of this section, if it is a known pre-defined section.

:type: SectionType
)");
  SectionType type = SectionType::Unknown;

  DOCUMENT(R"(The flags describing how this section is stored.

:type: SectionFlags
)");
  SectionFlags flags = SectionFlags::NoFlags;

  DOCUMENT(R"(The version of this section - the meaning of which is up to the type.

:type: int
)");
  uint64_t version = 0;

  DOCUMENT(R"(The number of bytes of data contained in this section, once uncompressed.

:type: int
)");
  uint64_t uncompressedSize = 0;

  DOCUMENT(R"(The number of bytes of data in this section when compressed on disk.

:type: int
)");
  uint64_t compressedSize = 0;
};

DECLARE_REFLECTION_STRUCT(SectionProperties);

struct ResourceFormat;

#if !defined(SWIG)
extern "C" RENDERDOC_API void RENDERDOC_CC RENDERDOC_ResourceFormatName(const ResourceFormat &fmt,
                                                                        rdcstr &name);
#endif

DOCUMENT(R"(
ResourceFormat()
ResourceFormat(other: ResourceFormat)

Description of the format of a resource or element.
)");
struct ResourceFormat
{
  DOCUMENT("");
  ResourceFormat()
  {
    type = ResourceFormatType::Undefined;

    compCount = compByteWidth = 0;
    compType = CompType::Typeless;

    flags = 0;
  }
  ResourceFormat(const ResourceFormat &) = default;
  ResourceFormat &operator=(const ResourceFormat &) = default;

  bool operator==(const ResourceFormat &r) const
  {
    return type == r.type && compCount == r.compCount && compByteWidth == r.compByteWidth &&
           compType == r.compType && flags == r.flags;
  }
  bool operator<(const ResourceFormat &r) const
  {
    if(type != r.type)
      return type < r.type;
    if(compCount != r.compCount)
      return compCount < r.compCount;
    if(compByteWidth != r.compByteWidth)
      return compByteWidth < r.compByteWidth;
    if(compType != r.compType)
      return compType < r.compType;
    if(flags != r.flags)
      return flags < r.flags;
    return false;
  }

  bool operator!=(const ResourceFormat &r) const { return !(*this == r); }
  DOCUMENT(R"(:return: The name of the format.

:rtype: str
)");
  rdcstr Name() const
  {
    rdcstr ret;
    RENDERDOC_ResourceFormatName(*this, ret);
    return ret;
  }

  DOCUMENT(R"(:return: ``True`` if the ``ResourceFormat`` is a 'special' non-regular type.

:rtype: bool
)");
  bool Special() const { return type != ResourceFormatType::Regular; }
  DOCUMENT(R"(:return: ``True`` if the components are to be read in ``BGRA`` order.

.. note::
  The convention is that components are in RGBA order. Whether that means first byte to last byte,
  or in bit-packed formats red in the lowest bits.

  With BGRA order this means blue is in the first byte/lowest bits, but alpha is still always
  expected in the last byte/uppermost bits.

:rtype: bool
)");
  bool BGRAOrder() const { return (flags & ResourceFormat_BGRA) != 0; }
  DOCUMENT(R"(Equivalent to checking if :data:`compType` is :data:`CompType.UNormSRGB`

:return: ``True`` if the components are SRGB corrected on read and write.
:rtype: bool
)");
  bool SRGBCorrected() const { return compType == CompType::UNormSRGB; }
  DOCUMENT(R"(Get the subsampling rate for a YUV format. Only valid when :data:`type` is
a YUV format like :attr:`ResourceFormatType.YUV8`.

For other formats, 0 is returned.

:return: The subsampling rate, e.g. 444 for 4:4:4 or 420 for 4:2:0
:rtype: int
)");
  uint32_t YUVSubsampling() const
  {
    if(flags & ResourceFormat_444)
      return 444;
    else if(flags & ResourceFormat_422)
      return 422;
    else if(flags & ResourceFormat_420)
      return 420;
    return 0;
  }

  DOCUMENT(R"(Get the number of planes for a YUV format. Only valid when :data:`type` is
a YUV format like :attr:`ResourceFormatType.YUV8`.

For other formats, 1 is returned.

:return: The number of planes
:rtype: int
)");
  uint32_t YUVPlaneCount() const
  {
    if(flags & ResourceFormat_3Planes)
      return 3;
    else if(flags & ResourceFormat_2Planes)
      return 2;
    return 1;
  }

  DOCUMENT(R"(Set BGRA order flag. See :meth:`BGRAOrder`.

:param bool flag: The new flag value.
)");
  void SetBGRAOrder(bool flag)
  {
    if(flag)
      flags |= ResourceFormat_BGRA;
    else
      flags &= ~ResourceFormat_BGRA;
  }

  DOCUMENT(R"(Set YUV subsampling rate. See :meth:`YUVSubsampling`.

The value should be e.g. 444 for 4:4:4 or 422 for 4:2:2. Invalid values will result in 0 being set.

:param int subsampling: The new subsampling rate.
)");
  void SetYUVSubsampling(uint32_t subsampling)
  {
    flags &= ~ResourceFormat_SubSample_Mask;
    if(subsampling == 444)
      flags |= ResourceFormat_444;
    else if(subsampling == 422)
      flags |= ResourceFormat_422;
    else if(subsampling == 420)
      flags |= ResourceFormat_420;
  }

  DOCUMENT(R"(Set number of YUV planes. See :meth:`YUVPlaneCount`.

Invalid values will result in 1 being set.

:param int planes: The new number of YUV planes.
)");
  void SetYUVPlaneCount(uint32_t planes)
  {
    flags &= ~ResourceFormat_Planes_Mask;
    if(planes == 2)
      flags |= ResourceFormat_2Planes;
    else if(planes == 3)
      flags |= ResourceFormat_3Planes;
  }

  DOCUMENT(R"(:return: ``True`` if the ``ResourceFormat`` is a block-compressed type.
:rtype: bool
)");
  bool BlockFormat() const
  {
    switch(type)
    {
      default: break;
      case ResourceFormatType::BC1:
      case ResourceFormatType::BC4:
      case ResourceFormatType::BC2:
      case ResourceFormatType::BC3:
      case ResourceFormatType::BC5:
      case ResourceFormatType::BC6:
      case ResourceFormatType::BC7:
      case ResourceFormatType::ETC2:
      case ResourceFormatType::EAC:
      case ResourceFormatType::ASTC:
      case ResourceFormatType::PVRTC: return true;
    }

    return false;
  }

  DOCUMENT(R"(Set PVRTC properties. See :meth:`PVRTCVersion` and :meth:`PVRTCBpp`.

Invalid values will result in undefined format properties. Has no effect if the format is
not already set to be PVRTC.

:param int version: The PVRTC version.
:param int bpp: The bits per pixel of the PVRTC blocks.
)");
  void SetPVRTC(uint32_t version, uint32_t bpp)
  {
    if(type != ResourceFormatType::PVRTC)
      return;

    flags &= ~ResourceFormat_PVRTC_Mask;
    flags |= (version == 1) ? ResourceFormat_PVRTC_v1 : ResourceFormat_PVRTC_v2;
    flags |= (bpp == 2) ? ResourceFormat_PVRTC_8x4_2bpp : ResourceFormat_PVRTC_4x4_4bpp;
  }

  DOCUMENT(R"(For PVRTC formats, return the version of PVRTC used either 1 or 2.

Will return 0 if the format is not PVRTC.

:return: The version of the current PVRTC format
:rtype: int
)");
  uint32_t PVRTCVersion() const
  {
    if(type != ResourceFormatType::PVRTC)
      return 0;

    return (flags & ResourceFormat_PVRTC_v1) ? 1 : 2;
  }

  DOCUMENT(R"(For PVRTC formats, return the bits per pixel rate either 2 or 4. This can also be
thought of as the block shape since each block is 64-bit. 2bpp is 8x4 and 4bpp is 4x4.

Will return 0 if the format is not PVRTC.

:return: The bpp of the current PVRTC format
:rtype: int
)");
  uint32_t PVRTCBpp() const
  {
    if(type != ResourceFormatType::PVRTC)
      return 0;

    return (flags & ResourceFormat_PVRTC_8x4_2bpp) ? 2 : 4;
  }

  DOCUMENT(R"(Set 2D ASTC block properties. See :meth:`ASTCDimension` and :meth:`ASTC2DBlock`.

Invalid values will result in undefined format properties. Has no effect if the format is
not already set to be ASTC.

:param Tuple[int,int] block2D: The 2D block shape.
)");
  void SetASTC2D(const rdcpair<uint32_t, uint32_t> &block2D)
  {
    if(type != ResourceFormatType::ASTC)
      return;

    flags &= ~ResourceFormat_ASTC_Mask;

    flags |= uint16_t(block2D.first << ResourceFormat_ASTC_2DWidth_Shift);
    flags |= uint16_t(block2D.second << ResourceFormat_ASTC_2DHeight_Shift);
  }

  DOCUMENT(R"(Set 3D ASTC block properties. See :meth:`ASTCDimension` and :meth:`ASTC3DBlock`.

Invalid values will result in undefined format properties. Has no effect if the format is
not already set to be ASTC.

:param Tuple[int,int,int] block3D: The 3D block shape.
)");
  void SetASTC3D(const rdcfixedarray<uint32_t, 3> &block3D)
  {
    if(type != ResourceFormatType::ASTC)
      return;

    flags &= ~ResourceFormat_ASTC_Mask;
    flags |= ResourceFormat_ASTC_3D;

    uint32_t w = block3D[0] - ResourceFormat_ASTC_3D_Base;
    uint32_t h = block3D[1] - ResourceFormat_ASTC_3D_Base;
    uint32_t d = block3D[2] - ResourceFormat_ASTC_3D_Base;

    w <<= ResourceFormat_ASTC_3DWidth_Shift;
    h <<= ResourceFormat_ASTC_3DHeight_Shift;
    d <<= ResourceFormat_ASTC_3DDepth_Shift;

    w &= ResourceFormat_ASTC_3DWidth_Mask;
    h &= ResourceFormat_ASTC_3DHeight_Mask;
    d &= ResourceFormat_ASTC_3DDepth_Mask;

    flags |= uint16_t(w);
    flags |= uint16_t(h);
    flags |= uint16_t(d);
  }

  DOCUMENT(R"(For ASTC formats, return the dimension of the block either 2 or 3.

Will return 0 if the format is not ASTC.

:return: The dimension of the blocks in the current ASTC format
:rtype: int
)");
  uint32_t ASTCDimension() const
  {
    if(type != ResourceFormatType::ASTC)
      return 0;

    return (flags & ResourceFormat_ASTC_3D) ? 3 : 2;
  }

  DOCUMENT(R"(For 2D ASTC formats, return the block shape.

Will return all 0s if the format is not ASTC or is not 2D. See :meth:`ASTCDimension`.

:return: The block shape if the format is 2D ASTC
:rtype: Tuple[int, int]
)");
  rdcpair<uint32_t, uint32_t> ASTC2DBlock() const
  {
    if(type != ResourceFormatType::ASTC)
      return {0, 0};

    return {
        uint32_t((flags & ResourceFormat_ASTC_2DWidth_Mask) >> ResourceFormat_ASTC_2DWidth_Shift),
        uint32_t((flags & ResourceFormat_ASTC_2DHeight_Mask) >> ResourceFormat_ASTC_2DHeight_Shift),
    };
  }

  DOCUMENT(R"(For 3D ASTC formats, return the block shape.

Will return all 0s if the format is not ASTC or is not 3D. See :meth:`ASTCDimension`.

:return: The block shape if the format is 3D ASTC
:rtype: Tuple[int, int, int]
)");
  rdcfixedarray<uint32_t, 3> ASTC3DBlock() const
  {
    if(type != ResourceFormatType::ASTC)
      return {0, 0};

    uint32_t w = (flags & ResourceFormat_ASTC_3DWidth_Mask) >> ResourceFormat_ASTC_3DWidth_Shift;
    uint32_t h = (flags & ResourceFormat_ASTC_3DHeight_Mask) >> ResourceFormat_ASTC_3DHeight_Shift;
    uint32_t d = (flags & ResourceFormat_ASTC_3DDepth_Mask) >> ResourceFormat_ASTC_3DDepth_Shift;

    return {
        ResourceFormat_ASTC_3D_Base + w,
        ResourceFormat_ASTC_3D_Base + h,
        ResourceFormat_ASTC_3D_Base + d,
    };
  }

  DOCUMENT(R"(Return the size of a single element in this format, usually a pixel. For regular sized
formats this is just :data:`compByteWidth` times :data:`compCount`, for special packed formats it's
the tightly packed size of a single element, with no padding.

Block-compressed formats define an 'element' as a whole block of texels.

YUV formats where texel size varies depending on subsampling will return the size of a decompressed
texel.

:return: The size of an element
:rtype: int
)");
  uint32_t ElementSize() const
  {
    switch(type)
    {
      case ResourceFormatType::Undefined: break;
      case ResourceFormatType::Regular: return compByteWidth * compCount;
      case ResourceFormatType::BC1:
      case ResourceFormatType::BC4: return 8;    // 8 bytes for 4x4 block
      case ResourceFormatType::BC2:
      case ResourceFormatType::BC3:
      case ResourceFormatType::BC5:
      case ResourceFormatType::BC6:
      case ResourceFormatType::BC7: return 16;    // 16 bytes for 4x4 block
      case ResourceFormatType::ETC2: return 8;
      case ResourceFormatType::EAC:
        if(compCount == 1)
          return 8;    // single channel R11 EAC
        else if(compCount == 2)
          return 16;    // two channel RG11 EAC
        else
          return 16;                               // RGBA8 EAC
      case ResourceFormatType::ASTC: return 16;    // ASTC is always 128 bits per block
      case ResourceFormatType::R10G10B10A2:
      case ResourceFormatType::R11G11B10:
      case ResourceFormatType::R9G9B9E5: return 4;
      case ResourceFormatType::R5G6B5:
      case ResourceFormatType::R5G5B5A1:
      case ResourceFormatType::R4G4B4A4: return 2;
      case ResourceFormatType::R4G4: return 1;
      case ResourceFormatType::D16S8:
        return 3;    // we define the size as tightly packed, so 3 bytes.
      case ResourceFormatType::D24S8: return 4;
      case ResourceFormatType::D32S8:
        return 5;    // we define the size as tightly packed, so 5 bytes.
      case ResourceFormatType::S8:
      case ResourceFormatType::A8: return 1;
      // can't give a sensible answer for YUV formats as the texel varies.
      case ResourceFormatType::YUV8: return compCount;
      case ResourceFormatType::YUV10:
      case ResourceFormatType::YUV12:
      case ResourceFormatType::YUV16: return compCount * 2;
      case ResourceFormatType::PVRTC:
        return 8;    // PVRTC is always 64 bits per block, either 4x4 on 4bpp or 8x4 on 2bpp
    }

    return 0;
  }

  DOCUMENT(R"(The :class:`ResourceFormatType` of this format. If the value is not
:attr:`ResourceFormatType.Regular` then it's a non-uniform layout like block-compressed.

:type: ResourceFormatType
)");
  ResourceFormatType type;

  DOCUMENT(R"(The :class:`type <CompType>` of each component.

:type: CompType
)");
  CompType compType;
  DOCUMENT(R"(The number of components in each element.

:type: int
)");
  uint8_t compCount;
  DOCUMENT(R"(The width in bytes of each component.

:type: int
)");
  uint8_t compByteWidth;

private:
  enum
  {
    ResourceFormat_BGRA = 0x001,
    ResourceFormat_ASTC_3D = 0x0002,

    ResourceFormat_444 = 0x004,
    ResourceFormat_422 = 0x008,
    ResourceFormat_420 = 0x010,
    ResourceFormat_SubSample_Mask = 0x01C,

    ResourceFormat_2Planes = 0x020,
    ResourceFormat_3Planes = 0x040,
    ResourceFormat_Planes_Mask = 0x060,

    ResourceFormat_PVRTC_v1 = 0x0100,
    ResourceFormat_PVRTC_v2 = 0x0200,
    ResourceFormat_PVRTC_4x4_4bpp = 0x0400,
    ResourceFormat_PVRTC_8x4_2bpp = 0x0800,
    ResourceFormat_PVRTC_Mask = 0x0f00,

    ResourceFormat_ASTC_2DWidth_Shift = 8,
    ResourceFormat_ASTC_2DWidth_Mask = (0xf << ResourceFormat_ASTC_2DWidth_Shift),
    ResourceFormat_ASTC_2DHeight_Shift = 12,
    ResourceFormat_ASTC_2DHeight_Mask = (0xf << ResourceFormat_ASTC_2DHeight_Shift),

    ResourceFormat_ASTC_3D_Base = 3,
    ResourceFormat_ASTC_3DWidth_Shift = 10,
    ResourceFormat_ASTC_3DWidth_Mask = (0x3 << ResourceFormat_ASTC_3DWidth_Shift),
    ResourceFormat_ASTC_3DHeight_Shift = 12,
    ResourceFormat_ASTC_3DHeight_Mask = (0x3 << ResourceFormat_ASTC_3DHeight_Shift),
    ResourceFormat_ASTC_3DDepth_Shift = 14,
    ResourceFormat_ASTC_3DDepth_Mask = (0x3 << ResourceFormat_ASTC_3DDepth_Shift),

    ResourceFormat_ASTC_Mask = 0xff00,
  };
  uint16_t flags;

  // make DoSerialise a friend so it can serialise flags
  template <typename SerialiserType>
  friend void DoSerialise(SerialiserType &ser, ResourceFormat &el);
};

DECLARE_REFLECTION_STRUCT(ResourceFormat);

DOCUMENT(R"(
TextureFilter()
TextureFilter(other: TextureFilter)

The details of a texture filter in a sampler.
)");
struct TextureFilter
{
  DOCUMENT("");
  TextureFilter() = default;
  TextureFilter(const TextureFilter &) = default;
  TextureFilter &operator=(const TextureFilter &) = default;

  bool operator==(const TextureFilter &o) const
  {
    return minify == o.minify && magnify == o.magnify && mip == o.mip && filter == o.filter;
  }
  bool operator<(const TextureFilter &o) const
  {
    if(!(minify == o.minify))
      return minify < o.minify;
    if(!(magnify == o.magnify))
      return magnify < o.magnify;
    if(!(mip == o.mip))
      return mip < o.mip;
    if(!(filter == o.filter))
      return filter < o.filter;
    return false;
  }
  DOCUMENT(R"(The :class:`FilterMode` to use when minifying the texture.

:type: FilterMode
)");
  FilterMode minify = FilterMode::NoFilter;
  DOCUMENT(R"(The :class:`FilterMode` to use when magnifying the texture.

:type: FilterMode
)");
  FilterMode magnify = FilterMode::NoFilter;
  DOCUMENT(R"(The :class:`FilterMode` to use when interpolating between mips.

:type: FilterMode
)");
  FilterMode mip = FilterMode::NoFilter;
  DOCUMENT(R"(The :class:`FilterFunction` to apply after interpolating values.

:type: FilterFunction
)");
  FilterFunction filter = FilterFunction::Normal;
};

DECLARE_REFLECTION_STRUCT(TextureFilter);

DOCUMENT(R"(
TextureSwizzle4()
TextureSwizzle4(other: TextureSwizzle4)

The four components of a texture swizzle.
)");
struct TextureSwizzle4
{
  DOCUMENT("");
  TextureSwizzle4() = default;
  TextureSwizzle4(const TextureSwizzle4 &) = default;
  TextureSwizzle4 &operator=(const TextureSwizzle4 &) = default;

  bool operator==(const TextureSwizzle4 &o) const
  {
    return red == o.red && green == o.green && blue == o.blue && alpha == o.alpha;
  }
  bool operator<(const TextureSwizzle4 &o) const
  {
    if(!(red == o.red))
      return red < o.red;
    if(!(green == o.green))
      return green < o.green;
    if(!(blue == o.blue))
      return blue < o.blue;
    if(!(alpha == o.alpha))
      return alpha < o.alpha;
    return false;
  }

  DOCUMENT(R"(The red channel's :class:`TextureSwizzle`.

:type: TextureSwizzle
)");
  TextureSwizzle red = TextureSwizzle::Red;
  DOCUMENT(R"(The green channel's :class:`TextureSwizzle`.

:type: TextureSwizzle
)");
  TextureSwizzle green = TextureSwizzle::Green;
  DOCUMENT(R"(The blue channel's :class:`TextureSwizzle`.

:type: TextureSwizzle
)");
  TextureSwizzle blue = TextureSwizzle::Blue;
  DOCUMENT(R"(The alpha channel's :class:`TextureSwizzle`.

:type: TextureSwizzle
)");
  TextureSwizzle alpha = TextureSwizzle::Alpha;
};

DECLARE_REFLECTION_STRUCT(TextureSwizzle4);

DOCUMENT(R"(
ResourceDescription()
ResourceDescription(other: ResourceDescription)

A description of any type of resource.
)");
struct ResourceDescription
{
  DOCUMENT("");
  ResourceDescription() = default;
  ResourceDescription(const ResourceDescription &) = default;
  ResourceDescription &operator=(const ResourceDescription &) = default;

  bool operator==(const ResourceDescription &o) const { return resourceId == o.resourceId; }
  bool operator<(const ResourceDescription &o) const { return resourceId < o.resourceId; }

  DOCUMENT(R"(The unique :class:`ResourceId` that identifies this resource.

:type: ResourceId
)");
  ResourceId resourceId;

  DOCUMENT(R"(The :class:`ResourceType` of the resource.

:type: ResourceType
)");
  ResourceType type = ResourceType::Unknown;

  DOCUMENT(R"(``True`` if :data:`name` was just autogenerated based on the ID, not assigned a
human-readable name by the application.

:type: bool
)");
  bool autogeneratedName = true;

  DOCUMENT(R"(The name given to this resource.

:type: str
)");
  rdcstr name;

  DOCUMENT(R"(The chunk indices in the structured file that initialised this resource.

This will at least contain the first call that created it, but may contain other auxiliary calls.

:type: List[int]
)");
  rdcarray<uint32_t> initialisationChunks;

  DOCUMENT(R"(The :class:`ResourceId` of any derived resources, such as resource views or aliases.

Can be empty if there are no derived resources.

This is the inverse of :data:`parentResources` in a potentially many:many relationship, but
typically it is one parent to many derived.

:type: List[ResourceId]
)");
  rdcarray<ResourceId> derivedResources;

  DOCUMENT(R"(The :class:`ResourceId` of parent resources, of which this is derived.

Can be empty if there are no parent resources.

This is the inverse of :data:`derivedResources` in a potentially many:many relationship, but
typically it is one parent to many derived.

:type: List[ResourceId]
)");
  rdcarray<ResourceId> parentResources;

  DOCUMENT(R"(An optional set of annotations associated with this resource, may be ``None`` if
annotations are not used.

:type: Optional[SDObject]
)");
  SDObject *annotations = NULL;

  DOCUMENT(R"(Utility function for setting up a custom name to overwrite the auto-generated one.

:param str givenName: The custom name to use.
)");
  inline void SetCustomName(const rdcstr &givenName)
  {
    autogeneratedName = false;
    name = givenName.isEmpty() ? "<empty>"_lit : givenName;
  }
};

DECLARE_REFLECTION_STRUCT(ResourceDescription);

DOCUMENT(R"(
DescriptorStoreDescription()
DescriptorStoreDescription(other: DescriptorStoreDescription)

A description of a descriptor store.
)");
struct DescriptorStoreDescription
{
  DOCUMENT("");
  DescriptorStoreDescription() = default;
  DescriptorStoreDescription(const DescriptorStoreDescription &) = default;
  DescriptorStoreDescription &operator=(const DescriptorStoreDescription &) = default;

  bool operator==(const DescriptorStoreDescription &o) const { return resourceId == o.resourceId; }
  bool operator<(const DescriptorStoreDescription &o) const
  {
    if(!(resourceId == o.resourceId))
      return resourceId < o.resourceId;
    return false;
  }

  DOCUMENT(R"(The unique :class:`ResourceId` that identifies this descriptor store.

:type: ResourceId
)");
  ResourceId resourceId;

  DOCUMENT(R"(For descriptor stores which contain descriptors all of identical size, the size of each
descriptor. Descriptors are assumed to be tightly packed so stride is equal to size.

:type: int
)");
  uint32_t descriptorByteSize = 1;

  DOCUMENT(R"(The byte offset within the store to the first descriptor.

:type: int
)");
  uint32_t firstDescriptorOffset = 0;

  DOCUMENT(R"(The number of descriptors within this storage object.

:type: int
)");
  uint32_t descriptorCount = 0;
};

DECLARE_REFLECTION_STRUCT(DescriptorStoreDescription);

DOCUMENT(R"(
BufferDescription()
BufferDescription(other: BufferDescription)

A description of a buffer resource.
)");
struct BufferDescription
{
  DOCUMENT("");
  BufferDescription() = default;
  BufferDescription(const BufferDescription &) = default;
  BufferDescription &operator=(const BufferDescription &) = default;

  bool operator==(const BufferDescription &o) const
  {
    return resourceId == o.resourceId && creationFlags == o.creationFlags &&
           gpuAddress == o.gpuAddress && length == o.length && memory == o.memory &&
           memoryOffset == o.memoryOffset;
  }
  bool operator<(const BufferDescription &o) const
  {
    if(!(resourceId == o.resourceId))
      return resourceId < o.resourceId;
    if(!(creationFlags == o.creationFlags))
      return creationFlags < o.creationFlags;
    if(!(gpuAddress == o.gpuAddress))
      return gpuAddress < o.gpuAddress;
    if(!(length == o.length))
      return length < o.length;
    if(!(memory == o.memory))
      return memory < o.memory;
    if(!(memoryOffset == o.memoryOffset))
      return memoryOffset < o.memoryOffset;
    return false;
  }
  DOCUMENT(R"(The unique :class:`ResourceId` that identifies this buffer.

:type: ResourceId
)");
  ResourceId resourceId;

  DOCUMENT(R"(The way this buffer will be used in the pipeline.

:type: BufferCategory
)");
  BufferCategory creationFlags = BufferCategory::NoFlags;

  DOCUMENT(R"(The known base GPU Address of this buffer. 0 if not applicable or available.

:type: int
)");
  uint64_t gpuAddress = 0;

  DOCUMENT(R"(The byte length of the buffer.

:type: int
)");
  uint64_t length = 0;

  DOCUMENT(R"(The unique :class:`ResourceId` that identifies the memory object this
buffer has a fixed binding to. For objects that do not have an explicit memory binding
or for sparse buffers, this will not be set.

:type: ResourceId
)");
  ResourceId memory;

  DOCUMENT(R"(The byte offset in :data:`memory` where the buffer is bound. If
:data:`memory` is unset, this will be 0.

:type: int
)");
  uint64_t memoryOffset = 0;
};

DECLARE_REFLECTION_STRUCT(BufferDescription);

DOCUMENT(R"(
TextureDescription()
TextureDescription(other: TextureDescription)

A description of a texture resource.
)");
struct TextureDescription
{
  DOCUMENT("");
  TextureDescription() = default;
  TextureDescription(const TextureDescription &) = default;
  TextureDescription &operator=(const TextureDescription &) = default;

  bool operator==(const TextureDescription &o) const
  {
    return format == o.format && dimension == o.dimension && type == o.type && width == o.width &&
           height == o.height && depth == o.depth && resourceId == o.resourceId &&
           cubemap == o.cubemap && mips == o.mips && arraysize == o.arraysize &&
           creationFlags == o.creationFlags && msQual == o.msQual && msSamp == o.msSamp &&
           byteSize == o.byteSize && memory == o.memory && memoryOffset == o.memoryOffset;
  }
  bool operator<(const TextureDescription &o) const
  {
    if(!(format == o.format))
      return format < o.format;
    if(!(dimension == o.dimension))
      return dimension < o.dimension;
    if(!(type == o.type))
      return type < o.type;
    if(!(width == o.width))
      return width < o.width;
    if(!(height == o.height))
      return height < o.height;
    if(!(depth == o.depth))
      return depth < o.depth;
    if(!(resourceId == o.resourceId))
      return resourceId < o.resourceId;
    if(!(cubemap == o.cubemap))
      return cubemap < o.cubemap;
    if(!(mips == o.mips))
      return mips < o.mips;
    if(!(arraysize == o.arraysize))
      return arraysize < o.arraysize;
    if(!(creationFlags == o.creationFlags))
      return creationFlags < o.creationFlags;
    if(!(msQual == o.msQual))
      return msQual < o.msQual;
    if(!(msSamp == o.msSamp))
      return msSamp < o.msSamp;
    if(!(byteSize == o.byteSize))
      return byteSize < o.byteSize;
    if(!(memory == o.memory))
      return memory < o.memory;
    if(!(memoryOffset == o.memoryOffset))
      return memoryOffset < o.memoryOffset;
    return false;
  }
  DOCUMENT(R"(The format of each pixel in the texture.

:type: ResourceFormat
)");
  ResourceFormat format;

  DOCUMENT(R"(The base dimension of the texture - either 1, 2, or 3.

:type: int
)");
  uint32_t dimension;

  DOCUMENT(R"(The :class:`TextureType` of the texture.

:type: TextureType
)");
  TextureType type;

  DOCUMENT(R"(The width of the texture, or length for buffer textures.

:type: int
)");
  uint32_t width;

  DOCUMENT(R"(The height of the texture, or 1 if not applicable.

:type: int
)");
  uint32_t height;

  DOCUMENT(R"(The depth of the texture, or 1 if not applicable.

:type: int
)");
  uint32_t depth;

  DOCUMENT(R"(The unique :class:`ResourceId` that identifies this texture.

:type: ResourceId
)");
  ResourceId resourceId;

  DOCUMENT(R"(``True`` if this texture is used as a cubemap or cubemap array.

:type: bool
)");
  bool cubemap;

  DOCUMENT(R"(How many mips this texture has, will be at least 1.

:type: int
)");
  uint32_t mips;

  DOCUMENT(R"(How many array elements this texture has, will be at least 1.

:type: int
)");
  uint32_t arraysize;

  DOCUMENT(R"(The way this texture will be used in the pipeline.

:type: TextureCategory
)");
  TextureCategory creationFlags;

  DOCUMENT(R"(The quality setting of this texture, or 0 if not applicable.

:type: int
)");
  uint32_t msQual;

  DOCUMENT(R"(How many multisampled samples this texture has, will be at least 1.

:type: int
)");
  uint32_t msSamp;

  DOCUMENT(R"(How many bytes would be used to store this texture and all its mips/slices.

:type: int
)");
  uint64_t byteSize;

  DOCUMENT(R"(The unique :class:`ResourceId` that identifies the memory object this
texture has a fixed binding to. For objects that do not have an explicit memory binding
or for sparse textures, this will not be set.

:type: ResourceId
)");
  ResourceId memory;

  DOCUMENT(R"(The byte offset in :data:`memory` where the texture is bound. If
:data:`memory` is unset, this will be 0.

:type: int
)");
  uint64_t memoryOffset = 0;
};

DECLARE_REFLECTION_STRUCT(TextureDescription);

DOCUMENT(R"(
APIEvent()
APIEvent(other: APIEvent)

An individual API-level event, generally corresponds one-to-one with an API call.

.. data:: NoChunk

  No chunk is available.
)");
struct APIEvent
{
  DOCUMENT("");
  APIEvent() = default;
  APIEvent(const APIEvent &) = default;
  APIEvent &operator=(const APIEvent &) = default;

  bool operator==(const APIEvent &o) const { return eventId == o.eventId; }
  bool operator<(const APIEvent &o) const { return eventId < o.eventId; }
  DOCUMENT(R"(The API event's Event ID.

This is a 1-based count of API events in the capture. The eventId is used as a reference point in
many places in the API to represent where in the capture the 'current state' is, and to perform
analysis in reference to the state at a particular point in the frame.

eventIds are generally increasing, positive, and contiguous, with a few exceptions. These are when
fake markers are added to a capture with :meth:`ReplayController.AddFakeMarkers`. Thus if strong
eventId guarantees are desired, this function should be avoided.

Also eventIds may not correspond directly to an actual function call - sometimes a function such as
a multi action indirect will be one function call that expands to multiple events to allow inspection
of results part way through the multi action.

:type: int
)");
  uint32_t eventId = 0;

  DOCUMENT(R"(The chunk index for this function call in the structured file.

If no chunk index is available this will be set to :data:`NoChunk`. This will only happen for fake
markers added to the capture after load.

:type: int
)");
  uint32_t chunkIndex = 0;

  DOCUMENT(R"(A byte offset in the data stream where this event happens.

.. note:: This should only be used as a relative measure, it is not a literal number of bytes from
  the start of the file on disk.

:type: int
)");
  uint64_t fileOffset = 0;

  DOCUMENT(R"(An optional set of annotations associated with this event, may be ``None`` if
annotations are not used.

:type: Optional[SDObject]
)");
  SDObject *annotations = NULL;

  static const uint32_t NoChunk = ~0U;
};

DECLARE_REFLECTION_STRUCT(APIEvent);

DOCUMENT(R"(
DebugMessage()
DebugMessage(other: DebugMessage)

A debugging message from the API validation or internal analysis and error detection.
)");
struct DebugMessage
{
  DOCUMENT("");
  DebugMessage() = default;
  DebugMessage(const DebugMessage &) = default;
  DebugMessage &operator=(const DebugMessage &) = default;

  bool operator==(const DebugMessage &o) const
  {
    return eventId == o.eventId && category == o.category && severity == o.severity &&
           source == o.source && messageID == o.messageID && description == o.description;
  }
  bool operator<(const DebugMessage &o) const
  {
    if(!(eventId == o.eventId))
      return eventId < o.eventId;
    if(!(category == o.category))
      return category < o.category;
    if(!(severity == o.severity))
      return severity < o.severity;
    if(!(source == o.source))
      return source < o.source;
    if(!(messageID == o.messageID))
      return messageID < o.messageID;
    if(!(description == o.description))
      return description < o.description;
    return false;
  }
  DOCUMENT(R"(The :data:`eventId <APIEvent.eventId>` where this debug message was found.

:type: int
)");
  uint32_t eventId;

  DOCUMENT(R"(The :class:`category <MessageCategory>` of this debug message.

:type: MessageCategory
)");
  MessageCategory category;

  DOCUMENT(R"(The :class:`severity <MessageSeverity>` of this debug message.

:type: MessageSeverity
)");
  MessageSeverity severity;

  DOCUMENT(R"(The :class:`source <MessageSource>` of this debug message.

:type: MessageSource
)");
  MessageSource source;

  DOCUMENT(R"(An ID that identifies this particular debug message uniquely.

:type: int
)");
  uint32_t messageID;

  DOCUMENT(R"(The string contents of the message.

:type: str
)");
  rdcstr description;
};

DECLARE_REFLECTION_STRUCT(DebugMessage);

DOCUMENT(R"(The type of bucketing method for recording statistics.

.. data:: Linear

  Each bucket contains a fixed number of elements. The highest bucket also accumulates any values
  too high for any of the buckets.

.. data:: Pow2

  Each bucket holds twice as many elements as the previous one, with the first bucket containing
  just 1 (bucket index is ``log2(value)``).
)");
enum class BucketRecordType : int
{
  Linear,
  Pow2,
};
DECLARE_REFLECTION_ENUM(BucketRecordType);

DOCUMENT(R"(
ConstantBindStats()
ConstantBindStats(other: ConstantBindStats)

Contains the statistics for constant binds in a frame.

.. data:: BucketType

  The type of buckets being used. See :class:`BucketRecordType`.

.. data:: BucketCount

  How many buckets there are in the arrays.
)");
struct ConstantBindStats
{
  DOCUMENT("");
  ConstantBindStats() = default;
  ConstantBindStats(const ConstantBindStats &) = default;
  ConstantBindStats &operator=(const ConstantBindStats &) = default;
  bool operator<(const ConstantBindStats &o) const
  {
    if(!(calls == o.calls))
      return calls < o.calls;
    if(!(sets == o.sets))
      return sets < o.sets;
    if(!(nulls == o.nulls))
      return nulls < o.nulls;
    if(!(bindslots == o.bindslots))
      return bindslots < o.bindslots;
    return sizes < o.sizes;
  }

  bool operator==(const ConstantBindStats &o) const
  {
    return calls == o.calls && sets == o.sets && nulls == o.nulls && bindslots == o.bindslots &&
           sizes == o.sizes;
  }

  static const BucketRecordType BucketType = BucketRecordType::Pow2;
  static const size_t BucketCount = 31;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N buffers.

:type: List[int]
)");
  rdcarray<uint32_t> bindslots;

  DOCUMENT(R"(A :class:`bucketed <BucketType>` list over the sizes of buffers bound.

:type: List[int]
)");
  rdcarray<uint32_t> sizes;
};

DECLARE_REFLECTION_STRUCT(ConstantBindStats);

DOCUMENT(R"(
SamplerBindStats()
SamplerBindStats(other: SamplerBindStats)

Contains the statistics for sampler binds in a frame.
)");
struct SamplerBindStats
{
  DOCUMENT("");
  SamplerBindStats() = default;
  SamplerBindStats(const SamplerBindStats &) = default;
  SamplerBindStats &operator=(const SamplerBindStats &) = default;
  bool operator<(const SamplerBindStats &o) const
  {
    if(!(calls == o.calls))
      return calls < o.calls;
    if(!(sets == o.sets))
      return sets < o.sets;
    if(!(nulls == o.nulls))
      return nulls < o.nulls;
    return bindslots < o.bindslots;
  }

  bool operator==(const SamplerBindStats &o) const
  {
    return calls == o.calls && sets == o.sets && nulls == o.nulls && bindslots == o.bindslots;
  }

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N samplers.

:type: List[int]
)");
  rdcarray<uint32_t> bindslots;
};

DECLARE_REFLECTION_STRUCT(SamplerBindStats);

DOCUMENT(R"(
ResourceBindStats()
ResourceBindStats(other: ResourceBindStats)

Contains the statistics for resource binds in a frame.
)");
struct ResourceBindStats
{
  DOCUMENT("");
  ResourceBindStats() = default;
  ResourceBindStats(const ResourceBindStats &) = default;
  ResourceBindStats &operator=(const ResourceBindStats &) = default;
  bool operator<(const ResourceBindStats &o) const
  {
    if(!(calls == o.calls))
      return calls < o.calls;
    if(!(sets == o.sets))
      return sets < o.sets;
    if(!(nulls == o.nulls))
      return nulls < o.nulls;
    if(!(types == o.types))
      return types < o.types;
    return bindslots < o.bindslots;
  }

  bool operator==(const ResourceBindStats &o) const
  {
    return calls == o.calls && sets == o.sets && nulls == o.nulls && types == o.types &&
           bindslots == o.bindslots;
  }

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(A list with one element for each type in :class:`TextureType`.

The Nth element contains the number of times a resource of that type was bound.

:type: List[int]
)");
  rdcarray<uint32_t> types;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N resources.

:type: List[int]
)");
  rdcarray<uint32_t> bindslots;
};

DECLARE_REFLECTION_STRUCT(ResourceBindStats);

DOCUMENT(R"(
ResourceUpdateStats()
ResourceUpdateStats(other: ResourceUpdateStats)

Contains the statistics for resource updates in a frame.

.. data:: BucketType

  The type of buckets being used. See :class:`BucketRecordType`.

.. data:: BucketCount

  How many buckets there are in the arrays.
)");
struct ResourceUpdateStats
{
  DOCUMENT("");
  ResourceUpdateStats() = default;
  ResourceUpdateStats(const ResourceUpdateStats &) = default;
  ResourceUpdateStats &operator=(const ResourceUpdateStats &) = default;

  static const BucketRecordType BucketType = BucketRecordType::Pow2;
  static const size_t BucketCount = 31;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many of :data:`calls` were mapped pointers written by the CPU.

:type: int
)");
  uint32_t clients = 0;

  DOCUMENT(R"(How many of :data:`calls` were batched updates written in the command queue.

:type: int
)");
  uint32_t servers = 0;

  DOCUMENT(R"(A list with one element for each type in :class:`TextureType`.

The Nth element contains the number of times a resource of that type was updated.

:type: List[int]
)");
  rdcarray<uint32_t> types;

  DOCUMENT(R"(A :class:`bucketed <BucketType>` list over the number of bytes in the update.

:type: List[int]
)");
  rdcarray<uint32_t> sizes;
};

DECLARE_REFLECTION_STRUCT(ResourceUpdateStats);

DOCUMENT(R"(
DrawcallStats()
DrawcallStats(other: DrawcallStats)

Contains the statistics for draws in a frame.

.. data:: BucketType

  The type of buckets being used. See :class:`BucketRecordType`.

.. data:: BucketSize

  How many elements each bucket contains.

.. data:: BucketCount

  How many buckets there are in the arrays.
)");
struct DrawcallStats
{
  DOCUMENT("");
  DrawcallStats() = default;
  DrawcallStats(const DrawcallStats &) = default;
  DrawcallStats &operator=(const DrawcallStats &) = default;

  static const BucketRecordType BucketType = BucketRecordType::Linear;
  static const size_t BucketSize = 1;
  static const size_t BucketCount = 16;

  DOCUMENT(R"(How many draw calls were made.

:type: int
)");
  uint32_t calls = 0;
  DOCUMENT(R"(How many of :data:`calls` were instanced.

:type: int
)");
  uint32_t instanced = 0;
  DOCUMENT(R"(How many of :data:`calls` were indirect.

:type: int
)");
  uint32_t indirect = 0;

  DOCUMENT(R"(A :class:`bucketed <BucketType>` list over the number of instances in the draw.
      
:type: List[int]
)");
  rdcarray<uint32_t> counts;
};

DECLARE_REFLECTION_STRUCT(DrawcallStats);

DOCUMENT(R"(
DispatchStats()
DispatchStats(other: DispatchStats)

Contains the statistics for compute dispatches in a frame.
)");
struct DispatchStats
{
  DOCUMENT("");
  DispatchStats() = default;
  DispatchStats(const DispatchStats &) = default;
  DispatchStats &operator=(const DispatchStats &) = default;

  DOCUMENT(R"(How many dispatch calls were made.

:type: int
)");
  uint32_t calls;

  DOCUMENT(R"(How many of :data:`calls` were indirect.

:type: int
)");
  uint32_t indirect;
};

DECLARE_REFLECTION_STRUCT(DispatchStats);

DOCUMENT(R"(
IndexBindStats()
IndexBindStats(other: IndexBindStats)

Contains the statistics for index buffer binds in a frame.
)");
struct IndexBindStats
{
  DOCUMENT("");
  IndexBindStats() = default;
  IndexBindStats(const IndexBindStats &) = default;
  IndexBindStats &operator=(const IndexBindStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls;
};

DECLARE_REFLECTION_STRUCT(IndexBindStats);

DOCUMENT(R"(
VertexBindStats()
VertexBindStats(other: VertexBindStats)

Contains the statistics for vertex buffer binds in a frame.
)");
struct VertexBindStats
{
  DOCUMENT("");
  VertexBindStats() = default;
  VertexBindStats(const VertexBindStats &) = default;
  VertexBindStats &operator=(const VertexBindStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N vertex buffers.

:type: List[int]
)");
  rdcarray<uint32_t> bindslots;
};

DECLARE_REFLECTION_STRUCT(VertexBindStats);

DOCUMENT(R"(
LayoutBindStats()
LayoutBindStats(other: LayoutBindStats)

Contains the statistics for vertex layout binds in a frame.
)");
struct LayoutBindStats
{
  DOCUMENT("");
  LayoutBindStats() = default;
  LayoutBindStats(const LayoutBindStats &) = default;
  LayoutBindStats &operator=(const LayoutBindStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls;
};

DECLARE_REFLECTION_STRUCT(LayoutBindStats);

DOCUMENT(R"(
ShaderChangeStats()
ShaderChangeStats(other: ShaderChangeStats)

Contains the statistics for shader binds in a frame.
)");
struct ShaderChangeStats
{
  DOCUMENT("");
  ShaderChangeStats() = default;
  ShaderChangeStats(const ShaderChangeStats &) = default;
  ShaderChangeStats &operator=(const ShaderChangeStats &) = default;
  bool operator<(const ShaderChangeStats &o) const
  {
    if(!(calls == o.calls))
      return calls < o.calls;
    if(!(sets == o.sets))
      return sets < o.sets;
    if(!(nulls == o.nulls))
      return nulls < o.nulls;
    return redundants < o.redundants;
  }

  bool operator==(const ShaderChangeStats &o) const
  {
    return calls == o.calls && sets == o.sets && nulls == o.nulls && redundants == o.redundants;
  }

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(How many calls made no change due to the existing bind being identical.

:type: int
)");
  uint32_t redundants = 0;
};

DECLARE_REFLECTION_STRUCT(ShaderChangeStats);

DOCUMENT(R"(
BlendStats()
BlendStats(other: BlendStats)

Contains the statistics for blend state binds in a frame.
)");
struct BlendStats
{
  DOCUMENT("");
  BlendStats() = default;
  BlendStats(const BlendStats &) = default;
  BlendStats &operator=(const BlendStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(How many calls made no change due to the existing bind being identical.

:type: int
)");
  uint32_t redundants = 0;
};

DECLARE_REFLECTION_STRUCT(BlendStats);

DOCUMENT(R"(
DepthStencilStats()
DepthStencilStats(other: DepthStencilStats)

Contains the statistics for depth stencil state binds in a frame.
)");
struct DepthStencilStats
{
  DOCUMENT("");
  DepthStencilStats() = default;
  DepthStencilStats(const DepthStencilStats &) = default;
  DepthStencilStats &operator=(const DepthStencilStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(How many calls made no change due to the existing bind being identical.

:type: int
)");
  uint32_t redundants = 0;
};

DECLARE_REFLECTION_STRUCT(DepthStencilStats);

DOCUMENT(R"(
RasterizationStats()
RasterizationStats(other: RasterizationStats)

Contains the statistics for rasterizer state binds in a frame.
)");
struct RasterizationStats
{
  DOCUMENT("");
  RasterizationStats() = default;
  RasterizationStats(const RasterizationStats &) = default;
  RasterizationStats &operator=(const RasterizationStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(How many calls made no change due to the existing bind being identical.

:type: int
)");
  uint32_t redundants = 0;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N viewports.
    
:type: List[int]
)");
  rdcarray<uint32_t> viewports;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N scissor rects.
    
:type: List[int]
)");
  rdcarray<uint32_t> rects;
};

DECLARE_REFLECTION_STRUCT(RasterizationStats);

DOCUMENT(R"(
OutputTargetStats()
OutputTargetStats(other: OutputTargetStats)

Contains the statistics for output merger or UAV binds in a frame.
)");
struct OutputTargetStats
{
  DOCUMENT("");
  OutputTargetStats() = default;
  OutputTargetStats(const OutputTargetStats &) = default;
  OutputTargetStats &operator=(const OutputTargetStats &) = default;

  DOCUMENT(R"(How many function calls were made.

:type: int
)");
  uint32_t calls = 0;

  DOCUMENT(R"(How many objects were bound.

:type: int
)");
  uint32_t sets = 0;

  DOCUMENT(R"(How many objects were unbound.

:type: int
)");
  uint32_t nulls = 0;

  DOCUMENT(R"(A list where the Nth element contains the number of calls that bound N targets.

:type: List[int]
)");
  rdcarray<uint32_t> bindslots;
};

DECLARE_REFLECTION_STRUCT(OutputTargetStats);

DOCUMENT(R"(
FrameStatistics()
FrameStatistics(other: FrameStatistics)

Contains all the available statistics about the captured frame.

Currently this information is only available on D3D11 and is fairly API-centric.
)");
struct FrameStatistics
{
  DOCUMENT("");
  FrameStatistics()
  {
    constants.resize(ENUM_ARRAY_SIZE(ShaderStage));
    samplers.resize(ENUM_ARRAY_SIZE(ShaderStage));
    resources.resize(ENUM_ARRAY_SIZE(ShaderStage));
    shaders.resize(ENUM_ARRAY_SIZE(ShaderStage));
  }
  FrameStatistics(const FrameStatistics &) = default;
  FrameStatistics &operator=(const FrameStatistics &) = default;

  DOCUMENT(R"(``True`` if the statistics in this structure are valid.

:type: bool
)");
  bool recorded = false;

  DOCUMENT(R"(A list of constant buffer bind statistics, one per each :class:`stage <ShaderStage>`.
  
:type: List[ConstantBindStats]
)");
  rdcarray<ConstantBindStats> constants;

  DOCUMENT(R"(A list of sampler bind statistics, one per each :class:`stage <ShaderStage>`.
  
:type: List[SamplerBindStats]
)");
  rdcarray<SamplerBindStats> samplers;

  DOCUMENT(R"(A list of resource bind statistics, one per each :class:`stage <ShaderStage>`.
  
:type: List[ResourceBindStats]
)");
  rdcarray<ResourceBindStats> resources;

  DOCUMENT(R"(Information about resource contents updates.
  
:type: ResourceUpdateStats
)");
  ResourceUpdateStats updates = {};

  DOCUMENT(R"(Information about drawcalls.
  
:type: DrawcallStats
)");
  DrawcallStats draws = {};

  DOCUMENT(R"(Information about compute dispatches.
  
:type: DispatchStats
)");
  DispatchStats dispatches = {};

  DOCUMENT(R"(Information about index buffer binds.
  
:type: IndexBindStats
)");
  IndexBindStats indices = {};

  DOCUMENT(R"(Information about vertex buffer binds.
  
:type: VertexBindStats
)");
  VertexBindStats vertices = {};

  DOCUMENT(R"(Information about vertex layout binds.
  
:type: LayoutBindStats
)");
  LayoutBindStats layouts = {};

  DOCUMENT(R"(A list of shader bind statistics, one per each :class:`stage <ShaderStage>`.
  
:type: List[ShaderChangeStats]
)");
  rdcarray<ShaderChangeStats> shaders;

  DOCUMENT(R"(Information about blend state binds.
  
:type: BlendStats
)");
  BlendStats blends = {};

  DOCUMENT(R"(Information about depth-stencil state binds.
  
:type: DepthStencilStats
)");
  DepthStencilStats depths = {};

  DOCUMENT(R"(Information about rasterizer state binds.
  
:type: RasterizationStats
)");
  RasterizationStats rasters = {};

  DOCUMENT(R"(Information about output merger and UAV binds.
  
:type: OutputTargetStats
)");
  OutputTargetStats outputs = {};
};

DECLARE_REFLECTION_STRUCT(FrameStatistics);

DOCUMENT(R"(
FrameDescription()
FrameDescription(other: FrameDescription)

Contains frame-level global information

.. data:: NoFrameNumber

  No frame number is available.
)");
struct FrameDescription
{
  DOCUMENT("");
  FrameDescription()
      : frameNumber(0),
        fileOffset(0),
        uncompressedFileSize(0),
        compressedFileSize(0),
        persistentSize(0),
        initDataSize(0),
        captureTime(0)
  {
  }
  FrameDescription(const FrameDescription &) = default;
  FrameDescription &operator=(const FrameDescription &) = default;

  DOCUMENT(R"(Starting from frame #1 defined as the time from application startup to first present,
this counts the frame number when the capture was made.

.. note:: This value is only accurate if the capture was triggered through the default mechanism, if
  it was triggered from the application API it doesn't correspond to anything and will be set to
  :data:`NoFrameNumber`.

:type: int
)");
  uint32_t frameNumber;

  DOCUMENT(R"(The offset into the file of the start of the frame.

.. note:: Similarly to :data:`APIEvent.fileOffset` this should only be used as a relative measure,
  as it is not a literal number of bytes from the start of the file on disk.

:type: int
)");
  uint64_t fileOffset;

  DOCUMENT(R"(The total file size of the whole capture in bytes, after decompression.

:type: int
)");
  uint64_t uncompressedFileSize;

  DOCUMENT(R"(The total file size of the whole capture in bytes, before decompression.

:type: int
)");
  uint64_t compressedFileSize;

  DOCUMENT(R"(The byte size of the section of the file that must be kept in memory persistently.

:type: int
)");
  uint64_t persistentSize;

  DOCUMENT(R"(The byte size of the section of the file that contains frame-initial contents.

:type: int
)");
  uint64_t initDataSize;

  DOCUMENT(R"(The time when the capture was created, as a unix timestamp in UTC.

:type: int
)");
  uint64_t captureTime;

  DOCUMENT(R"(The frame statistics.

:type: FrameStatistics
)");
  FrameStatistics stats;

  DOCUMENT(R"(The debug messages that are not associated with any particular event.

:type: List[DebugMessage]
)");
  rdcarray<DebugMessage> debugMessages;

  DOCUMENT(R"(Whether or not the capture contains any annotations.

:type: bool
)");
  bool containsAnnotations = false;

  static const uint32_t NoFrameNumber = ~0U;
};

DECLARE_REFLECTION_STRUCT(FrameDescription);

DOCUMENT(R"(
EventUsage()
EventUsage(other: EventUsage)
EventUsage(eventId: int, usage: ResourceUsage)

Describes a particular use of a resource at a specific :data:`eventId <APIEvent.eventId>`.
)");
struct EventUsage
{
  DOCUMENT("");
  EventUsage() : eventId(0), usage(ResourceUsage::Unused) {}
  EventUsage(const EventUsage &) = default;
  EventUsage(uint32_t e, ResourceUsage u) : eventId(e), usage(u) {}
  EventUsage &operator=(const EventUsage &) = default;
  bool operator<(const EventUsage &o) const
  {
    if(!(eventId == o.eventId))
      return eventId < o.eventId;
    return usage < o.usage;
  }

  bool operator==(const EventUsage &o) const { return eventId == o.eventId && usage == o.usage; }

  DOCUMENT(R"(The :data:`eventId <APIEvent.eventId>` where this usage happened.

:type: int
)");
  uint32_t eventId;

  DOCUMENT(R"(The :class:`ResourceUsage` in question.

:type: ResourceUsage
)");
  ResourceUsage usage;
};

DECLARE_REFLECTION_STRUCT(EventUsage);

DOCUMENT(R"(
Subresource()
Subresource(other: Subresource)
Subresource(mip: int = 0, slice: int = 0, sample: int = 0)

Specifies a subresource within a texture.
)");
struct Subresource
{
  DOCUMENT("");
  Subresource(uint32_t mip = 0, uint32_t slice = 0, uint32_t sample = 0)
      : mip(mip), slice(slice), sample(sample)
  {
  }
  Subresource(const Subresource &) = default;
  Subresource &operator=(const Subresource &) = default;

  bool operator==(const Subresource &o) const
  {
    return mip == o.mip && slice == o.slice && sample == o.sample;
  }
  bool operator!=(const Subresource &o) const { return !(*this == o); }
  bool operator<(const Subresource &o) const
  {
    if(!(mip == o.mip))
      return mip < o.mip;
    if(!(slice == o.slice))
      return slice < o.slice;
    if(!(sample == o.sample))
      return sample < o.sample;
    return false;
  }

  DOCUMENT(R"(The mip level in the texture.

:type: int
)");
  uint32_t mip;
  DOCUMENT(R"(The slice within the texture. For array textures this is an array slice. For 3D textures
when a single depth slice can be referred to this refers to that depth slice. In some cases a 3D
texture may not allow referring to a single depth slice - see where the Subresource is used.

.. note::
  Cubemaps are simply 2D array textures with a special meaning, so the faces of a cubemap are the 2D
  array slices in the standard order: X+, X-, Y+, Y-, Z+, Z-. Cubemap arrays are 2D arrays with
  ``6 * N`` faces, where each cubemap within the array takes up 6 slices in the above order.

:type: int
)");
  uint32_t slice;
  DOCUMENT(R"(The sample in a multisampled texture.

:type: int
)");
  uint32_t sample;
};

DECLARE_REFLECTION_STRUCT(Subresource);

DOCUMENT(R"(
ActionDescription()
ActionDescription(other: ActionDescription)

Describes the properties of an action.

An action is a call such as a draw, a compute dispatch, clears, copies, resolves, etc. Any GPU event
which may have deliberate visible side-effects to application-visible memory, typically resources
such as textures and buffers. It also includes markers, which provide a user-generated annotation of
events and actions.
)");
struct ActionDescription
{
  DOCUMENT("");
  ActionDescription() = default;
  ActionDescription(const ActionDescription &) = default;
  ActionDescription &operator=(const ActionDescription &) = default;

  DOCUMENT(R"(Returns whether or not this action corresponds to a fake marker added by
:meth:`ReplayController.AddFakeMarkers`.

Such actions may break expectations of event IDs and action IDs, so it is recommended to avoid
processing them wherever possible.

:return: Returns whether or not this action is a fake marker.
:rtype: bool
)");
  bool IsFakeMarker() const
  {
    return events.size() == 1 && events[0].chunkIndex == APIEvent::NoChunk;
  }

  DOCUMENT(R"(Returns the name for this action, either from its custom name (see :data:`customName`)
or from the matching chunk in the structured data passed in.

:param SDFile structuredFile: The structured data file for the capture this action is from.
:return: Returns the best available name for this action.
:rtype: str
)");
  rdcstr GetName(const SDFile &structuredFile) const
  {
    if(!customName.empty())
      return customName;

    // if we have events, the last one is the one for this action. Return the corresponding chunk
    // name
    if(events.size() >= 1)
    {
      const uint32_t chunkIndex = events.back().chunkIndex;

      if(chunkIndex < structuredFile.chunks.size())
      {
        rdcstr ret = structuredFile.chunks[chunkIndex]->name;
        ret += "()";
        return ret;
      }
    }

    return rdcstr();
  }

  DOCUMENT("");
  bool operator==(const ActionDescription &o) const { return eventId == o.eventId; }
  bool operator<(const ActionDescription &o) const { return eventId < o.eventId; }
  DOCUMENT(R"(The :data:`eventId <APIEvent.eventId>` that actually produced the action.

:type: int
)");
  uint32_t eventId = 0;
  DOCUMENT(R"(A 1-based index of this action relative to other actions.

:type: int
)");
  uint32_t actionId = 0;

  DOCUMENT(R"(The custom name of this action.

For markers this will be a user-provided string. In most other cases this will be empty, and the
name can be generated using structured data. The last listed event in :data:`events` will correspond
to the event for the overall action, and its chunk will contain a name and any parameters.

Some actions will have a custom name generated for e.g. reading back and directly displaying
indirect parameters or render pass parameters.

:type: str
)");
  rdcstr customName;

  DOCUMENT(R"(A set of :class:`ActionFlags` properties describing what kind of action this is.

:type: ActionFlags
)");
  ActionFlags flags = ActionFlags::NoFlags;

  DOCUMENT(R"(A RGBA color specified by a debug marker call.

:type: FloatVector
)");
  FloatVector markerColor;

  DOCUMENT(R"(The number of indices or vertices as appropriate for a draw action. 0 if not used.

:type: int
)");
  uint32_t numIndices = 0;

  DOCUMENT(R"(The number of instances for a draw action. 0 if not used.

:type: int
)");
  uint32_t numInstances = 0;

  DOCUMENT(R"(For indexed drawcalls, the offset added to each index after fetching.

:type: int
)");
  int32_t baseVertex = 0;

  DOCUMENT(R"(For indexed drawcalls, the first index to fetch from the index buffer.

:type: int
)");
  uint32_t indexOffset = 0;

  DOCUMENT(R"(For non-indexed drawcalls, the offset applied before looking up each vertex input.

:type: int
)");
  uint32_t vertexOffset = 0;

  DOCUMENT(R"(For instanced drawcalls, the offset applied before looking up instanced vertex inputs.

:type: int
)");
  uint32_t instanceOffset = 0;

  DOCUMENT(R"(The index of this action in an call with multiple draws, e.g. an indirect action.

0 if not part of a multi-action.

:type: int
)");
  uint32_t drawIndex = 0;

  DOCUMENT(R"(The 3D number of workgroups to dispatch in a dispatch call.

:type: Tuple[int,int,int]
)");
  rdcfixedarray<uint32_t, 3> dispatchDimension = {0, 0, 0};

  DOCUMENT(R"(The 3D size of each workgroup in threads if the call allows an override, or 0 if not.

:type: Tuple[int,int,int]
)");
  rdcfixedarray<uint32_t, 3> dispatchThreadsDimension = {0, 0, 0};

  DOCUMENT(R"(The 3D base offset of the workgroup ID if the call allows an override, or 0 if not.

:type: Tuple[int,int,int]
)");
  rdcfixedarray<uint32_t, 3> dispatchBase = {0, 0, 0};

  DOCUMENT(R"(The :class:`ResourceId` identifying the source object in a copy, resolve or blit
operation.

:type: ResourceId
)");
  ResourceId copySource;

  DOCUMENT(R"(Which part of :data:`copySource` is used.

:type: Subresource
)");
  Subresource copySourceSubresource;

  DOCUMENT(R"(The :class:`ResourceId` identifying the destination object in a copy, resolve or blit
operation.

:type: ResourceId
)");
  ResourceId copyDestination;

  DOCUMENT(R"(Which part of :data:`copyDestination` is used.

:type: Subresource
)");
  Subresource copyDestinationSubresource;

  DOCUMENT(R"(The parent of this action, or ``None`` if there is no parent for this action.

:type: Optional[ActionDescription]
)");
  const ActionDescription *parent = NULL;

  DOCUMENT(R"(The previous action in the frame, or ``None`` if this is the first action in the
frame.

:type: Optional[ActionDescription]
)");
  const ActionDescription *previousAction = NULL;
  DOCUMENT(R"(The next action in the frame, or ``None`` if this is the last action in the frame.

:type: Optional[ActionDescription]
)");
  const ActionDescription *nextAction = NULL;

  DOCUMENT(R"(An 8-tuple of the :class:`ResourceId` ids for the color outputs, which can be used
for very coarse bucketing of actions into similar passes by their outputs.

:type: Tuple[ResourceId,...]
)");
  rdcfixedarray<ResourceId, 8> outputs;
  DOCUMENT(R"(The resource used for depth output - see :data:`outputs`.

:type: ResourceId
)");
  ResourceId depthOut;

  DOCUMENT(R"(The events that happened since the previous action.

:type: List[APIEvent]
)");
  rdcarray<APIEvent> events;

  DOCUMENT(R"(The child actions below this one, if it's a marker region or multi-action.

:type: List[ActionDescription]
)");
  rdcarray<ActionDescription> children;
};

DECLARE_REFLECTION_STRUCT(ActionDescription);

DOCUMENT(R"(
APIProperties()
APIProperties(other: APIProperties)

Gives some API-specific information about the capture.
)");
struct APIProperties
{
  DOCUMENT("");
  APIProperties() = default;
  APIProperties(const APIProperties &) = default;
  APIProperties &operator=(const APIProperties &) = default;

  DOCUMENT(R"(The :class:`GraphicsAPI` of the actual log/capture.

:type: GraphicsAPI
)");
  GraphicsAPI pipelineType = GraphicsAPI::D3D11;

  DOCUMENT(R"(The :class:`GraphicsAPI` used to render the log. For remote replay this could be
different to the above, and lets the UI make decisions e.g. to flip rendering of images.

:type: GraphicsAPI
)");
  GraphicsAPI localRenderer = GraphicsAPI::D3D11;

  DOCUMENT(R"(The :class:`GPUVendor` of the active GPU being used.

:type: GPUVendor
)");
  GPUVendor vendor = GPUVendor::Unknown;

  DOCUMENT(R"(``True`` if the capture is being replayed over a remote connection.

:type: bool
)");
  bool remoteReplay = false;

  DOCUMENT(R"(``True`` if the capture was loaded successfully but running in a degraded mode - e.g.
with software rendering, or with some functionality disabled due to lack of support.

:type: bool
)");
  bool degraded = false;

  DOCUMENT(R"(``True`` if the API supports shader debugging.

:type: bool
)");
  bool shaderDebugging = false;

  DOCUMENT(R"(``True`` if the API supports viewing pixel history.

:type: bool
)");
  bool pixelHistory = false;

  DOCUMENT(R"(``True`` if the driver and system are configured to allow creating RGP captures.

:type: bool
)");
  bool rgpCapture = false;

#if !defined(SWIG)
  // flags about edge-case parts of the APIs that might be used in the capture.
  bool ShaderLinkage = false;
  bool YUVTextures = false;
  bool SparseResources = false;
  bool MultiGPU = false;
  bool D3D12Bundle = false;
  bool DXILShaders = false;
#endif
};

DECLARE_REFLECTION_STRUCT(APIProperties);

DOCUMENT(R"(
DriverInformation()
DriverInformation(other: DriverInformation)

Gives information about the driver for this API.
)");
struct DriverInformation
{
  DOCUMENT("");
  DriverInformation() = default;
  DriverInformation(const DriverInformation &) = default;
  DriverInformation &operator=(const DriverInformation &) = default;

  DOCUMENT(R"(The :class:`GPUVendor` that provides this driver

:type: GPUVendor
)");
  GPUVendor vendor;

  DOCUMENT(R"(The version string for the driver

:type: str
)");
  char version[128];
};

DECLARE_REFLECTION_STRUCT(DriverInformation);

DOCUMENT(R"(
Uuid()
Uuid(other: Uuid)
Uuid(word1: int, word2: int, word3: int, word4: int)

A 128-bit UUID.
)");
struct Uuid
{
  DOCUMENT("");
  Uuid(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
  {
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
  }

  Uuid() { words[0] = words[1] = words[2] = words[3] = 0; }
  Uuid(const Uuid &) = default;
  Uuid &operator=(const Uuid &) = default;

  DOCUMENT("Compares two ``Uuid`` objects for less-than.");
  bool operator<(const Uuid &rhs) const { return words < rhs.words; }
  DOCUMENT("Compares two ``Uuid`` objects for equality.");
  bool operator==(const Uuid &rhs) const { return words == rhs.words; }
  DOCUMENT(R"(The UUID bytes as a tuple of four 32-bit integers.

:type: Tuple[int,int,int,int]
)")
  rdcfixedarray<uint32_t, 4> words;
};

DECLARE_REFLECTION_STRUCT(Uuid);

DOCUMENT(R"(
CounterDescription()
CounterDescription(other: CounterDescription)

Describes a GPU counter's purpose and result value.
)");
struct CounterDescription
{
  DOCUMENT("");
  CounterDescription() = default;
  CounterDescription(const CounterDescription &) = default;
  CounterDescription &operator=(const CounterDescription &) = default;

  DOCUMENT(R"(The :class:`GPUCounter` this counter represents.

.. note:: This is stored as an ``int`` not a :class:`GPUCounter` to allow for values that may not
  correspond to any of the predefined values if it's a hardware-specific counter value.

:type: int
)");
// for SWIG we pretend this is just an int, because Python can't handle enums with a value other
// than one of the pre-defined values
#if defined(SWIG) || defined(SWIGPYTHON)
  uint32_t counter;
#else
  GPUCounter counter;
#endif

  DOCUMENT(R"(A short human-readable name for the counter.

:type: str
)");
  rdcstr name;

  DOCUMENT(R"(The counter category. Can be empty for uncategorized counters.

:type: str
)");
  rdcstr category;

  DOCUMENT(R"(If available, a longer human-readable description of the value this counter measures.

:type: str
)");
  rdcstr description;

  DOCUMENT(R"(The :class:`type of value <CompType>` returned by this counter.

:type: CompType
)");
  CompType resultType;

  DOCUMENT(R"(The number of bytes in the resulting value.

:type: int
)");
  uint32_t resultByteWidth;

  DOCUMENT(R"(The :class:`CounterUnit` for the result value.

:type: CounterUnit
)");
  CounterUnit unit;

  DOCUMENT(R"(The unique identifier for this counter that will not change across drivers or replays.

:type: Uuid
)");
  Uuid uuid;
};

DECLARE_REFLECTION_STRUCT(CounterDescription);

DOCUMENT(R"(
CounterValue()
CounterValue(other: CounterValue)

A resulting value from a GPU counter. Only one member is valid, see
:class:`CounterDescription`.
)");
union CounterValue
{
  DOCUMENT(R"(A ``float`` value.

:type: float
)");
  float f;
  DOCUMENT(R"(A ``double`` value.

:type: float
)");
  double d;
  DOCUMENT(R"(A 32-bit unsigned integer.

:type: int
)");
  uint32_t u32;
  DOCUMENT(R"(A 64-bit unsigned integer.

:type: int
)");
  uint64_t u64;
};

DECLARE_REFLECTION_STRUCT(CounterValue);

DOCUMENT(R"(
CounterResult()
CounterResult(other: CounterResult)
CounterResult(eventId: int, counter: GPUCounter, data: float)
CounterResult(eventId: int, counter: GPUCounter, data: int)

The resulting value from a counter at an event.
)");
struct CounterResult
{
#if defined(SWIG) || defined(SWIGPYTHON)
  CounterResult() : eventId(0), counter(uint32_t(GPUCounter::EventGPUDuration)) { value.u64 = 0; }
  CounterResult(const CounterResult &) = default;
  CounterResult(uint32_t e, GPUCounter c, float data) : eventId(e), counter(uint32_t(c))
  {
    value.f = data;
  }
  CounterResult(uint32_t e, GPUCounter c, double data) : eventId(e), counter(uint32_t(c))
  {
    value.d = data;
  }
  CounterResult(uint32_t e, GPUCounter c, uint32_t data) : eventId(e), counter(uint32_t(c))
  {
    value.u32 = data;
  }
  CounterResult(uint32_t e, GPUCounter c, uint64_t data) : eventId(e), counter(uint32_t(c))
  {
    value.u64 = data;
  }
#else
  CounterResult() : eventId(0), counter(GPUCounter::EventGPUDuration) { value.u64 = 0; }
  CounterResult(const CounterResult &) = default;
  CounterResult(uint32_t e, GPUCounter c, float data) : eventId(e), counter(c) { value.f = data; }
  CounterResult(uint32_t e, GPUCounter c, double data) : eventId(e), counter(c) { value.d = data; }
  CounterResult(uint32_t e, GPUCounter c, uint32_t data) : eventId(e), counter(c)
  {
    value.u32 = data;
  }
  CounterResult(uint32_t e, GPUCounter c, uint64_t data) : eventId(e), counter(c)
  {
    value.u64 = data;
  }
#endif
  CounterResult &operator=(const CounterResult &) = default;

  DOCUMENT("Compares two ``CounterResult`` objects for less-than.");
  bool operator<(const CounterResult &o) const
  {
    if(!(eventId == o.eventId))
      return eventId < o.eventId;
    if(!(counter == o.counter))
      return counter < o.counter;

    // don't compare values, just consider equal
    return false;
  }

  DOCUMENT("Compares two ``CounterResult`` objects for equality.");
  bool operator==(const CounterResult &o) const
  {
    // don't compare values, just consider equal by eventId/counterID
    return eventId == o.eventId && counter == o.counter;
  }

  DOCUMENT(R"(The :data:`eventId <APIEvent.eventId>` that produced this value.

:type: int
)");
  uint32_t eventId;

  DOCUMENT(R"(The :data:`counter <GPUCounter>` that produced this value, stored as an int.

.. note:: This is stored as an ``int`` not a :class:`GPUCounter` to allow for values that may not
  correspond to any of the predefined values if it's a hardware-specific counter value.

:type: int
)");
// for SWIG we pretend this is just an int, because Python can't handle enums with a value other
// than one of the pre-defined values
#if defined(SWIG) || defined(SWIGPYTHON)
  uint32_t counter;
#else
  GPUCounter counter;
#endif

  DOCUMENT(R"(The value itself.

:type: CounterValue
)");
  CounterValue value;
};

DECLARE_REFLECTION_STRUCT(CounterResult);

DOCUMENT(R"(
PixelValue()
PixelValue(other: CounterValue)

The contents of an RGBA pixel.
)");
union PixelValue
{
  DOCUMENT(R"(The RGBA value interpreted as ``float``.

:type: Tuple[float, float, float, float]
)");
  rdcfixedarray<float, 4> floatValue;
  DOCUMENT(R"(The RGBA value interpreted as 32-bit unsigned integer.

:type: Tuple[int, int, int, int]
)");
  rdcfixedarray<uint32_t, 4> uintValue;
  DOCUMENT(R"(The RGBA value interpreted as 32-bit signed integer.

:type: Tuple[int, int, int, int]
)");
  rdcfixedarray<int32_t, 4> intValue;
};

DECLARE_REFLECTION_STRUCT(PixelValue);

DOCUMENT(R"(
ModificationValue()
ModificationValue(other: ModificationValue)

The value of pixel output at a particular event.
)");
struct ModificationValue
{
  DOCUMENT("");
  ModificationValue() = default;
  ModificationValue(const ModificationValue &) = default;
  ModificationValue &operator=(const ModificationValue &) = default;

  bool operator==(const ModificationValue &o) const
  {
    return !memcmp(&col, &o.col, sizeof(col)) && depth == o.depth && stencil == o.stencil;
  }
  bool operator<(const ModificationValue &o) const
  {
    if(memcmp(&col, &o.col, sizeof(col)) < 0)
      return true;
    if(!(depth == o.depth))
      return depth < o.depth;
    if(!(stencil == o.stencil))
      return stencil < o.stencil;
    return false;
  }
  DOCUMENT(R"(The color value.

If the modifications are for a color target, the contents will all be ``0``.

:type: PixelValue
)");
  PixelValue col;

  DOCUMENT(R"(The depth value.

If depth is not available/in-use for this modification, it will be ``-1.0``.

:type: float
)");
  float depth;

  DOCUMENT(R"(The stencil value.

If stencil is not available for this modification, it will be negative. If stencil is not available
at all and not in use then the stencil value will be ``-1``. If stencil was in use but can't be
determined due to the pixel history implementation using stencil for its own purposes, the value
will be ``-2``. This will only happen when looking at multiple modifications from the same event.

:type: int
)");
  int32_t stencil;

  DOCUMENT(R"(
:return: Returns whether or not this modification value is valid.
:rtype: bool
)");
  bool IsValid() const { return col.uintValue[0] != 0xdeadbeef || col.uintValue[1] != 0xdeadf00d; }
  DOCUMENT("Sets this modification value to be invalid.");
  void SetInvalid()
  {
    col.uintValue[0] = 0xdeadbeef;
    col.uintValue[1] = 0xdeadf00d;
  }
};

DECLARE_REFLECTION_STRUCT(ModificationValue);

DOCUMENT(R"(
PixelModification()
PixelModification(other: PixelModification)

An attempt to modify a pixel by a particular event.
)");
struct PixelModification
{
  DOCUMENT("");
  PixelModification() = default;
  PixelModification(const PixelModification &) = default;
  PixelModification &operator=(const PixelModification &) = default;

  bool operator==(const PixelModification &o) const
  {
    return eventId == o.eventId && directShaderWrite == o.directShaderWrite &&
           rasterDiscard == o.rasterDiscard && unboundPS == o.unboundPS &&
           fragIndex == o.fragIndex && primitiveID == o.primitiveID && preMod == o.preMod &&
           shaderOut == o.shaderOut && postMod == o.postMod && sampleMasked == o.sampleMasked &&
           backfaceCulled == o.backfaceCulled && depthClipped == o.depthClipped &&
           depthBoundsFailed == o.depthBoundsFailed && viewClipped == o.viewClipped &&
           scissorClipped == o.scissorClipped && shaderDiscarded == o.shaderDiscarded &&
           depthTestFailed == o.depthTestFailed && stencilTestFailed == o.stencilTestFailed;
  }
  bool operator<(const PixelModification &o) const
  {
    if(!(eventId == o.eventId))
      return eventId < o.eventId;
    if(!(directShaderWrite == o.directShaderWrite))
      return directShaderWrite < o.directShaderWrite;
    if(!(rasterDiscard == o.rasterDiscard))
      return rasterDiscard < o.rasterDiscard;
    if(!(unboundPS == o.unboundPS))
      return unboundPS < o.unboundPS;
    if(!(fragIndex == o.fragIndex))
      return fragIndex < o.fragIndex;
    if(!(primitiveID == o.primitiveID))
      return primitiveID < o.primitiveID;
    if(!(preMod == o.preMod))
      return preMod < o.preMod;
    if(!(shaderOut == o.shaderOut))
      return shaderOut < o.shaderOut;
    if(!(postMod == o.postMod))
      return postMod < o.postMod;
    if(!(sampleMasked == o.sampleMasked))
      return sampleMasked < o.sampleMasked;
    if(!(backfaceCulled == o.backfaceCulled))
      return backfaceCulled < o.backfaceCulled;
    if(!(depthClipped == o.depthClipped))
      return depthClipped < o.depthClipped;
    if(!(depthBoundsFailed == o.depthBoundsFailed))
      return depthBoundsFailed < o.depthBoundsFailed;
    if(!(viewClipped == o.viewClipped))
      return viewClipped < o.viewClipped;
    if(!(scissorClipped == o.scissorClipped))
      return scissorClipped < o.scissorClipped;
    if(!(shaderDiscarded == o.shaderDiscarded))
      return shaderDiscarded < o.shaderDiscarded;
    if(!(depthTestFailed == o.depthTestFailed))
      return depthTestFailed < o.depthTestFailed;
    if(!(stencilTestFailed == o.stencilTestFailed))
      return stencilTestFailed < o.stencilTestFailed;
    return false;
  }

  DOCUMENT(R"(The :data:`eventId <APIEvent.eventId>` where the modification happened.

:type: int
)");
  uint32_t eventId;

  DOCUMENT(R"(``True`` if this event came as part of an arbitrary shader write.

:type: bool
)");
  bool directShaderWrite;

  DOCUMENT(R"(``True`` if this event had rasterization disabled.

:type: bool
)");
  bool rasterDiscard;

  DOCUMENT(R"(``True`` if no pixel shader was bound at this event. On D3D APIs this may also mean
a pixel shader exists but declares no output for the corresponding target and so is skipped.

On other APIs this is only reported if the pixel shader is entirely unbound but this means the
output may have undefined values.

:type: bool
)");
  bool unboundPS;

  DOCUMENT(R"(A 0-based index of which fragment this modification corresponds to, in the case that
multiple fragments from a single action wrote to a pixel.

:type: int
)");
  uint32_t fragIndex;

  DOCUMENT(R"(The primitive that generated this fragment.

:type: int
)");
  uint32_t primitiveID;

  DOCUMENT(R"(The value of the texture before this fragment ran.

This is valid only for the first fragment if multiple fragments in the same event write to the same
pixel.

:type: ModificationValue
)");
  ModificationValue preMod;
  DOCUMENT(R"(The value that this fragment wrote from the pixel shader.

:type: ModificationValue
)");
  ModificationValue shaderOut;
  DOCUMENT(R"(The dual source second-color value that this fragment wrote from the pixel shader.

This is valid if and only if dual-source blending is active for this event, but only the colour
values are used.

:type: ModificationValue
)");
  ModificationValue dualSourceColor;
  DOCUMENT(R"(The value of the texture after this fragment ran.

:type: ModificationValue
)");
  ModificationValue postMod;

  DOCUMENT(R"(``True`` if the sample mask eliminated this fragment.

:type: bool
)");
  bool sampleMasked;
  DOCUMENT(R"(``True`` if the backface culling test eliminated this fragment.

:type: bool
)");
  bool backfaceCulled;
  DOCUMENT(R"(``True`` if depth near/far clipping eliminated this fragment.

:type: bool
)");
  bool depthClipped;
  DOCUMENT(R"(``True`` if depth bounds clipping eliminated this fragment.

:type: bool
)");
  bool depthBoundsFailed;
  DOCUMENT(R"(``True`` if viewport clipping eliminated this fragment.

:type: bool
)");
  bool viewClipped;
  DOCUMENT(R"(``True`` if scissor clipping eliminated this fragment.

:type: bool
)");
  bool scissorClipped;
  DOCUMENT(R"(``True`` if the pixel shader executed a discard on this fragment.

:type: bool
)");
  bool shaderDiscarded;
  DOCUMENT(R"(``True`` if depth testing eliminated this fragment.

:type: bool
)");
  bool depthTestFailed;
  DOCUMENT(R"(``True`` if stencil testing eliminated this fragment.

:type: bool
)");
  bool stencilTestFailed;
  DOCUMENT(R"(``True`` if predicated rendering skipped this call.

:type: bool
)");
  bool predicationSkipped;

  DOCUMENT(R"(Determine if this fragment passed all tests and wrote to the texture.

:return: ``True`` if it passed all tests, ``False`` if it failed any.
:rtype: bool
)");
  bool Passed() const
  {
    return !sampleMasked && !backfaceCulled && !depthClipped && !depthBoundsFailed &&
           !viewClipped && !scissorClipped && !shaderDiscarded && !depthTestFailed &&
           !stencilTestFailed && !predicationSkipped;
  }

  DOCUMENT(R"(Update the depth-test failure state based on known shader output depth value and
:data:`preMod` reference value, quantised to a certain number of depth bits with epsilon.

This is primarily used internally and should not be needed to be called externally.

:param int depthBits: How many bits are in the depth buffer: 16, 24 or 32.
:param CompareFunction depthFunc: The comparison function active for the depth test
)");
  void CheckDepthTestQuantised(uint32_t depthBits, CompareFunction depthFunc)
  {
    float shadDepth = shaderOut.depth;
    const float compareDepth = preMod.depth;

    float eps = 1.2e-7f;
    if(depthBits == 24)
    {
      shadDepth = float(uint32_t(float(shadDepth * 0xffffff))) / float(0xffffff);
      eps = float(1.5f) / float(0xffffff);
    }
    else if(depthBits == 16)
    {
      shadDepth = float(uint32_t(float(shadDepth * 0xffff))) / float(0xffff);
      eps = float(1.5f) / float(0xffff);
    }

    bool passed = true;
    if(depthFunc == CompareFunction::Equal)
      passed = shadDepth > compareDepth ? ((shadDepth - compareDepth) <= eps)
                                        : ((compareDepth - shadDepth) <= eps);
    else if(depthFunc == CompareFunction::NotEqual)
      passed = shadDepth > compareDepth ? ((shadDepth - compareDepth) > eps)
                                        : ((compareDepth - shadDepth) > eps);
    else if(depthFunc == CompareFunction::Less)
      passed = (shadDepth - eps < compareDepth);
    else if(depthFunc == CompareFunction::LessEqual)
      passed = (shadDepth - eps <= compareDepth);
    else if(depthFunc == CompareFunction::Greater)
      passed = (shadDepth + eps > compareDepth);
    else if(depthFunc == CompareFunction::GreaterEqual)
      passed = (shadDepth + eps >= compareDepth);

    if(!passed)
      depthTestFailed = true;
  }
};

DECLARE_REFLECTION_STRUCT(PixelModification);

DOCUMENT(R"(
Thumbnail()
Thumbnail(other: Thumbnail)

Contains the bytes and metadata describing a thumbnail.
)");
struct Thumbnail
{
  DOCUMENT("");
  Thumbnail() = default;
  Thumbnail(const Thumbnail &) = default;
  Thumbnail &operator=(const Thumbnail &) = default;

  DOCUMENT(R"(The :class:`FileType` of the data in the thumbnail.

:type: FileType
)");
  FileType type = FileType::Raw;

  DOCUMENT(R"(The ``bytes`` byte array containing the raw data.

:type: bytes
)");
  bytebuf data;

  DOCUMENT(R"(The width of the thumbnail image.

:type: int
)");
  uint32_t width = 0;

  DOCUMENT(R"(The height of the thumbnail image.

:type: int
)");
  uint32_t height = 0;
};

DECLARE_REFLECTION_STRUCT(Thumbnail);

DOCUMENT(R"(
DebugPixelInputs()
DebugPixelInputs(other: DebugPixelInputs)

Contains the properties used to select which fragment to debug, used as an input
to :meth:`ReplayController.DebugPixel`.
)");
struct DebugPixelInputs
{
  DOCUMENT("");
  DebugPixelInputs() : sample(~0U), primitive(~0U), view(~0U) {}
  DebugPixelInputs(const DebugPixelInputs &) = default;
  DebugPixelInputs &operator=(const DebugPixelInputs &) = default;

  DOCUMENT(R"(The multi-sampled sample.

:type: int
)");
  uint32_t sample;
  DOCUMENT(R"(The primitive index.

:type: int
)");
  uint32_t primitive;
  DOCUMENT(R"(The layered or multiview rendering view index.

:type: int
)");
  uint32_t view;
};

DECLARE_REFLECTION_STRUCT(DebugPixelInputs);
