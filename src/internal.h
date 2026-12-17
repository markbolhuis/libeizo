#pragma once

#include <stdint.h>
#include <endian.h>
#include <stddef.h>

struct eizo_handle;
enum eizo_result : int;

// Assume 256 bytes for now, which seems to be the limit for this report.
constexpr size_t EIZO_FF300009_MAX_SIZE = 256;

enum eizo_ff300009_key : uint8_t {
    EIZO_FF300009_KEY_PANEL_TYPE                  = 0x01,
    EIZO_FF300009_KEY_PANEL_REVISION              = 0x03,
    EIZO_FF300009_KEY_PROFILES                    = 0x05, // bit mask
    EIZO_FF300009_KEY_COLOR_TEMPERATURES          = 0x06, // bit mask, bit 1 to 11 are 4000 K to 9000 K in steps of 500 K, bit 12 is 9300 K
    EIZO_FF300009_KEY_GAMMAS                      = 0x0e, // bit mask, bit n is 1.4 + 0.2 * n, bit 15 is a special value that libemc returns as -1
    EIZO_FF300009_KEY_VIRTUAL_KEYS                = 0x0f, // bit mask
    EIZO_FF300009_KEY_PROFILE_TEXT                = 0x12,
    EIZO_FF300009_KEY_PROFILE_PICTURE             = 0x13,
    EIZO_FF300009_KEY_PROFILE_MOVIE               = 0x14,
    EIZO_FF300009_KEY_PROFILE_CUSTOM              = 0x15,
    EIZO_FF300009_KEY_PROFILE_SRGB                = 0x16,
    EIZO_FF300009_KEY_PROFILE_EXT                 = 0x17,
    EIZO_FF300009_KEY_PROFILE_VIEWER              = 0x18,
    EIZO_FF300009_KEY_PROFILE_CAL                 = 0x19,
    EIZO_FF300009_KEY_PROFILE_DICOM_CB            = 0x1a,
    EIZO_FF300009_KEY_PROFILE_DICOM_BB            = 0x1b,
    EIZO_FF300009_KEY_PROFILE_EMU                 = 0x1c,
    EIZO_FF300009_KEY_PROFILE_CAL1                = 0x1d,
    EIZO_FF300009_KEY_PROFILE_CAL2                = 0x1e,
    EIZO_FF300009_KEY_PROFILE_CAL3                = 0x1f,
    EIZO_FF300009_KEY_PROFILE_CAD                 = 0x22,
    EIZO_FF300009_KEY_PROFILE_CIE                 = 0x26,
    EIZO_FF300009_KEY_PROFILE_FL                  = 0x27,
    EIZO_FF300009_KEY_PROFILE_GAME                = 0x28,
    EIZO_FF300009_KEY_PROFILE_REC709              = 0x2b,
    EIZO_FF300009_KEY_PROFILE_EBU                 = 0x2c,
    EIZO_FF300009_KEY_PROFILE_SMPTE_C             = 0x2d,
    EIZO_FF300009_KEY_PROFILE_DCI                 = 0x2e,
    EIZO_FF300009_KEY_PROFILE_USER1               = 0x31,
    EIZO_FF300009_KEY_PROFILE_USER2               = 0x32,
    EIZO_FF300009_KEY_PROFILE_USER3               = 0x33,
    EIZO_FF300009_KEY_PROFILE_CG_CAL1             = 0x37,
    EIZO_FF300009_KEY_PROFILE_CG_CAL2             = 0x38,
    EIZO_FF300009_KEY_PROFILE_CG_CAL3             = 0x39,
    EIZO_FF300009_KEY_PROFILE_EYE_CARE            = 0x3a,
    EIZO_FF300009_KEY_PROFILE_ADOBE_RGB           = 0x3c,
    EIZO_FF300009_KEY_PROFILE_CINEMA              = 0x3d,
    EIZO_FF300009_KEY_PROFILE_PAPER               = 0x3e,
    EIZO_FF300009_KEY_PROFILE_HYBRID_GAMMA        = 0x40,
    EIZO_FF300009_KEY_PBYP_TYPE                   = 0x41,
    EIZO_FF300009_KEY_MEDIA_EMU_COUNT             = 0x43,
    EIZO_FF300009_KEY_PROFILE_ECO                 = 0x44,
    EIZO_FF300009_KEY_PROFILE_ALT                 = 0x46,
    EIZO_FF300009_KEY_3D_LUT_GRID_COUNT           = 0x47,
    EIZO_FF300009_KEY_PROFILE_DAY                 = 0x4a,
    EIZO_FF300009_KEY_PROFILE_NIGHT               = 0x4b,
    EIZO_FF300009_KEY_RESOLUTION                  = 0x4c,
    EIZO_FF300009_KEY_PROFILE_FPS1                = 0x4d,
    EIZO_FF300009_KEY_PROFILE_FPS2                = 0x4e,
    EIZO_FF300009_KEY_PROFILE_RTS                 = 0x4f,
    EIZO_FF300009_KEY_PROFILE_WEB                 = 0x50,
    EIZO_FF300009_KEY_PROFILE_COUNT               = 0x51,
    EIZO_FF300009_KEY_PROFILE_GAME_DARK_SCENE     = 0x54,
    EIZO_FF300009_KEY_PROFILE_GAME_LIGHT_SCENE    = 0x55,
    EIZO_FF300009_KEY_PROFILE_WEB_SRGB            = 0x56,
    EIZO_FF300009_KEY_SELF_CALIBRATION_SCHEDULE_TYPES = 0x57,
    EIZO_FF300009_KEY_PROFILE_USER                = 0x58,
    EIZO_FF300009_KEY_COLOR_PATCH_BIT_DEPTH       = 0x5f,
    EIZO_FF300009_KEY_FRONT_LUT_PRECISION         = 0x60,
    EIZO_FF300009_KEY_CENTER_CROSS_MARKER         = 0x63,
    EIZO_FF300009_KEY_BRIGHTNESS_CURVE_TYPE       = 0x64,
    EIZO_FF300009_KEY_DP_VERSION                  = 0x66,
    EIZO_FF300009_KEY_END                         = 0xff,
};

enum eizo_usage : uint32_t {
    EIZO_USAGE_AUDIO_VOLUME                 = 0x000c00e0,
    EIZO_USAGE_AUDIO_BALANCE                = 0x000c00e1,
    EIZO_USAGE_AUDIO_MUTE                   = 0x000c00e2,
    EIZO_USAGE_AUDIO_BASS                   = 0x000c00e3,
    EIZO_USAGE_AUDIO_TREBBLE                = 0x000c00e4,

    EIZO_USAGE_BRIGHTNESS                   = 0x00820010,
    EIZO_USAGE_CONTRAST                     = 0x00820012,
    EIZO_USAGE_GAIN_RED                     = 0x00820016,
    EIZO_USAGE_GAIN_GREEN                   = 0x00820018,
    EIZO_USAGE_GAIN_BLUE                    = 0x0082001a,
    EIZO_USAGE_HORIZONTAL_POSITION          = 0x00820020,
    EIZO_USAGE_VERTICAL_POSITION            = 0x00820030,
    EIZO_USAGE_VIDEO_BLACK_LEVEL_RED        = 0x0082006c,
    EIZO_USAGE_VIDEO_BLACK_LEVEL_GREEN      = 0x0082006e,
    EIZO_USAGE_VIDEO_BLACK_LEVEL_BLUE       = 0x00820070,
    EIZO_USAGE_HORIZONTAL_FREQUENCY         = 0x008200ac,
    EIZO_USAGE_VERTICAL_FREQUENCY           = 0x008200ae,
    EIZO_USAGE_SETTINGS                     = 0x008200B0,

    EIZO_USAGE_COLOR_TEMPERATURE            = 0xff000007,
    EIZO_USAGE_FF000009_OPTIONS             = 0xff000009,
    EIZO_USAGE_OSD_INDICATOR                = 0xff00000f,
    EIZO_USAGE_AUTO_ADJUST                  = 0xff000010,
    EIZO_USAGE_PROFILE                      = 0xff000015,
    EIZO_USAGE_PICTURE_IN_PICTURE_VISIBLE   = 0xff000025,
    EIZO_USAGE_VSYNC_MODE                   = 0xff00002f, // libemc.dll reads bit 15 as the DisplayPort version, 1.1 or 1.2
    EIZO_USAGE_EEPROM_ADDRESS               = 0xff000030,
    EIZO_USAGE_EEPROM_DATA                  = 0xff000031,
    EIZO_USAGE_SERIAL_PRODUCT_STRING_1      = 0xff000035,
    EIZO_USAGE_ASSET_TAG                    = 0xff000036,
    EIZO_USAGE_USAGE_TIME                   = 0xff000037,
    EIZO_USAGE_LUT_ADDRESS_1                = 0xff00003d, // selects what LUT_DATA_1 accesses
    EIZO_USAGE_LUT_DATA_1                   = 0xff00003e,
    EIZO_USAGE_COLOR_MATRIX_1               = 0xff00003f,
    EIZO_USAGE_LUT_10BIT_ADDRESS            = 0xff000041,
    EIZO_USAGE_LUT_10BIT_DATA               = 0xff000042,
    EIZO_USAGE_USAGE_TIME2                  = 0xff000047,
    EIZO_USAGE_CALIBRATION_STATE            = 0xff00004a,
    EIZO_USAGE_BACKLIGHT                    = 0xff00004b,
    EIZO_USAGE_RC_SELF_DIAGNOSIS            = 0xff00004e,
    EIZO_USAGE_RC_SELF_COMPENSATION_TARGET  = 0xff00004f,
    EIZO_USAGE_GAMMA                        = 0xff000066,
    EIZO_USAGE_6_COLORS_RED_HUE             = 0xff000067,
    EIZO_USAGE_6_COLORS_GREEN_HUE           = 0xff000068,
    EIZO_USAGE_6_COLORS_BLUE_HUE            = 0xff000069,
    EIZO_USAGE_6_COLORS_CYAN_HUE            = 0xff00006a,
    EIZO_USAGE_6_COLORS_MAGENTA_HUE         = 0xff00006b,
    EIZO_USAGE_6_COLORS_YELLOW_HUE          = 0xff00006c,
    EIZO_USAGE_6_COLORS_RED_SATURATION      = 0xff00006d,
    EIZO_USAGE_6_COLORS_GREEN_SATURATION    = 0xff00006e,
    EIZO_USAGE_6_COLORS_BLUE_SATURATION     = 0xff00006f,
    EIZO_USAGE_6_COLORS_CYAN_SATURATION     = 0xff000070,
    EIZO_USAGE_6_COLORS_MAGENTA_SATURATION  = 0xff000071,
    EIZO_USAGE_6_COLORS_YELLOW_SATURATION   = 0xff000072,
    EIZO_USAGE_OSD_TRANSLUCENCY             = 0xff000076,
    EIZO_USAGE_RC_SELF_COMPENSATION_BRIGHTNESS_PARAM = 0xff000077,
    EIZO_USAGE_RC_SELF_COMPENSATION_COLOR_BALANCE = 0xff000078,
    EIZO_USAGE_PANEL_TONE_CHAR_MEASURE_MODE = 0xff000079,
    EIZO_USAGE_MONO_MODEL_LUT_SELECT        = 0xff00007b,
    EIZO_USAGE_DESTINATION                  = 0xff00007c,
    EIZO_USAGE_6_COLORS_LIGHTNESS           = 0xff00007f,
    EIZO_USAGE_PHOTO_GAIN                   = 0xff000081,
    EIZO_USAGE_TEST_RED                     = 0xff000089,
    EIZO_USAGE_TEST_GREEN                   = 0xff00008a,
    EIZO_USAGE_TEST_BLUE                    = 0xff00008b,
    EIZO_USAGE_TEST                         = 0xff00008c,
    EIZO_USAGE_CLOCK                        = 0xff0000a0,
    EIZO_USAGE_CLOCK_PHASE                  = 0xff0000a1,
    EIZO_USAGE_HORIZONTAL_NATIVE_RESOLUTION = 0xff0000a2,
    EIZO_USAGE_VERTICAL_NATIVE_RESOLUTION   = 0xff0000a3,
    EIZO_USAGE_PICTURE_EXPANSION            = 0xff0000a5,
    EIZO_USAGE_BORDER_INTENSITY             = 0xff0000a7,
    EIZO_USAGE_OFF_TIMER_ENABLE             = 0xff0000a8,
    EIZO_USAGE_OFF_TIMER_TIME               = 0xff0000aa,
    EIZO_USAGE_CHROMATICITY_RED_X_Y         = 0xff0000ad, // 16 bit x and y, in 1/10000
    EIZO_USAGE_CHROMATICITY_GREEN_X_Y       = 0xff0000ae,
    EIZO_USAGE_CHROMATICITY_BLUE_X_Y        = 0xff0000af,
    EIZO_USAGE_CHROMATICITY_WHITE_X_Y       = 0xff0000b0,
    EIZO_USAGE_SATURATION                   = 0xff0000b3,
    EIZO_USAGE_HUE                          = 0xff0000b4,
    EIZO_USAGE_POWER                        = 0xff0000b8,
    EIZO_USAGE_AUTO_ECOVIEW                 = 0xff0000b9,
    EIZO_USAGE_OSD_LANGUAGE                 = 0xff0000bc,
    EIZO_USAGE_PRODUCT_STRING               = 0xff0000c3,
    EIZO_USAGE_SRGB_BRIGHT                  = 0xff0000c4,
    EIZO_USAGE_EMERGENCY_POWER              = 0xff0000c5,
    EIZO_USAGE_INPUT_SIGNAL_MODE            = 0xff0000c9,
    EIZO_USAGE_HORIZONTAL_RESOLUTION        = 0xff0000ca,
    EIZO_USAGE_VERTICAL_RESOLUTION          = 0xff0000cb,
    EIZO_USAGE_UNKNOWN_KEY_VALUE_PAIRS_1    = 0xff0000ce,
    EIZO_USAGE_FIRMWARE_VERSION_2           = 0xff0000d2, // used if the firmware version file can't be read
    EIZO_USAGE_POWER_LED                    = 0xff0000d3,
    EIZO_USAGE_BOOT_LOGO                    = 0xff0000d4,
    EIZO_USAGE_FIRMWARE_VERSION             = 0xff0000d8,
    EIZO_USAGE_ENABLE_DC5V_OUTPUT           = 0xff0000d9,
    EIZO_USAGE_UDI                          = 0xff0000e5,
    EIZO_USAGE_MP_TAG                       = 0xff0000f1,
    EIZO_USAGE_FLAVOR                       = 0xff0000f2,
    EIZO_USAGE_MODE                         = 0xff0000f3,
    EIZO_USAGE_MODE_SKIP                    = 0xff0000f4,
    EIZO_USAGE_IIS_MODE                     = 0xff0000f5,
    EIZO_USAGE_COLOR_ROUTE_COUNT            = 0xff0000f6,
    EIZO_USAGE_IIS_AREA_COUNT               = 0xff0000f7,
    EIZO_USAGE_IIS_AREA                     = 0xff0000f8,
    EIZO_USAGE_MODE_OF_OUTPUT_SEGMENT       = 0xff0000fa,

    EIZO_USAGE_COLOR_MATRIX_2_SELECT        = 0xff010001, // bit mask, selects what COLOR_MATRIX_2 accesses
    EIZO_USAGE_COLOR_MATRIX_2               = 0xff010002,
    EIZO_USAGE_CALIBRATION_EXECUTION_TIME_1 = 0xff010005, // preferred over 2 and 3
    EIZO_USAGE_CALIBRATION_ALERT_TIME       = 0xff010006,
    EIZO_USAGE_BRIGHT_REG_OP                = 0xff010007,
    EIZO_USAGE_6_COLORS_HUE_SATURATION      = 0xff010008, // 6 hues, then 6 saturations, 16 bits each
    EIZO_USAGE_PIP_PROFILE                  = 0xff010009,
    EIZO_USAGE_DIMMER_OUT                   = 0xff01000a,
    EIZO_USAGE_ECOVIEW_SENSOR               = 0xff01000c,
    EIZO_USAGE_MONITOR_DIRECTION            = 0xff010031,
    EIZO_USAGE_PROFILE_NAME_INDEX           = 0xff010033,
    EIZO_USAGE_PROFILE_NAME                 = 0xff010034,
    EIZO_USAGE_DDCCI_SETTING                = 0xff010037,
    EIZO_USAGE_PROFILE_SKIP_1               = 0xff010039,
    EIZO_USAGE_TEMPERATURE_1                = 0xff01003a,
    EIZO_USAGE_SIGNAL_TYPE_SELECTION        = 0xff01003b,
    EIZO_USAGE_BUTTON                       = 0xff01003d,
    EIZO_USAGE_SHARPNESS_NC2                = 0xff01003f,
    EIZO_USAGE_SPLIT_DISPLAY_MODE           = 0xff010040,
    EIZO_USAGE_OSD_KEY_LOCK                 = 0xff010044,
    EIZO_USAGE_OSD_ALL_KEY_LOCK             = 0xff010045,
    EIZO_USAGE_GAMMA_INDEX                  = 0xff010046,
    EIZO_USAGE_INPUT_PORT                   = 0xff010048,
    EIZO_USAGE_FIX_COLOR_BANDING            = 0xff010049,
    EIZO_USAGE_OVERDRIVE                    = 0xff01004a,
    EIZO_USAGE_GAMUT_INDEX                  = 0xff01004f,
    EIZO_USAGE_SYSTEM_CHROMATICITY          = 0xff010050, // x and y of red, green, blue and white, like CHROMATICITY_*
    EIZO_USAGE_SYSTEM_CHROMATICITY_ROLLBACK = 0xff010051,
    EIZO_USAGE_COLOR_DISABLE                = 0xff010052,
    EIZO_USAGE_AUTO_INPUT                   = 0xff010053,
    EIZO_USAGE_POWER_SAVE                   = 0xff010054,
    EIZO_USAGE_TEMPERATURE_2                = 0xff010055,
    EIZO_USAGE_SUBPIXEL_DRIVE               = 0xff010056,
    EIZO_USAGE_AUTO_ECOVIEW_SETTINGS        = 0xff010057,
    EIZO_USAGE_EV_AVAILABLE_CUSTOM_KEY_LOCK_OFFSET_SIZE = 0xff010058,
    EIZO_USAGE_EV_AVAILABLE_CUSTOM_KEY_LOCK_DATA = 0xff010059,
    EIZO_USAGE_EV_CUSTOM_KEY_LOCK           = 0xff01005a,
    EIZO_USAGE_SUPER_RESOLUTION             = 0xff01005b,
    EIZO_USAGE_DUE_BRIGHT_IMPROVE_SETTING   = 0xff01005d,
    EIZO_USAGE_SIGNAL_INFORMATION           = 0xff010060,
    EIZO_USAGE_PIXEL_ERROR_ANALYZER         = 0xff010061,
    EIZO_USAGE_CLIPPING                     = 0xff010064,
    EIZO_USAGE_CANDELA_1                    = 0xff010065,
    EIZO_USAGE_CANDELA_PARAMETER            = 0xff010066,
    EIZO_USAGE_MAX_CANDELA                  = 0xff010067,
    EIZO_USAGE_USB_POWER_SAVE               = 0xff010068,
    EIZO_USAGE_DUE_PRIORITY                 = 0xff010069,
    EIZO_USAGE_REGISTERED_LICENSE           = 0xff01006a,
    EIZO_USAGE_RANGE_EXTENSION_SETTING      = 0xff01006b,
    EIZO_USAGE_XYZ_FORMAT                   = 0xff01006c,
    EIZO_USAGE_2ND_POWER_OFF_TIME           = 0xff01006d, // 32 bit hours, 8 bit minutes
    EIZO_USAGE_POWER_SAVE_TIME              = 0xff01006e, // 32 bit hours, 8 bit minutes
    EIZO_USAGE_KEY_PUSH_COUNT               = 0xff01006f,
    EIZO_USAGE_USB_POWER_DELIVERY           = 0xff010072,
    EIZO_USAGE_USB_SELECTION                = 0xff010073,
    EIZO_USAGE_KVM_SWITCH                   = 0xff010074,
    EIZO_USAGE_PIP_SHORTCUT_KEY_VISIBLE     = 0xff010075,
    EIZO_USAGE_RC_SIGNAL_SELECT_SUPPORT_MODE = 0xff010076,
    EIZO_USAGE_HYBRID_GAMMA_PIXEL           = 0xff010077,
    EIZO_USAGE_AUTO_ECOVIEW_SETTINGS_V2     = 0xff010078,
    EIZO_USAGE_LUT_ADDRESS_2                = 0xff01008e,
    EIZO_USAGE_LUT_DATA_2                   = 0xff01008f,
    EIZO_USAGE_RC_CORRELATION_SENSOR_SN     = 0xff01009b,
    EIZO_USAGE_RC_CORRELATION_DATA          = 0xff01009c,
    EIZO_USAGE_UNIFORMITY_ENABLE            = 0xff01009d,
    EIZO_USAGE_SAVE                         = 0xff0100a0,
    EIZO_USAGE_FACTORY_RESET                = 0xff0100a1,
    EIZO_USAGE_COLOR_PATCH                  = 0xff0100a3,
    EIZO_USAGE_TIMEOUT_KEY_LOCK             = 0xff0100a4,
    EIZO_USAGE_COPY_CALIBRATION_DATA        = 0xff0100a5,
    EIZO_USAGE_IFS_CALIBRATION_WINDOW       = 0xff0100a6,
    EIZO_USAGE_3D_LUT_ENABLE                = 0xff0100b0,
    EIZO_USAGE_3D_LUT_ADDRESS_1             = 0xff0100b1, // selects what 3D_LUT_DATA_1 accesses
    EIZO_USAGE_3D_LUT_DATA_1                = 0xff0100b2, // 128 bytes
    EIZO_USAGE_3D_LUT_ADDRESS_2             = 0xff0100b8, // selects what 3D_LUT_DATA_2 accesses
    EIZO_USAGE_3D_LUT_DATA_2                = 0xff0100b9, // 512 bytes
    EIZO_USAGE_BACKLIGHT_LIGHTING_TIME      = 0xff0100c1,
    EIZO_USAGE_BLACK_INSERTION              = 0xff0100c5,
    EIZO_USAGE_PSEUDO_INTERLACE             = 0xff0100c6,
    EIZO_USAGE_RANGE_EXTENSION              = 0xff0100c7,
    EIZO_USAGE_SIGNAL_FORMAT                = 0xff0100ca,
    EIZO_USAGE_SIGNAL_RESOLUTION            = 0xff0100cb,
    EIZO_USAGE_BLACK_LEVEL_RGB              = 0xff0100cc,
    EIZO_USAGE_BLACK_LEVEL                  = 0xff0100cd,
    EIZO_USAGE_SAFE_AREA_MARKER             = 0xff0100ce,
    EIZO_USAGE_3D_LUT_SELECTION             = 0xff0100cf,
    EIZO_USAGE_COLOR_MATRIX_COUNT           = 0xff0100d0,
    EIZO_USAGE_COLOR_MATRIX_INDEX           = 0xff0100d1,
    EIZO_USAGE_COLOR_MATRIX_INDEXED_16BIT   = 0xff0100d2,
    EIZO_USAGE_COLOR_MATRIX_INDEXED_32BIT   = 0xff0100d7,
    EIZO_USAGE_COLOR_MATRIX_32              = 0xff0100d8,
    EIZO_USAGE_MODE_NAME_INDEX              = 0xff0100db,
    EIZO_USAGE_MODE_NAME                    = 0xff0100dc,
    EIZO_USAGE_PROFILE_SKIP_2               = 0xff0100dd,
    EIZO_USAGE_COLOR_TEMPERATURE_INDEX      = 0xff0100df,
    EIZO_USAGE_CONTRAST_ENHANCER            = 0xff0100e0,
    EIZO_USAGE_ECOVIEW_OPTIMIZER_V2         = 0xff0100eb,
    EIZO_USAGE_MEDIA_EMU_SELECTION          = 0xff0100f5, // 1D LUT index + 1, 3D LUT index + 1
    EIZO_USAGE_EV_ACTIVE_WINDOW             = 0xff0100f9,
    EIZO_USAGE_EV_PICTURE_BY_PICTURE_LAYOUT = 0xff0100fa,
    EIZO_USAGE_WHOLE_WINDOW_COLOR_SETTING   = 0xff0100fb,
    EIZO_USAGE_WINDOW_HIGHLIGHT             = 0xff0100fc,
    EIZO_USAGE_MONOCHROME_CONVERSION        = 0xff0100fd,
    EIZO_USAGE_COMPATABILITY_MODE           = 0xff0100fe,
    EIZO_USAGE_OSD_ROTATION                 = 0xff0100ff,
    EIZO_USAGE_TARGET_SELECTION             = 0xff010100,
    EIZO_USAGE_LAYOUT                       = 0xff010101,
    EIZO_USAGE_ENABLED_OUTPUT_SEGMENTS      = 0xff010102, // bit mask
    EIZO_USAGE_OUTPUT_SEGMENT               = 0xff010103,
    EIZO_USAGE_OUTPUT_SEGMENT_PROPERTY      = 0xff010105,
    EIZO_USAGE_GENERIC_REPORT               = 0xff010108,
    EIZO_USAGE_LUMINANCE_TYPE               = 0xff010109,
    EIZO_USAGE_SIGNAL_INFO_FRAME            = 0xff01010a,
    EIZO_USAGE_CANDELA_OSD_RANGE_HDR        = 0xff01010b,
    EIZO_USAGE_CANDELA_2                    = 0xff01010c,
    EIZO_USAGE_FIRMWARE_ROM_ADDRESS         = 0xff01010d, // selects what FIRMWARE_ROM_DATA returns, up to 2 or 4 MB
    EIZO_USAGE_FIRMWARE_ROM_DATA            = 0xff01010e, // 8051 machine code.
    EIZO_USAGE_FRONT_LUT                    = 0xff01010f,
    EIZO_USAGE_COLOR_PATCH_FIXED            = 0xff010110,
    EIZO_USAGE_DIAGONAL_FREQUENCY           = 0xff010111,
    EIZO_USAGE_FRONT_KEY_SHORTCUT           = 0xff010112,
    EIZO_USAGE_LUMINANCE_WARNING            = 0xff010113,
    EIZO_USAGE_HLG_SYSTEM_GAMMA             = 0xff010114,
    EIZO_USAGE_OSD_INFORMATION              = 0xff010115,
    EIZO_USAGE_BLUE_ONLY                    = 0xff010117,
    EIZO_USAGE_BLACK_LEVEL_LIFT             = 0xff010119,
    EIZO_USAGE_LIMITED_109_SETTING          = 0xff01011a,
    EIZO_USAGE_DSHOT                        = 0xff01011b,
    EIZO_USAGE_QUICK_CHECK                  = 0xff01011d,
    EIZO_USAGE_SYNC_SIGNAL_ENABLE           = 0xff01011e,
    EIZO_USAGE_SYSTEM_CHROMATICITY_ALL      = 0xff01011f,
    EIZO_USAGE_SYSTEM_CHROMATICITY_ALL_ROLLBACK = 0xff010120,
    EIZO_USAGE_INSTANT_BRIGHTNESS_BOOSTER   = 0xff010121,
    EIZO_USAGE_FIRMWARE_ROM_REQUEST_2       = 0xff010122, // 9 bytes
    EIZO_USAGE_FIRMWARE_ROM_DATA_2          = 0xff010123, // same as FIRMWARE_ROM_DATA?
    EIZO_USAGE_OSD_DISPLAY_FIRMWARE_VERSIONS = 0xff010124,
    EIZO_USAGE_INPUT_PORT_INTERLOCKED_WITH_USB_SELECTION = 0xff010125,
    EIZO_USAGE_ACCUMULATED_DIMMER_OUT       = 0xff010126,
    EIZO_USAGE_SPLIT_DISPLAY_SETTINGS       = 0xff01012b,
    EIZO_USAGE_BRIGHTNESS_TABLE             = 0xff01012c,
    EIZO_USAGE_ECOVIEW_DIMMER_OUT           = 0xff01012d,
    EIZO_USAGE_PIXEL_INSPECTION             = 0xff01012e,
    EIZO_USAGE_INPUT_SIGNAL_DISPLAY_AREA    = 0xff010134,

    EIZO_USAGE_DEBUG_MODE                   = 0xff020006,
    EIZO_USAGE_FRONT_LUT_ENABLED            = 0xff02000d,
    EIZO_USAGE_DUE_ENABLED                  = 0xff02000e,
    EIZO_USAGE_MAX_CANDELA_ROLLBACK         = 0xff02001f,
    EIZO_USAGE_PAGED_DATA_2_CHECKSUM_V2     = 0xff02001a, // only in debug mode
    EIZO_USAGE_COLOR_MATRIX_ENABLE          = 0xff02002b,
    EIZO_USAGE_BACKLIGHT_REPLACE_INFO_1     = 0xff02002e,
    EIZO_USAGE_EDID_INDEX                   = 0xff020033,
    EIZO_USAGE_EDID                         = 0xff020034,
    EIZO_USAGE_MANUFACTURE_WEEK_YEAR        = 0xff020035, // week, year - 1990
    EIZO_USAGE_SERIAL_STRING                = 0xff020036,
    EIZO_USAGE_EDID_DDC_WRITE               = 0xff020037,
    EIZO_USAGE_PAGED_DATA_2_CHECKSUM        = 0xff02003e, // probably minus the sum of the bytes of all pages, like PAGED_DATA_1_CHECKSUM
    EIZO_USAGE_BACKLIGHT_REPLACE_INFO_2     = 0xff02003f,
    EIZO_USAGE_AGING_MODE                   = 0xff020044,
    EIZO_USAGE_GAMMA_TC_STATUS              = 0xff020047,
    EIZO_USAGE_GAMMA_TC_PARAMETER           = 0xff020048,
    EIZO_USAGE_DUE_TC_STATUS                = 0xff020049,
    EIZO_USAGE_FACTORY_PANEL_LUMINANCE      = 0xff020055, // 16 bit white, red, green and blue, in 0.1 cd/m2
    EIZO_USAGE_PAGED_DATA_2_INDEX_V2        = 0xff020058, // EV2760 and EV2785, instead of PAGED_DATA_2_INDEX
    EIZO_USAGE_PAGED_DATA_2_V2              = 0xff020059, // 512 bytes, 256 increasing 16 bit values, little endian. Can only be read in DEBUG_MODE
    EIZO_USAGE_PAGED_DATA_1_INDEX           = 0xff02005a, // selects what PAGED_DATA_1 returns. What the data is for is unknown
    EIZO_USAGE_PAGED_DATA_1                 = 0xff02005b,
    EIZO_USAGE_PAGED_DATA_1_CHECKSUM        = 0xff02005c, // minus the sum of the bytes of all pages
    EIZO_USAGE_PAGED_DATA_2_INDEX           = 0xff02005d, // selects what PAGED_DATA_2 returns
    EIZO_USAGE_PAGED_DATA_2                 = 0xff02005e, // a LUT, curves of 74 points of 16 bits, big endian. The EV2456 has packed 12 bit values
    EIZO_USAGE_REAR_LUT                     = 0xff020082,
    EIZO_USAGE_REAR_LUT_DIRECT_WITH_ROM     = 0xff020083,
    EIZO_USAGE_FILE_REQUEST                 = 0xff0200c2, // 6 character file name, 16 bit unknown, 16 bit block number. Selects what FILE_INFO and FILE_DATA return
    EIZO_USAGE_FILE_INFO                    = 0xff0200c3,
    EIZO_USAGE_FILE_DATA_1                  = 0xff0200c4, // 128 bytes
    EIZO_USAGE_FILE_DATA_2                  = 0xff0200c7, // 512 bytes
    EIZO_USAGE_GAIN_DEFINITION_UNKNOWN      = 0xff0200dc,
    EIZO_USAGE_GAIN_DEFINITION_DATA         = 0xff0200dd, // 8 bit red, green and blue for each color temperature
    EIZO_USAGE_PAGED_DATA_3_CHECKSUM        = 0xff0200e3, // minus the sum of the bytes of all pages
    EIZO_USAGE_PAGED_DATA_3_INDEX           = 0xff0200e4, // selects what PAGED_DATA_3 returns
    EIZO_USAGE_PAGED_DATA_3                 = 0xff0200e5, // 256 bytes
    EIZO_USAGE_PAGED_DATA_3_INDEX_V2        = 0xff0200e6, // EV2785, instead of PAGED_DATA_3_INDEX
    EIZO_USAGE_PAGED_DATA_3_V2              = 0xff0200e7, // 512 bytes
    EIZO_USAGE_FILE_READ                    = 0xff0200fd, // preferred over FILE_DATA
    EIZO_USAGE_FILE_WRITE                   = 0xff0200fe,
    EIZO_USAGE_ADJUSTMENT_ID                = 0xff020100,
    EIZO_USAGE_HDCP_AUTHENTICATION_STATUS   = 0xff02010c,
    EIZO_USAGE_USB_POWER_DELIVERY_AD_VALUE  = 0xff020115,

    EIZO_USAGE_SELF_QC_CALIBRATION          = 0xff030001,
    EIZO_USAGE_MEASURE_AMBIENT_LIGHT        = 0xff030002,
    EIZO_USAGE_SELF_QC_GSC                  = 0xff030003,
    EIZO_USAGE_SELF_QC_LEA                  = 0xff030004,
    EIZO_USAGE_SELF_CALIBRATION_TARGET_1    = 0xff030020,
    EIZO_USAGE_SELF_CALIBRATION_TARGET_COLOR_MODE = 0xff030021,
    EIZO_USAGE_SELF_QC_CAL_SCHEDULE         = 0xff030022,
    EIZO_USAGE_SELF_CALIBRATION_CLOCK_TIME  = 0xff030023,
    EIZO_USAGE_SELF_QC_CAL_TARGET_1         = 0xff030024, // used if 2 is not supported
    EIZO_USAGE_SELF_CORRECTION              = 0xff030025,
    EIZO_USAGE_SELF_CALIBRATION_TARGET_2    = 0xff030026,
    EIZO_USAGE_SELF_TARGET_PAIRING          = 0xff030027,
    EIZO_USAGE_SELF_QC_CAL_TARGET_2         = 0xff030028,
    EIZO_USAGE_SELF_NEXT_SCHEDULE           = 0xff030029,
    EIZO_USAGE_SELF_TARGET_ENABLE           = 0xff03002a,
    EIZO_USAGE_SELF_CALIBRATION_TARGET_3    = 0xff03002b,
    EIZO_USAGE_SELF_QC_GSC_SCHEDULE         = 0xff030030,
    EIZO_USAGE_SELF_QC_GSC_TARGET_1         = 0xff030031,
    EIZO_USAGE_SELF_QC_GSC_TARGET_2         = 0xff030032,
    EIZO_USAGE_SELF_QC_LEA_MEAS_TIMING      = 0xff030040,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_1    = 0xff030050,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_TIME = 0xff030051,
    EIZO_USAGE_SELF_CALIBRATION_ELAPSED_TIME_1 = 0xff030052, // used if reading 2 fails
    EIZO_USAGE_SELF_CALIBRATION_RESULT_AMBIENT_LIGHT = 0xff030053,
    EIZO_USAGE_SELF_QC_CAL_LAST_TARGET_1    = 0xff030054, // used if 2 is not supported
    EIZO_USAGE_SELF_QC_CAL_RESULT_1         = 0xff030055, // used if 2 is not supported
    EIZO_USAGE_SELF_CORRECTION_RESULT       = 0xff030056,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_SETTING_1 = 0xff030057,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_2    = 0xff030058,
    EIZO_USAGE_CALIBRATION_EXECUTION_TIME_2 = 0xff030059, // 16 bit, used if 1 and 3 are not supported
    EIZO_USAGE_SELF_QC_CAL_LAST_TARGET_2    = 0xff03005a,
    EIZO_USAGE_SELF_QC_CAL_RESULT_2         = 0xff03005b,
    EIZO_USAGE_CALIBRATION_EXECUTION_TIME_3 = 0xff03005c, // 32 bit, used if 1 is not supported
    EIZO_USAGE_SELF_CALIBRATION_ELAPSED_TIME_2 = 0xff03005d,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_3    = 0xff03005e,
    EIZO_USAGE_SELF_QC_GSC_LAST_TARGET_1    = 0xff030060,
    EIZO_USAGE_SELF_QC_GSC_RESULT_1         = 0xff030061,
    EIZO_USAGE_SELF_QC_GSC_LAST_TARGET_2    = 0xff030062,
    EIZO_USAGE_SELF_QC_GSC_RESULT_2         = 0xff030063,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_SETTING_2 = 0xff030070,
    EIZO_USAGE_SELF_CALIBRATION_RESULT_4    = 0xff030071,
    EIZO_USAGE_SELF_CALIBRATION_MUTEX       = 0xff030080, // {u8 owner, u8 value}, owner 0 is free. The value is chosen by the caller
    EIZO_USAGE_SELF_CALIBRATION_CONTROL_COLOR_MODE = 0xff030081,
    EIZO_USAGE_GAMMA_ADJUSTMENT_STATE       = 0xff030082,
    EIZO_USAGE_AMBIENT_LIGHT_CANCEL_ON_SELF_CALIBRATION = 0xff030083,
    EIZO_USAGE_SELF_INDEX                   = 0xff030084, // used if SELF_CALIBRATION_CONTROL_COLOR_MODE is not supported
    EIZO_USAGE_SELF_TARGET_INDEX            = 0xff030085,
    EIZO_USAGE_SELF_QC_RECALIBRATION_FOR_GSC_ERROR = 0xff030086,
    EIZO_USAGE_SELF_QC_LEA_DATA             = 0xff030090,
    EIZO_USAGE_USAGE_TIME_RTC               = 0xff030092,
    EIZO_USAGE_SELF_SCHEDULE_MENU_LOCK      = 0xff0300a0,
    EIZO_USAGE_SELF_CALIBRATION_AGING_TIME  = 0xff0300e0,

    EIZO_USAGE_ACC_SENSOR_DATA              = 0xff100030,
    EIZO_USAGE_ECOVIEW_SENSE                = 0xff100040,
    EIZO_USAGE_ECOVIEW_SENSE_STATUS         = 0xff100041,
    EIZO_USAGE_ECOVIEW_SENSE_LEVEL          = 0xff100042,
    EIZO_USAGE_ECOVIEW_SENSE_CONTROL        = 0xff100043,
    EIZO_USAGE_ECOVIEW_SENSE_TIME           = 0xff100044,
    EIZO_USAGE_ECOVIEW_SENSE_POWER_STATE    = 0xff100045,
    EIZO_USAGE_TEMPERATURE_3                = 0xff100070,
    EIZO_USAGE_TEMPERATURE_4                = 0xff100072,
    EIZO_USAGE_HAS_SENSOR                   = 0xff1000f0,

    EIZO_USAGE_WALL_LIGHT_STATUS            = 0xff230020,
    EIZO_USAGE_WALL_LIGHT_BRIGHTNESS        = 0xff230021,

    EIZO_USAGE_SECONDARY_DESCRIPTOR         = 0xff300001,
    EIZO_USAGE_SET_VALUE                    = 0xff300002,
    EIZO_USAGE_GET_VALUE                    = 0xff300003,
    EIZO_USAGE_SET_VALUE_V2                 = 0xff300004,
    EIZO_USAGE_GET_VALUE_V2                 = 0xff300005,
    EIZO_USAGE_HANDLE_COUNTER               = 0xff300006,
    EIZO_USAGE_VERIFY_LAST_REQUEST          = 0xff300007,
    EIZO_USAGE_SERIAL_PRODUCT_STRING_2      = 0xff300008,
    EIZO_USAGE_UNKNOWN_KEY_VALUE_PAIRS_2    = 0xff300009,
    EIZO_USAGE_LOCK_OWNER                   = 0xff30000a, // set with the handle counter, clear with 0
    EIZO_USAGE_LOCKED_SET_VALUE             = 0xff30000b,
    EIZO_USAGE_LOCKED_GET_VALUE             = 0xff30000c,
    EIZO_USAGE_LOCKED_SET_VALUE_V2          = 0xff30000d,
    EIZO_USAGE_LOCKED_GET_VALUE_V2          = 0xff30000e,
};

// These values are only valid for the ev2760.
enum eizo_eeprom_address : uint16_t {
    EIZO_EEPROM_ADDRESS_PRODUCT_STRING_1   = 0x001e,
    EIZO_EEPROM_ADDRESS_SERIAL_STRING      = 0x0026,
    EIZO_EEPROM_ADDRESS_PRODUCT_STRING_2   = 0x002e,
    EIZO_EEPROM_ADDRESS_BOOT_LOGO          = 0x00bb,
    EIZO_EEPROM_ADDRESS_OSD_MENU_LOCK      = 0x00bc,
    EIZO_EEPROM_ADDRESS_OSD_KEY_LOCK       = 0x00bd,
    EIZO_EEPROM_ADDRESS_AUTO_ECOVIEW       = 0x00c0,
    EIZO_EEPROM_ADDRESS_ECOVIEW_OPT2       = 0x00c1,
    EIZO_EEPROM_ADDRESS_VOLUME             = 0x00c2,
    EIZO_EEPROM_ADDRESS_SOUND_SOURCE       = 0x00c6,
    EIZO_EEPROM_ADDRESS_PROFILE            = 0x00d1,
    EIZO_EEPROM_ADDRESS_BRIGHTNESS         = 0x00d3,
    EIZO_EEPROM_ADDRESS_CONTRAST           = 0x00d4,
    EIZO_EEPROM_ADDRESS_COLOR_TEMPERATURE  = 0x00d5,
    EIZO_EEPROM_ADDRESS_GAMMA              = 0x00d6,
    EIZO_EEPROM_ADDRESS_SATURATION         = 0x00d7,
    EIZO_EEPROM_ADDRESS_HUE                = 0x00d8,
    EIZO_EEPROM_ADDRESS_GAIN_RED           = 0x00da,
    EIZO_EEPROM_ADDRESS_GAIN_GREEN         = 0x00db,
    EIZO_EEPROM_ADDRESS_GAIN_BLUE          = 0x00dc,
    EIZO_EEPROM_ADDRESS_SUPER_RESOLUTION   = 0x00dd,
    EIZO_EEPROM_ADDRESS_POWER_SAVE         = 0x0115,
    EIZO_EEPROM_ADDRESS_PICTURE_EXPANSION  = 0x011a,
    EIZO_EEPROM_ADDRESS_POWER_INDICATOR    = 0x011b,
    EIZO_EEPROM_ADDRESS_OSD_LANGUAGE       = 0x011f,
    EIZO_EEPROM_ADDRESS_INPUT_COLOR_FORMAT = 0x0124,
    EIZO_EEPROM_ADDRESS_INPUT_RANGE        = 0x0125,
    EIZO_EEPROM_ADDRESS_OSD_ROTATION       = 0x0126,

    // There is an eep address that is used to enable or
    // disable the OSD input indicator that shows up when
    // switching input sources. The address value is not
    // know, however.
    // EIZO_EEP_ADDRESS_OSD_INPUT_INDICATOR,
};

enum eizo_ff000009_options : uint16_t {
    EIZO_FF000009_OPTIONS_INPUT_PRIORITY_MANUAL = 16,
    EIZO_FF000009_OPTIONS_DVI_DMPM_DISABLED = 32,
    EIZO_FF000009_OPTIONS_INPUT_PRIORITY_2_OVER_1 = 1024,
    EIZO_FF000009_OPTIONS_OSD_BEEP_DISABLED = 2048,
};

struct [[gnu::packed]] eizo_descriptor_report {
    uint8_t  report_id;
    uint16_t offset;
    uint16_t length;
    uint8_t  desc[512];
};
static_assert(sizeof(struct eizo_descriptor_report) == 517);

struct [[gnu::packed]] eizo_value_report {
    uint8_t  report_id;
    uint32_t usage;
    uint16_t counter;
    uint8_t  value[512];
};
static_assert(sizeof(struct eizo_value_report) == 519);

struct [[gnu::packed]] eizo_counter_report {
    uint8_t  report_id;
    uint16_t counter;
};
static_assert(sizeof(struct eizo_counter_report) == 3);

struct [[gnu::packed]] eizo_verify_report {
    uint8_t  report_id;
    uint32_t usage;
    uint16_t counter;
    uint8_t  result;
};
static_assert(sizeof(struct eizo_verify_report) == 8);

struct eizo_control {
    enum eizo_usage usage;
    int32_t logical_minimum;
    int32_t logical_maximum;
    uint32_t report_id;
    uint32_t report_size;
    uint32_t report_count;
};

static inline uint32_t
eizo_swap_usage(uint32_t value)
{
#if BYTE_ORDER == LITTLE_ENDIAN
    return value << 16 | value >> 16;
#elif BYTE_ORDER == BIG_ENDIAN
    return (value & 0x00ff00ff) << 8 | (value & 0xff00ff00) >> 8;
#else
#error "Unknown Endian"
#endif
}

const struct eizo_control *
eizo_control_find(const struct eizo_handle *handle, enum eizo_usage usage);

size_t
eizo_get_controls(const struct eizo_handle *handle, const struct eizo_control **ctrl);

const char *
eizo_usage_to_string(enum eizo_usage usage);

enum eizo_result
eizo_get_secondary_descriptor(struct eizo_handle *handle, uint8_t *dst, size_t *size);

enum eizo_result
eizo_get_value(struct eizo_handle *handle, enum eizo_usage usage, uint8_t *value, size_t len);

enum eizo_result
eizo_set_value(struct eizo_handle *handle, enum eizo_usage usage, uint8_t *value, size_t len);

enum eizo_result
eizo_get_ff300009(struct eizo_handle *handle, uint8_t *info, int *size);

enum eizo_result
eizo_get_available_custom_key_lock_raw(struct eizo_handle *handle, uint8_t **ptr, size_t *len);

enum eizo_result
eizo_parse_descriptor(
    const uint8_t *desc,
    size_t desc_len,
    struct eizo_control *control,
    size_t *control_len);
