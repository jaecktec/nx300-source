/*----------------------------------------------------

Redeye API
Copyright (c) FotoNation
All rights reserved

----------------------------------------------------*/

#ifndef __RED_EYE_H__
#define __RED_EYE_H__


#ifdef  __cplusplus
extern "C" {
#endif

//
// Define the calling convention
//

#if !defined(REAPI)
#  define REAPI
#endif

#if !defined(RECALL)
#  if defined(_STDCALL_SUPPORTED)
#    define RECALL __stdcall
#  elif defined(_MSC_VER)
#    if _MSC_VER >= 800
#      define RECALL __stdcall
#    endif
#  endif
#endif

#if !defined(RECALL)
#  define RECALL
#endif

#if !defined(CCALL)
#  if defined(WIN32)
#    define CCALL __cdecl
#  else
#    define CCALL
#  endif
#endif

////////////////////////////////////////////////////////////////////
// Note:
// the following types must be defined prior to including this header file:
// INT32 and UINT32

/// Boolean data type.
/// @ingroup reApi_Callb
typedef INT32 RE_BOOL;

///////////////////////////////////////////////////////////////////////////
// Status Codes
/** @weakgroup reApi_Status
  The following constants indicate the result of an API call.
@{
**************************************************************************/

///////////////////////////////////////////////////////////////////
// RESTATUS
/**
  Type to return the status of execution of a function.
  For the possible values of status see @ref reApi_Status.
**************************************************************************/
typedef UINT32 RESTATUS;

/// No errors.
#define RE_OK                   0

/// No red eye has been found.
#define RE_NOT_FOUND            ((RESTATUS)0x40000001)

/// Unspecified error.
#define RE_GEN_ERROR            ((RESTATUS)0xC0000001)

/// Indicates that one of the arguments passed to the method was not valid.
#define RE_INVALID_PARAMETER    ((RESTATUS)0xC0000002)

/// There's not enough memory.
#define RE_NO_MEMORY            ((RESTATUS)0xC0000003)

/// The progress of a function was canceled by application.
#define RE_CANCELLED            ((RESTATUS)0xC0000004)

/// The required operation is not implemented by this build
#define RE_NOT_SUPPORTED        ((RESTATUS)0xC0000005)


/** @} end of reApi_Status */

////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////

#define IN
#define OUT
#define OPTIONAL

///////////////////////////////////////////////////////////////////////////
// Detection factor
/** @weakgroup reApi_DefDet
  The following constants specify the trade off between accurate and
  false detection.
@{
**************************************************************************/

/// All returned regions will be actual red eyes with high likelihood;
/// however the probability of loosing the red eyes is higher.
#define RE_DET_LOW          0
/// <b>Deprecated</b>. Red eye detection rate is higher; however
/// the probability of false red eye slightly increases.
#define RE_DET_MEDIUM       0x0FFF
/// <b>Deprecated</b>. This mode should be used only when
/// selection around the eyes is available; however in this case the
/// probability of false red eye is very high.
#define RE_DET_HIGH         0xFFFF

/// Detect red eyes
#define RE_DET_RED          0x01000000
/// Detect golden eyes
#define RE_DET_GOLDEN       0x02000000
/// Perform a more refined red eye detection. For optimal performance, the extra
/// info parameter containing the full resolution image should be passed to the 
/// detection function. RE_DET_HIGHQUALITY is only valid with RE_DET_RED.
/// @see ReDetectAutoEx()
#define RE_DET_HIGHQUALITY	0x04000000

/// Specifies default value.
#define RE_DET_DEFAULT      RE_DET_LOW | RE_DET_RED
/** @} end of reApi_DefDet */

///////////////////////////////////////////////////////////////////////////
// Correction factor
/** @weakgroup reApi_DefCorr
  The following constants specify the correction factor.
@{
**************************************************************************/

/// Specifies small or no changes.
#define RE_CORR_LOW         0
/// <b>Deprecated</b>. Specifies high degree of changes.
#define RE_CORR_HIGH        0xFFFF
/// Specifies default value.
#define RE_CORR_DEFAULT     0
/// <b>Deprecated</b>. Bypasses the region checking in full resolution.
/// Normally all regions detected at low resolution would be screened again at full
/// resolution, and this flag allows to bypass that checking.
#define RE_CORR_FORCE       0x00010000

/** @} end of reApi_DefCorr */

///////////////////////////////////////////////////////////////////////////
// Image format constants
//
/** @weakgroup reApi_Fmt
  The following constants specify various image formats used in the API.
@{
*/
enum {

    /** unknown format - shouldn't be used */
    RE_FMT_UNKNOWN = 0,

    /**
      YUV 4:2:2 - the format is 32 bits per two consecutive pixels;
      8 bits each are used for luminance (Y) and chrominance (U,V) components.
      The chrominance data is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>U<sub>01</sub></td>
        <td>V<sub>01</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>U<sub>23</sub></td>
        <td>V<sub>23</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_YYUV,

    /**
      24 bit RGB - the format is 24 bits per pixel; 8 bits each are used
      for the red, green, and blue components.
      <table> <tr>
        <td>B<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>R<sub>0</sub></td>
        <td>B<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>R<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_RGB24,

    /**
      32 bit RGB - the format is 32 bits per pixel; 8 bits each are used
      for the red, green, and blue components. The remaining 8 bits are not used.
      <table> <tr>
        <td>B<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>R<sub>0</sub></td>
        <td>unused</td>
        <td>B<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>R<sub>1</sub></td>
        <td>unused</td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_RGB32,

    /**
      32 bit ARGB - the format is 32 bits per pixel; 8 bits each are used
      for the alpha, red, green, and blue components.
      <table> <tr>
        <td>B<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>R<sub>0</sub></td>
        <td>A<sub>0</sub></td>
        <td>B<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>R<sub>1</sub></td>
        <td>A<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_ARGB32,

    /**
      24 bit RGB - the format is 24 bits per pixel; 8 bits each are used
      for the red, green, and blue components.
      <table> <tr>
        <td>R<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>B<sub>0</sub></td>
        <td>R<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>B<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_BGR24,

    /**
      YUV 4:4:4 - the format is 24 bits per pixel; 8 bits each are used
      for luminance (Y) and chrominance (U,V) components. The chrominance data
      is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>U<sub>0</sub></td>
        <td>V<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>U<sub>1</sub></td>
        <td>V<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_YUV,

    /**
      48 bit RGB - the format is 48 bits per pixel; 16 bits each are used
      for the red, green, and blue components.
      <table> <tr>
        <td>R<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>B<sub>0</sub></td>
        <td>R<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>B<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_BGR48,

    /**
      32 bit ARGB - the format is 32 bits per pixel; 8 bits each are used
      for the alpha, red, green, and blue components.
      <table> <tr>
        <td>A<sub>0</sub></td>
        <td>R<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>B<sub>0</sub></td>
        <td>A<sub>1</sub></td>
        <td>R<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>B<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_BGRA32,

    /**
      YUV 4:2:2 - the format is 32 bits per two consecutive pixels;
      8 bits each are used for luminance (Y) and chrominance (U,V) components.
      The chrominance data is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>U<sub>01</sub></td>
        <td>Y<sub>1</sub></td>
        <td>V<sub>01</sub></td>
        <td>Y<sub>2</sub></td>
        <td>U<sub>23</sub></td>
        <td>Y<sub>3</sub></td>
        <td>V<sub>23</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_YUYV,

    /**
      YUV 4:2:2 - the format is 32 bits per two consecutive pixels;
      8 bits each are used for luminance (Y) and chrominance (U,V) components.
      The chrominance data is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>1</sub></td>
        <td>V<sub>01</sub></td>
        <td>Y<sub>0</sub></td>
        <td>U<sub>01</sub></td>
        <td>Y<sub>3</sub></td>
        <td>V<sub>23</sub></td>
        <td>Y<sub>2</sub></td>
        <td>U<sub>23</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_YVYU,

    /**
      YUV 4:2:2 - the format is 32 bits per two consecutive pixels;
      8 bits each are used for luminance (Y) and chrominance (U,V) components.
      The chrominance data is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>U<sub>01</sub></td>
        <td>Y<sub>0</sub></td>
        <td>V<sub>01</sub></td>
        <td>Y<sub>1</sub></td>
        <td>U<sub>23</sub></td>
        <td>Y<sub>2</sub></td>
        <td>V<sub>23</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_UYVY,

    /**
      Planar RGB - the red, green, and blue components are stored in separate
      8-bit sample planes.
      <table> <tr>
        <td>R<sub>0</sub></td>
        <td>R<sub>1</sub></td>
        <td>...</td>
        <td>R<sub>n</sub></td>
      </tr> <tr>
        <td>G<sub>0</sub></td>
        <td>G<sub>1</sub></td>
        <td>...</td>
        <td>G<sub>n</sub></td>
      </tr> <tr>
        <td>B<sub>0</sub></td>
        <td>B<sub>1</sub></td>
        <td>...</td>
        <td>B<sub>n</sub></td>
      </tr> </table> */
    RE_FMT_RGBP,

    /**
      Planar YUV 4:2:2 - the luminance (Y) and chrominance (U,V) components
      are stored in three separate 8-bit sample planes. The chrominance data
      is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
        <td>Y<sub>n</sub></td>
      </tr> <tr>
        <td>U<sub>01</sub></td>
        <td>U<sub>23</sub></td>
        <td>U<sub>45</sub></td>
        <td>U<sub>67</sub></td>
        <td>...</td>
        <td>U<sub>n-1,n</sub></td>
      </tr> <tr>
        <td>V<sub>01</sub></td>
        <td>V<sub>23</sub></td>
        <td>V<sub>45</sub></td>
        <td>V<sub>67</sub></td>
        <td>...</td>
        <td>V<sub>n-1,n</sub></td>
      </tr> </table> */
    RE_FMT_YUV_422P,

    /**
      YUV 4:2:0 - the format is line-interleaved; for every two lines of Y values
      there is one line of U,V values; 8 bits each are used for luminance (Y)
      and chrominance (U,V) components. The chrominance data is encoded in offset
      binary code (0, 255).
      <table> <tr>
        <td>line 0:</td>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
      </tr> <tr>
        <td>line 0 & 1:</td>
        <td>U<sub>01</sub></td>
        <td>V<sub>01</sub></td>
        <td>U<sub>23</sub></td>
        <td>V<sub>23</sub></td>
        <td>...</td>
      </tr> <tr>
        <td>line 1:</td>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_YUVY_420,

    /**
      48 bit RGB - the format is 48 bits per pixel; 16 bits each are used
      for the red, green, and blue components.
      <table> <tr>
        <td>B<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>R<sub>0</sub></td>
        <td>B<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>R<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_RGB48,

    /**
      Planar YUV 4:2:2 - the luminance (Y) and chrominance (U,V) components
      are stored in two separate 8-bit sample planes. The chrominance data
      is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
        <td>Y<sub>n-1</sub></td>
        <td>Y<sub>n</sub></td>
      </tr> <tr>
        <td>U<sub>01</sub></td>
        <td>V<sub>01</sub></td>
        <td>U<sub>23</sub></td>
        <td>V<sub>23</sub></td>
        <td>...</td>
        <td>U<sub>n-1,n</sub></td>
        <td>V<sub>n-1,n</sub></td>
      </tr> </table> */
    RE_FMT_YUV_422P2,

    /**
      Planar YUV 4:4:4 - the luminance (Y) and chrominance (U,V) components
      are stored in three separate 8-bit sample planes. The chrominance data
      is encoded in offset binary code (0, 255).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>...</td>
        <td>Y<sub>n</sub></td>
      </tr> <tr>
        <td>U<sub>0</sub></td>
        <td>U<sub>1</sub></td>
        <td>...</td>
        <td>U<sub>n</sub></td>
      </tr> <tr>
        <td>V<sub>0</sub></td>
        <td>V<sub>1</sub></td>
        <td>...</td>
        <td>V<sub>n</sub></td>
      </tr> </table> */
    RE_FMT_YUV_444P,

    /**
      Planar YUV 4:2:2 - the luminance (Y) and chrominance (U,V) components
      are stored in two separate 8-bit sample planes. The chrominance data
      is encoded in two's complement code (-128, 127).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
        <td>Y<sub>n-1</sub></td>
        <td>Y<sub>n</sub></td>
      </tr> <tr>
        <td>U<sub>01</sub></td>
        <td>V<sub>01</sub></td>
        <td>U<sub>23</sub></td>
        <td>V<sub>23</sub></td>
        <td>...</td>
        <td>U<sub>n-1,n</sub></td>
        <td>V<sub>n-1,n</sub></td>
      </tr> </table> */
    RE_FMT_YUVC_422P,

    /**
      Planar YUV 4:2:0 - the luminance (Y) and chrominance (U,V) components
      are stored in three separate 8-bit sample planes. The chrominance data
      is encoded in offset binary code (0, 255). The chrominance components
      are averaged for 2x2 pixels. For example, an 4x4 image is stored as:
      @verbatim
              Y                  U                  V
      +---+---+---+---+  +-------+-------+  +-------+-------+
      |0,0|0,1|0,2|0,3|  |       |       |  |       |       |
      |---+---+---+---+  |  0,0  |  0,1  |  |  0,0  |  0,1  |
      |1,0|1,1|1,2|1,3|  |       |       |  |       |       |
      +---+---+---+---+  +-------+-------+  +-------+-------+
      |2,0|2,1|2,2|2,3|  |       |       |  |       |       |
      +---+---+---+---+  |  1,0  |  1,1  |  |  1,0  |  1,1  |
      |3,0|3,1|3,2|3,3|  |       |       |  |       |       |
      +---+---+---+---+  +-------+-------+  +-------+-------+
      @endverbatim */
    RE_FMT_YUV_420P,

    /**
      Planar YUV 4:2:0 - Y and UV are stored in two separate planes.
	  8 bits each are used for luminance (Y) and chrominance (U,V) components.
	  The chrominance data is encoded in two's complement code (-128, 127).
      <table> <tr>
        <td>Y<sub>0</sub></td>
        <td>Y<sub>1</sub></td>
        <td>Y<sub>2</sub></td>
        <td>Y<sub>3</sub></td>
        <td>...</td>
		<td>Y<sub>n-1</sub></td>
        <td>Y<sub>n</sub></td>
      </tr> <tr>
        <td>U<sub>01</sub></td>
        <td>V<sub>01</sub></td>
        <td>U<sub>23</sub></td>
        <td>V<sub>23</sub></td>
        <td>...</td>
		<td>U<sub>n-1n</sub></td>
        <td>V<sub>n-1n</sub></td>
      </tr> </table> */
    RE_FMT_YUVC_420P2,

	/**
		Planar YUV 4:2:0 - Y and UV are stored in two separate planes.
		8 bits each are used for luminance (Y) and chrominance (U,V) components.
		The chrominance data range is [0, 255].
		<table border="0">
			<tr>
				<td>
					Y<br />
					<table>
						<tr>
							<td>Y<sub>0,0</sub></td>
							<td>Y<sub>0,1</sub></td>
							<td>Y<sub>0,2</sub></td>
							<td>Y<sub>0,3</sub></td>
						</tr>
						<tr>
							<td>Y<sub>1,0</sub></td>
							<td>Y<sub>1,1</sub></td>
							<td>Y<sub>1,2</sub></td>
							<td>Y<sub>1,3</sub></td>
						</tr>
						<tr>
							<td>Y<sub>2,0</sub></td>
							<td>Y<sub>2,1</sub></td>
							<td>Y<sub>2,2</sub></td>
							<td>Y<sub>2,3</sub></td>
						</tr>
						<tr>
							<td>Y<sub>3,0</sub></td>
							<td>Y<sub>3,1</sub></td>
							<td>Y<sub>3,2</sub></td>
							<td>Y<sub>3,3</sub></td>
						</tr>
					</table>
				</td>
				<td>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</td>
				<td>
					U, V<br />
					<table>
						<tr>
							<td>U<sub>0,0</sub></td>
							<td>V<sub>0,1</sub></td>
							<td>U<sub>0,2</sub></td>
							<td>V<sub>0,3</sub></td>
						</tr>
						<tr>
							<td>U<sub>2,0</sub></td>
							<td>V<sub>2,1</sub></td>
							<td>U<sub>2,2</sub></td>
							<td>V<sub>2,3</sub></td>
						</tr>
					</table>
				</td>
			</tr>
		</table>
	*/
	RE_FMT_YUV_420P2,

    /**
      32 bit RGBA - the format is 32 bits per pixel; 8 bits each are used
      for the alpha, red, green, and blue components.
      <table> <tr>
        <td>R<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>B<sub>0</sub></td>
        <td>A<sub>0</sub></td>
        <td>R<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>B<sub>1</sub></td>
		<td>A<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_ABGR32,

    /**
      64 bit RGB - the format is 64 bits per pixel; 16 bits each are used
      for the red, green, blue and alpha components.
      <table> <tr>
        <td>R<sub>0</sub></td>
        <td>G<sub>0</sub></td>
        <td>B<sub>0</sub></td>
		<td>A<sub>0</sub></td>
        <td>R<sub>1</sub></td>
        <td>G<sub>1</sub></td>
        <td>B<sub>1</sub></td>
		<td>A<sub>1</sub></td>
        <td>...</td>
      </tr> </table> */
    RE_FMT_ABGR64,


    RE_FMT_MAX
};
/** @} end of reApi_Fmt */


////////////////////////////////////////////////////////////////////
// Structures
////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////
// RE_POINT
/**
  Defines the x- and y-coordinates of a point.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_POINT
{
    /** Specifies the x-coordinate of a point. */
    INT32  x;
    /** Specifies the y-coordinate of a point. */
    INT32  y;
} RE_POINT;

///////////////////////////////////////////////////////////////////////////
// RE_RECT
/**
  Defines the coordinates of the upper-left and lower-right corners of a rectangle.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_RECT
{
    /** Specifies the x-coordinate of the upper-left corner of a rectangle. */
    INT32  left;
    /** Specifies the y-coordinate of the upper-left corner of a rectangle. */
    INT32  top;
    /** Specifies the x-coordinate of the lower-right corner of a rectangle. */
    INT32  right;
    /** Specifies the y-coordinate of the lower-right corner of a rectangle. */
    INT32  bottom;
} RE_RECT;

//
// Region Flags values
//
#define RE_RGN_CORRECTED    0x00000001

///////////////////////////////////////////////////////////////////////////
// RE_REGION
/**
  Contains information about the red-eye region.
  UI can use it to display the region bounds, for example.
@remarks
  This structure is only created by red-eye correction library and
  should be treated as semi-opaque and read-only. The structure
  contains private data located right after the last member.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_REGION
{
    /** Specifies the bounding rectangle of a region. The coordinates
    correspond to original (non-scaled) image. */
    RE_RECT rcBound;
    /** Specifies the number of red pixels in the region. */
    UINT32  NumPixels;
    /** Specifies the region flags. This can be one or more of the following values.
    <table>
    <tr><td class="indexkey">Value</td>
        <td class="indexkey">Meaning</td></tr>
    <tr><td>RE_RGN_CORRECTED</td>
        <td>Indicates that the region has been corrected.</td></tr>
    </table>
    */
    UINT32  Flags;
    // private part follows...
} RE_REGION;

///////////////////////////////////////////////////////////////////////////
// RE_LIST
/**
@struct RE_LIST
  Defines the list of regions.
@remarks
  RE_LIST structure should be treated as opaque. All manipulations with the
  list should be made only with functions @ref reApi_List "ReListxxx".
@ingroup reApi_Struct
**************************************************************************/
typedef struct tagRE_LIST
{
    struct tagRE_LIST *Flink;
    struct tagRE_LIST *Blink;
} RE_LIST;

///////////////////////////////////////////////////////////////////////////
// RE_METADATA
/**
  Contains metadata associated with the image.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_METADATA
{
    /** The size, in bytes, of the RE_METADATA structure. Set this member
    to <code>sizeof (RE_METADATA)</code>. Be sure to set this member before calling
    any function that uses this structure.*/
    UINT32  StructSize;

    /** Pointer to the camera model name, if available. This member can be NULL.*/
    const char *ModelName;

    /** Indicates whether the flash light was used.
    If this member is FALSE, the library will not analyze nor change the image at all.*/
    RE_BOOL    FlashStatus;

    /** The 35mm equivalent focal length of the lens, in 0.01 of mm.
    If this member is 0, the focal length is unknown.*/
    UINT32  FocalLength;

    /** The distance to the subject, in cm.
    If this member is 0, the distance is unknown.
    If this member is 0xFFFFFFFF, the distance is infinity. */
    UINT32  SubjectDistance;

    /** The ISO speed rating.
    If this member is 0, the ISO speed is unknown. */
    UINT32  ISO;

	 /** The preview exposure value (EV) in the range (-16; +16) with 1 step precision.
    The exposure value should be measured before flash (or preflash) is fired.
    This member is encoded as EV + 100, i.e. for EV=5 the value of 105 should be used.
    If this member is 0, the EV is unknown. */
    UINT32  PreviewEV;
} RE_METADATA;

///////////////////////////////////////////////////////////////////////////
// RE_STATS
/**
  Contains some statistics gathered in the process of red-eye detection.
  It is used to store essential parameters for the continuous detection.
@remarks
  RE_STATS structure should be treated as opaque.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_STATS
{
    /** The size, in bytes, of the RE_STATS structure. Set this member
    to <code>sizeof (RE_STATS)</code>. Be sure to fill structure with zeros
    and set this member before calling any function that uses this structure. */
    UINT32  StructSize;
    UINT32  Attempts;        // 0 means first attempt
    UINT32  Reserved[4];
} RE_STATS;

///////////////////////////////////////////////////////////////////////////
// RE_IMAGE
/**
  Contains information about the image.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_IMAGE
{
    /** The size, in bytes, of the ::RE_IMAGE structure. Set this member to
    <code>sizeof (RE_IMAGE)</code>. Be sure to set this member before calling any
    function that uses this structure. */
    UINT32  StructSize;

    /** Number of pixels in one scan line of the image. */
    UINT32  Width;

    /** Number of scan lines in the image. */
    UINT32  Height;

    /** Integer that specifies the pixel format of the image.
    For more information see @ref reApi_Fmt */
    UINT32  Format;

    /** Contains information about image planes. For interleaved image formats
    only Planes[0] should be initialized. */
    struct {
        /** Offset, in bytes, between the first pixel of a scan line and the
        first pixel of the next scan line of the image plane. Note that Stride
        could be negative for images stored in bottom-top order. */
        INT32  Stride;

        /** Pointer to the first pixel of the first scan line of the image plane. */
        void*  Data;
    } Planes[3];

    /** Pointer to the associated metadata. This member can be NULL if that information
    is not available. */
    RE_METADATA *Attribs;

	/** Holds information related to image scale and relative position	*/
    union {
		/** Used in detection, specifies the size of the original image(before scaling). 
		This information is used to scale the coordinates of the detected regions to 
		the size of original image.*/
        struct {
            /** Used in detection, specifies the width of the full resolution image */
            UINT32  OrgWidth;
            /** Used in detection, specifies the height of the full resolution image */
            UINT32  OrgHeight;
        } Scale;
        /** Holds information used when performing correction on tiles.*/
		struct {
            /** Defines the tile offset from left-top corner of original image. Initialize to zero when not using tiles.*/
            RE_POINT Offset;
            /** The width of the image to be corrected. Used only when performing correction
			on tiles.*/
            UINT32   ImgWidth;
            /** The height of the image to be corrected. Used only when performing correction
			on tiles.*/
            UINT32   ImgHeight;
        } Corr;
    } Tail;

    /** Pointer to the associated statistics. This member can be NULL if the
    continuous detection is not wanted. */
    RE_STATS* Stats;
} RE_IMAGE;


///////////////////////////////////////////////////////////////////////////
// RE_EXTRA_INFO
/**
Contains extra information that can be used by the library.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_EXTRA_INFO
{
	/** The size, in bytes, of the ::RE_EXTRA_INFO structure. Set this
	member to <code>sizeof (RE_EXTRA_INFO)</code>. Be sure to set this
	member before calling any function that uses this structure. */
	UINT32		StructSize;
	/** Pointer to a ::RE_IMAGE structure corresponding to the full resolution
	image. If the detection is applied on full resolution image and fimage
	can point to the same structure. This member can be NULL. */
	RE_IMAGE	*FullSizeImage;
} RE_EXTRA_INFO;


//
// ROI type values
//
enum _RE_ROI_TYPES {
    RE_ROI_RECTANGLES = 1,
    RE_ROI_EYE_CROP,
    RE_ROI_EYES_BAND
};

///////////////////////////////////////////////////////////////////////////
// RE_ROI structure

/// The maximum number of ROIData structures allowed as input
/// @ingroup reApi_DefMisc
#define MAX_ROI_DATA_NR 50

/**
@struct RE_ROI
  Defines the ROI (Region Of Interest).
  This specifies the areas within the input image where an algorithm should be applied.
@ingroup reApi_Struct
**************************************************************************/
typedef struct _RE_ROI
{
    /** Specifies the type of ROI. This can be one of the following values.
    <table>
    <tr><td class="indexkey">Value</td>
        <td class="indexkey">Meaning</td></tr>
    <tr><td>RE_ROI_RECTANGLES</td>
        <td>Specifies an array of rectangular regions without a special meaning.
            This type of ROI can be used only with RE_DET_RED flag.
			In order for this type to work with the RE_DET_GOLDEN and RE_DET_HIGHQUALITY flags,
			a special build of the library with full ROI support is required.
            The data associated with this type of ROI (ROI::ROIData::Data) must be a C array
			of RE_RECT structures.</td></tr>
    <tr><td>RE_ROI_EYE_CROP</td>
        <td>Specifies an array of eye crops (rectangular regions around one eye).
            This type of ROI can be used with both RE_DET_RED and RE_DET_GOLDEN flags but not with RE_DET_HIGHQUALITY.
			For this reason, providing the RE_DET_HIGHQUALITY flag does not increase the detection rate.
            The data associated with this type of ROI (ROI::ROIData::Data) must be a C array of RE_RECT structures.</td></tr>
    <tr><td>RE_ROI_EYES_BAND</td>
        <td>Specifies an array of eye bands (rectangular regions around 2 eyes).
			This type of ROI can be used with both RE_DET_RED and RE_DET_GOLDEN flags but not with RE_DET_HIGHQUALITY.
			For this reason, providing the RE_DET_HIGHQUALITY flag does not increase the detection rate.
            The data associated with this type of ROI (ROI::ROIData::Data) must be a C array of RE_RECT structures.</td></tr>
    </table> */
    UINT32  Type;

	/** Specifies the scale of the ROI, namely the size of the image at which the ROI coordinates have been computed.*/
    struct {
        /** Specifies the width of the scaled image at which ROI was computed. */
        UINT32 Width;
        /** Specifies the height of the scaled image at which ROI was computed. */
        UINT32 Height;
    } Scale;

	/** The actual ROI data*/
    struct {
        /** Specifies the number of custom data structures following.
            Must be smaller or equal to \ref MAX_ROI_DATA_NR
        */
        UINT32  Count;
        /** Specifies an arbitrary-size array of custom data.
            Depending on Type member of RE_ROI structure, Red-Eye module expects a certain type of data.
        */
        void * Data;
    } ROIData;

} RE_ROI;

////////////////////////////////////////////////////////////////////
// Red Eye Detection & Correction API
////////////////////////////////////////////////////////////////////

//
// Define RE_PROGRESS callback routine reason values
//

enum _RE_PROGRESS_REASONS
{
    RE_DETECT_BEGIN = 0,
    RE_DETECT_UPDATE,
    RE_DETECT_END,
    RE_CORRECT_BEGIN,
    RE_CORRECT_UPDATE,
    RE_CORRECT_END
};

///////////////////////////////////////////////////////////////////////////
// RE_PROGRESS
/**
  Progress callback routine.
  The address of this callback is passed to some library functions. It is called
  back when a portion of an operation is completed.
@param[in] context
  The application specific context passed by a library function.
@param[in] reason
  Indicates why the function is being called. This parameter can be one the following values.
  <table>
  <tr><td class="indexkey">Value</td>
      <td class="indexkey">Meaning</td></tr>
  <tr><td>RE_DETECT_BEGIN</td>
      <td>Indicates the beginning of the detection.</td></tr>
  <tr><td>RE_DETECT_UPDATE</td>
      <td>Indicates that the detection is being executed and
      the parameter @a percent represents how much is done.</td></tr>
  <tr><td>RE_DETECT_END</td>
      <td>Indicates that the detection has finished.</td></tr>
  <tr><td>RE_CORRECT_BEGIN</td>
      <td>Indicates the beginning of the correction.</td></tr>
  <tr><td>RE_CORRECT_UPDATE</td>
      <td>Indicates that the correction is being executed and
      the parameter @a percent represents how much is done.</td></tr>
  <tr><td>RE_CORRECT_END</td>
      <td>Indicates that the correction has finished.</td></tr>
  </table>
@param[in] percent
  Percentage of the operation completed.
@retval 0 Continue current operation.
@retval 1 Cancel current operation. The library function will return status RE_CANCELLED.
@ingroup reApi_Callb
**************************************************************************/
typedef UINT32 ( CCALL *RE_PROGRESS ) ( IN void *context, IN UINT32 reason, IN UINT32 percent );

///////////////////////////////////////////////////////////////////////////
// RE_ALLOC
/**
  Application-defined callback function used to allocate memory.
@param[in] size
  Number of bytes to be allocated.
@return
  If the function succeeds, the return value is a pointer to the allocated
  memory block. If the function fails, the return value is NULL.
@ingroup reApi_Callb
**************************************************************************/
typedef void* (CCALL *RE_ALLOC) ( IN UINT32 size );

///////////////////////////////////////////////////////////////////////////
// RE_FREE
/**
  Application-defined callback function used to free a memory block allocated
  by ::RE_ALLOC routine.
@param[in] buffer
  Pointer to the memory block to be freed. This pointer is returned by the
  ::RE_ALLOC function.
@ingroup reApi_Callb
**************************************************************************/
typedef void (CCALL *RE_FREE) ( IN void *buffer );

///////////////////////////////////////////////////////////////////////////
// ReInit
/**
  Registers user-defined memory management functions.
@param[in] alloc
  Pointer to a memory allocation function. For more information see ::RE_ALLOC.
@param[in] free
  Pointer to a memory de-allocation function. For more information see ::RE_FREE.
@param[in] reserved
  Reserved. Should be set to 0.
@remarks
  This function is optional. By default the red eye correction library uses
  standard <b>malloc</b> and <b>free</b> functions, if available. In case these
  functions are not available, application must call either ReHeapInit or
  ReInit in order to initialize memory management.
@ingroup reApi_Misc
**************************************************************************/
REAPI
void
RECALL
ReInit(
    IN RE_ALLOC alloc,
    IN RE_FREE free,
    IN UINT32 reserved
    );

///////////////////////////////////////////////////////////////////////////
// ReHeapInit
/**
  Initializes internal memory heap.
@param[in] buffer
  Pointer to a buffer that shall be used as a heap.
@param[in] size
  Size of the buffer, in bytes.
@remarks
  This function is optional. It is intended for platforms without own memory
  management. It uses provided buffer to create an internal library heap.
@ingroup reApi_Misc
**************************************************************************/
REAPI
RESTATUS
RECALL
ReHeapInit(
    IN void *buffer,
    IN UINT32 size
    );

///////////////////////////////////////////////////////////////////////////
// ReDetectAuto
/**
  (Obsolete)
  Automatically detects red-eye regions in a picture.
@param[in] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
  This image is normally downsampled.
@param[in] roi
  Pointer to a ::RE_ROI structure that specifies the areas within the input image
  where the detection algorithm should be applied.
  If this parameter is NULL, the detection is performed on entire image.
@param[in] progress
  Address of an optional callback function of type ::RE_PROGRESS that
  is called to indicate progress of operation. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] detFactor
  See @ref reApi_DefDet.
@param[out] regList
  A pointer to a caller supplied variable. On success it will contain the
  list of detected red-eye regions. Before usage caller must explicitly initialize
  list with ::ReListInit. To retrieve region data, use @ref reApi_List
  "ReListxxx" functions.
@return
  If the function succeeds, the return value is RE_OK. If a red-eye region
  hasn't been found, the function returns the informational success status RE_NOT_FOUND.
@ingroup reApi_Obsol
**************************************************************************/
REAPI
RESTATUS
RECALL
ReDetectAuto(
    IN const RE_IMAGE *image,
    IN const RE_ROI *roi OPTIONAL,
    IN RE_PROGRESS progress OPTIONAL,
    IN void *context OPTIONAL,
    IN UINT32 detFactor,
    OUT RE_LIST *regList
    );


///////////////////////////////////////////////////////////////////////////
// ReDetectAutoEx
/**
  Automatically detects red and golden eye regions in a picture.
@param[in] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
  This image is normally downsampled.
@param[in] exInfo
  Pointer to a ::RE_EXTRA_INFO structure containing extra information
  that can be used by the library. This parameter can be NULL.
@param[in] roi
  Pointer to a ::RE_ROI structure that specifies the areas within the input image
  where the detection algorithm should be applied. If this parameter is NULL, the
  detection is performed on entire image. Depending on @ref reApi_DefDet, the parameter
  roi has different meanings:
  - RE_DET_RED: a list of regions in which the algorithm should scan for
  red eyes. 
  - RE_DET_GOLDEN: a list of eye crops (rectangular regions around eyes)in which the
  algorithm should search for golden eyes.The type of these regions must be either 
  RE_ROI_EYE_CROP or RE_ROI_EYES_BAND.
  - RE_DET_HIGHQUALITY: this parameter is not supported by this detection mode so
  it must be NULL.
@param[in] progress
  Address of an optional callback function of type ::RE_PROGRESS that
  is called to indicate progress of operation. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] detFactor
  The detection factor. For details, please see @ref reApi_DefDet.
@param[out] regList
  A pointer to a caller supplied variable. On success it will contain the
  list of detected red-eye regions. Before usage caller must explicitly initialize
  list with ::ReListInit. To retrieve region data, use @ref reApi_List
  "ReListxxx" functions.
@return
  If the function succeeds, the return value is RE_OK. If a red-eye region
  hasn't been found, the function returns the informational success status RE_NOT_FOUND.
@ingroup reApi_Det
**************************************************************************/
REAPI
RESTATUS
RECALL
ReDetectAutoEx(
    IN const RE_IMAGE *image,
	IN RE_EXTRA_INFO *exInfo OPTIONAL,
    IN const RE_ROI *roi OPTIONAL,
    IN RE_PROGRESS progress OPTIONAL,
    IN void *context OPTIONAL,
    IN UINT32 detFactor,
    OUT RE_LIST *regList
    );

///////////////////////////////////////////////////////////////////////////
// ReDetectNearest
/**
  (Obsolete)
  Detects red-eye region based on the hint from user.
@param[in] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
@param[in] pt
  Pointer to a ::RE_POINT structure that specifies the user selected point
  near red-eye region.
@param[in] maxDistance
  Specifies the maximum distance to possible red-eye region, in pixels.
@param[in] progress
  Address of an optional callback function of type ::RE_PROGRESS that
  is called to indicate progress of operation. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] detFactor
  See @ref reApi_DefDet.
@param[out] regList
  A pointer to a caller supplied variable. On success it will contain the
  list of detected red-eye regions. Before usage caller must explicitly initialize
  list with ::ReListInit. To retrieve region data, use @ref reApi_List
  "ReListxxx" functions.
@return
  If the function succeeds, the return value is RE_OK. If a red-eye region
  hasn't been found, the function returns the informational success status RE_NOT_FOUND.
@remarks
  The ReDetectNearest function finds only one red-eye region near to
  the point supplied.
@ingroup reApi_Obsol
**************************************************************************/
REAPI
RESTATUS
RECALL
ReDetectNearest(
    IN const RE_IMAGE *image,
    IN const RE_POINT *pt,
    IN UINT32 maxDistance,
    IN RE_PROGRESS progress OPTIONAL,
    IN void *context OPTIONAL,
    IN UINT32 detFactor,
    IN OUT RE_LIST *regList
    );

///////////////////////////////////////////////////////////////////////////
// ReCorrectRegions
/**
  Corrects the regions indicated as red/golden eyes.
@param[in,out] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
@param[in] regList
  Pointer to the list of red-eye regions to correct. It can be the full
  or partial list returned from the functions @ref reApi_Det "ReDetectAutoEx".
  To manipulate region list, use @ref reApi_List "ReListxxx" functions.
@param[in] progress
  Address of an optional callback function of type ::RE_PROGRESS that
  is called to indicate progress of operation. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] corrFactor
  See @ref reApi_DefCorr.
@return
  If the function succeeds, the return value is RE_OK.
@remarks
  The ReCorrectRegions function will change the image buffer based on
  information discovered in the detection stage. This information is contained
  in the private part of the ::RE_REGION structure.
@ingroup reApi_Corr
**************************************************************************/
REAPI
RESTATUS
RECALL
ReCorrectRegions(
    IN OUT RE_IMAGE *image,
    IN RE_LIST *regList,
    IN RE_PROGRESS progress OPTIONAL,
    IN void *context OPTIONAL,
    IN UINT32 corrFactor
    );

///////////////////////////////////////////////////////////////////////////
// ReCorrectAuto
/**
  (Obsolete)
  Automatically detects and corrects red-eye regions in a picture.
@param[in,out] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
@param[in] roi
  Pointer to a ::RE_ROI structure that specifies the areas within the input image
  where the detection algorithm should be applied.
  If this parameter is NULL, the detection is performed on the entire image.
@param[in] progress
  Address of an optional callback function of type ::RE_PROGRESS that
  is called to indicate progress of operation. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] detFactor
  See @ref reApi_DefDet.
@param[in] corrFactor
  See @ref reApi_DefCorr.
@return
  If the function succeeds, the return value is RE_OK. If a red-eye region
  hasn't been found, the function returns the informational success status RE_NOT_FOUND.
@remarks
  The effect of calling this function is the same as calling ::ReDetectAuto
  first and then ::ReCorrectRegions with the set of regions that have been detected.
@ingroup reApi_Obsol
**************************************************************************/
REAPI
RESTATUS
RECALL
ReCorrectAuto(
    IN OUT RE_IMAGE *image,
    IN const RE_ROI *roi OPTIONAL,
    IN RE_PROGRESS progress OPTIONAL,
    IN void *context OPTIONAL,
    IN UINT32 detFactor,
    IN UINT32 corrFactor
    );

///////////////////////////////////////////////////////////////////////////
// ReCorrectNearest
/**
  (Obsolete)
  Detects and corrects red-eye region based on the hint from user.
@param[in,out] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
@param[in] pt
  Pointer to a ::RE_POINT structure that specifies the user selected point
  near red-eye region.
@param[in] maxDistance
  Specifies the maximum distance to possible red-eye region, in pixels.
@param[in] progress
  Address of an optional callback function of type ::RE_PROGRESS that
  is called to indicate progress of operation. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] detFactor
  See @ref reApi_DefDet.
@param[in] corrFactor
  See @ref reApi_DefCorr.
@return
  If the function succeeds, the return value is RE_OK. If a red-eye region
  hasn't been found, the function returns the informational success status RE_NOT_FOUND.
@remarks
  The effect of calling this function is the same as calling ::ReDetectNearest
  first and then ::ReCorrectRegions with the set of regions that have been detected.
@ingroup reApi_Obsol
**************************************************************************/
REAPI
RESTATUS
RECALL
ReCorrectNearest(
    IN OUT RE_IMAGE *image,
    IN const RE_POINT *pt,
    IN UINT32 maxDistance,
    IN RE_PROGRESS progress OPTIONAL,
    IN void *context OPTIONAL,
    IN UINT32 detFactor,
    IN UINT32 corrFactor
    );

////////////////////////////////////////////////////////////////////
// Region save/restore API
////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////
// RE_SAVE
/**
  Application-defined callback function used to store data to the
  persistent storage.
@param[in] context
  The application specific context passed by a library function.
@param[in] buffer
  Pointer to the buffer containing the data to be stored. The caller
  should indicate the size of the buffer in bytes in the @a size parameter.
@param[in] size
  Size of the data to be stored, in bytes.
@return
  If all data have been written then the return value is TRUE,
  otherwise the return value is FALSE.
@ingroup reApi_Callb
**************************************************************************/
typedef RE_BOOL
(CCALL *RE_SAVE) (
    IN void *context,
    IN const void *buffer,
    IN UINT32 size
    );

///////////////////////////////////////////////////////////////////////////
// RE_LOAD
/**
  Application-defined callback function used to retrieve data from the
  persistent storage.
@param[in] context
  The application specific context passed by a library function.
@param[in] buffer
  Pointer to the caller allocated buffer to receive the data. The caller
  should indicate the size of the buffer in bytes in the @a size parameter.
@param[in] size
  Size of the data to be retrieved, in bytes.
@return
  If all data have been read then the return value is TRUE,
  otherwise the return value is FALSE.
@ingroup reApi_Callb
**************************************************************************/
typedef RE_BOOL
(CCALL *RE_LOAD) (
    IN void *context,
    OUT void *buffer,
    IN UINT32 size
    );

///////////////////////////////////////////////////////////////////////////
// ReSaveRegion
/**
  Stores a region to the persistent storage.
@param[in] region
  Pointer to a region to be stored.
@param[in] save
  Address of a callback function of type ::RE_SAVE that is called to save
  data. This parameter can be NULL.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[out] size
  A pointer to a caller supplied variable where on success it will receive
  the actual size of data that will be (or has been) stored.
  The parameter can be NULL.
@return
  If the function succeeds, the return value is RE_OK.
@remarks
  The function ::ReSaveRegion could be used in two ways: to determine the
  storage size and to do the actual saving.
  Call @code ReSaveRegion( pReg, NULL, NULL, &uiSize ) @endcode to determine
  the size of region data in bytes.
@ingroup reApi_Reg
**************************************************************************/
REAPI
RESTATUS
RECALL
ReSaveRegion(
    IN RE_REGION *region,
    IN RE_SAVE save OPTIONAL,
    IN void *context OPTIONAL,
    OUT UINT32 *size OPTIONAL
    );

///////////////////////////////////////////////////////////////////////////
// ReLoadRegion
/**
  Retrieves a region from the persistent storage.
@param[in] load
  Address of a callback function of type ::RE_LOAD that is called to load data.
@param[in] context
  Optional argument to be passed to the callback function.
  This parameter can be NULL.
@param[in] size
  Specifies the size of data to load, in bytes. The parameter can be 0.
@param[out] region
  A double pointer to the region. On success it will retrieve a pointer
  to an allocated region data.
@return
  If the function succeeds, the return value is RE_OK.
@ingroup reApi_Reg
**************************************************************************/
REAPI
RESTATUS
RECALL
ReLoadRegion(
    IN RE_LOAD load,
    IN void *context OPTIONAL,
    IN UINT32 size OPTIONAL,
    OUT RE_REGION **region
    );

////////////////////////////////////////////////////////////////////
// Miscellaneous functions
////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////
// ReFindRedPoint
/**
  Finds nearest red point. UI can use it to display a red point
  close to the mouse cursor position, for example.
@param[in] image
  Pointer to a ::RE_IMAGE structure that contains the image properties.
  The caller should fill this structure with the appropriate information.
@param[in,out] pt
  Pointer to a ::RE_POINT structure. On input it specifies the user
  selected point. On output it contains coordinates of the nearest red point.
@param[in] maxDistance
  Specifies the maximum distance to possible red point, in pixels.
@return
  If the function succeeds, the return value is RE_OK. If a red point
  hasn't been found, the function returns the informational success
  status RE_NOT_FOUND.
@ingroup reApi_Misc
**************************************************************************/
REAPI
RESTATUS
RECALL
ReFindRedPoint(
    IN const RE_IMAGE *image,
    IN OUT RE_POINT *pt,
    IN UINT32 maxDistance
    );

////////////////////////////////////////////////////////////////////
// Region list API
////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////
// ReListInit
/**
@fn void ReListInit(IN RE_LIST *regList)
  Initializes the list of regions.
@param[in] regList
  Pointer to the caller-allocated variable. After the call this variable
  will contain empty list.
@remarks
  Regions can be inserted into and removed from a list with ::ReListInsert
  and ::ReListRemove.
@ingroup reApi_List
**************************************************************************/
#define ReListInit(regList) (\
    (regList)->Flink = (regList)->Blink = (regList))

///////////////////////////////////////////////////////////////////////////
// ReListIsEmpty
/**
@fn RE_BOOL ReListIsEmpty(IN RE_LIST *regList)
  Checks whether the list is empty.
@param[in] regList
  Pointer to a region list.
@return
  ::ReListIsEmpty returns TRUE if there are currently no regions in the list.
@ingroup reApi_List
**************************************************************************/
#define ReListIsEmpty(regList) \
    ((regList)->Flink == (regList))

///////////////////////////////////////////////////////////////////////////
// ReListInsert
/**
  Inserts single region to the list.
@param[in] regList
  Pointer to a region list.
@param[in] region
  Pointer to a region to be inserted in the list.
@return
  If the function succeeds, the return value is RE_OK.
@remarks
  Only regions allocated by red-eye correction library should be inserted in the list.
@ingroup reApi_List
**************************************************************************/
REAPI
RESTATUS
RECALL
ReListInsert(
    IN RE_LIST *regList,
    IN RE_REGION *region
    );

///////////////////////////////////////////////////////////////////////////
// ReListNext
/**
  Retrieves the next region in the list.
@param[in] regList
  Pointer to a region list.
@param[in] region
  Pointer to current region.
@return
  Returns the pointer to a region that follows the region specified by @a region.
@remarks
  If @a region is the last region in the list, the function returns NULL.
  If @a region is NULL, the function returns first region in the list.
@ingroup reApi_List
**************************************************************************/
REAPI
RE_REGION*
RECALL
ReListNext(
    IN RE_LIST *regList,
    IN RE_REGION *region
    );

///////////////////////////////////////////////////////////////////////////
// ReListPrev
/**
  Retrieves the previous region in the list.
@param[in] regList
  Pointer to a region list.
@param[in] region
  Pointer to current region.
@return
  Returns the pointer to a region that is previous to the region specified by @a region.
@remarks
  If @a region is the first region in the list, the function returns NULL.
  If @a region is NULL, the function returns the last region in the list.
@ingroup reApi_List
**************************************************************************/
REAPI
RE_REGION*
RECALL
ReListPrev(
    IN RE_LIST *regList,
    IN RE_REGION *region
    );

///////////////////////////////////////////////////////////////////////////
// ReListRemove
/**
  Removes region from the list.
@param[in] regList
  Pointer to a region list.
@param[in] region
  Pointer to the region to remove.
@return
  If the function succeeds, the return value is RE_OK.
@remarks
  The function removes region from the list but doesn't de-allocate it.
@ingroup reApi_List
**************************************************************************/
REAPI
RESTATUS
RECALL
ReListRemove(
    IN RE_LIST *regList,
    IN RE_REGION *region
    );

///////////////////////////////////////////////////////////////////////////
// ReListRemoveFirst
/**
  Removes first region from the list.
@param[in] regList
  Pointer to a region list.
@return
  Returns the pointer to a removed region. If the list is empty, the function
  returns NULL.
@remarks
   The function removes region from the list but doesn't de-allocate it.
@ingroup reApi_List
**************************************************************************/
REAPI
RE_REGION*
RECALL
ReListRemoveFirst(
    IN RE_LIST *regList
    );

///////////////////////////////////////////////////////////////////////////
// ReListMerge
/**
  Merges two lists of regions.
@param[in] destList
  Pointer to the destination list.
@param[in] srcList
  Pointer to the source list.
@return
  If the function succeeds, the return value is RE_OK.
@remarks
   The function moves all regions from the source list to the end of destination
   list. The source list will be emptied.
@ingroup reApi_List
**************************************************************************/
REAPI
RESTATUS
RECALL
ReListMerge(
    IN OUT RE_LIST *destList,
    IN OUT RE_LIST *srcList
    );

///////////////////////////////////////////////////////////////////////////
// ReListEmpty
/**
  Removes and de-allocates all regions in the list.
@param[in] regList
  Pointer to a region list.
@return
  If the function succeeds, the return value is RE_OK.
@ingroup reApi_List
**************************************************************************/
REAPI
RESTATUS
RECALL
ReListEmpty(
    IN RE_LIST *regList
    );


#if defined(__MACOS__) && defined(REDEYE_EXPORTS)
#   pragma export off
#endif

#ifdef  __cplusplus
}
#endif

///////////////////////////////////////////////////////////////////////////
// Fake declarations (only for Doxygen)

#ifdef DOXYGEN_ONLY
void
ReListInit(
    IN RE_LIST *regList
    );

RE_BOOL
ReListIsEmpty(
    IN RE_LIST *regList
    );
#endif // DOXYGEN_ONLY

///////////////////////////////////////////////////////////////////////////
// TOC:

/// @defgroup reApi_API Red Eye API
/// @{

///   @defgroup reApi_Func Functions
///   @{

///     @defgroup reApi_Det Red-eye detection
///     @{
///     @}

///     @defgroup reApi_Corr Red-eye correction
///     @{
///     @}

///     @defgroup reApi_Reg Region manipulation
///     @{
///     @}

///     @defgroup reApi_List Region list manipulation
///     @{
///     @}

///     @defgroup reApi_Misc Miscellaneous
///     @{
///     @}

///     @defgroup reApi_Callb Callbacks
///     @{
///     @}

///     @defgroup reApi_Obsol Obsolete Functions
///     @{
///     @}

///   @}

///   @defgroup reApi_Struct Structures
///   @{
///   @}

///   @defgroup reApi_Def Defines
///   @{

///     @defgroup reApi_Status Status Codes
///     @{
///     @}

///     @defgroup reApi_Fmt Image format constants
///     @{
///     @}

///     @defgroup reApi_DefDet Detection factor
///     @{
///     @}

///     @defgroup reApi_DefCorr Correction factor
///     @{
///     @}

///     @defgroup reApi_DefMisc Miscellaneous defines
///     @{
///     @}

///   @}

///   @defgroup reApi_Example Examples
///   @{

///     @defgroup reApi_ExRE2 RedEye 2.0
///     @{

///       @defgroup reApi_ExRE2Simp Simple Usage
///       @{
///       @}

///       @defgroup reApi_ExRE2Adv Advanced Usage
///       @{
///       @}

///     @}

///     @defgroup reApi_ExRE1 RedEye 1.0 (Obsolete)
///     @{

///       @defgroup reApi_ExRE1Simp Simple Usage
///       @{
///       @}

///       @defgroup reApi_ExRE1Adv Advanced Usage
///       @{
///       @}

///     @}

///   @}

/// @}

#endif // __RED_EYE_H__
