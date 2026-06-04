// JetConfig.hpp - Configuration for Seeed Studio XIAO ESP32-S3 with Round Display
// Display: 240x240 RGB565, GC9A01 controller

// Tile buffer - useful for partial display updates
#define RENDER_TILE_BUFFER 0
#define TILE_WIDTH 32
#define TILE_HEIGHT 32

// Z calculation - FAST_Z calculates per triangle instead of per pixel
#define FAST_Z 1
#define LAZY_Z 0

// Alpha/transparency options
#define SCREEN_DOOR_ALPHA 1
#define SKIP_ZERO_AREA_TRIANGLES 1
#define NOISE_ALPHA 0

// Depth handling - disable Z-buffer to save memory, use triangle sorting instead
#define Z_BUFFERING 0
#define SORT_TRIANGLES 1
#define SORT_SCENE_OBJECTS 1
#define SORT_SCENE_REVERSE 1

// Depth fog effect - disabled for performance
#define DEPTH_ALPHA_BLEND 0

// Texture mapping - disabled for now, enable if needed
#define TEXTURE_MAPPING 0
#define PERSPECTIVE_CORRECT_TEXTURES 0
#define BILINEAR_FILTER 0

// Lighting - enable for nice shading
#define LIGHTING 1
#define Z_BRIGHTNESS 0

// Camera settings
#define FLOAT_CAMERA_ANGLES 1
#define FLOAT_SIN_CACHE_SCALE 10
#define FLOAT_TAN_CACHE_SCALE 1

// Post-processing - CRT and cell shading don't need extra buffer
#define POSTFX_CRT 0
#define POSTFX_CELLSHADING 0

// Post-processing requiring extra buffer
#define POSTFX_ANTIALIASING 0  // FXAA - lightweight single-pass edge smoothing
#define POSTFX_BLOOM 0
#define POSTFX_MOTION_BLUR 0
#define POSTFX_CHROMATIC 0
#define POSTFX_PIXELATE 0

// Debug
#define DEBUG_OVERDRAW 0

// Effect parameters
#define CRT_SCANLINE_INTENSITY 48
#define MOTION_BLUR_STRENGTH 50
#define CHROMATIC_OFFSET 2
#define PIXELATE_SIZE 4
#define CELLSHADING_CELL_BITS 4

// Brightness settings for Z_BRIGHTNESS
#define zBrightFar (1600 * 8)
#define zBrightNear (200 * 8)
#define zBrightScale 48

// Depth fog settings
#define depthFogFar (2048 * 8)
#define depthFogNear (1024 * 8)

// Buffer modes - full resolution for 240x240 (it's small enough)
#define HALF_WIDTH_BUFFERS 0
#define FIELD_BUFFERS 0
#define CHECKERBOARD_MODE 0
#define CHECKERBOARD_RECONSTRUCTION 0

// Picking - disabled to save memory
#define MAX_PICK_QUERIES 0

// ESP32 platform detection
#if defined(ESP_PLATFORM)
#define ESP32
#endif
