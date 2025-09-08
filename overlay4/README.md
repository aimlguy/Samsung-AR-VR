# Overlay4 (Yellow) Implementation

This is a fourth overlay implementation for the OpenXR overlay extension project. It builds on the same architecture as the other three overlays but uses a yellow color scheme for differentiation.

## Implementation Details

1. **Color**: Uses yellow (RGB 0.9, 0.9, 0.0) with 80% opacity (alpha 0.8)
2. **GPU-Accelerated Color Processing**: 
   - Uses OpenGL ES 3.0 fragment shaders for efficient color rendering
   - Color values are processed directly on the GPU using uniform variables
   - Alpha blending is handled in the shader via `FragColor = vec4(color, alpha);`
   - This shader-based approach offloads color processing to the GPU rather than CPU
   
3. **Performance Characteristics**:
   - Maintains 50+ FPS by leveraging GPU for color extraction and rendering
   - Uses hardware-accelerated alpha blending
   - Minimizes CPU overhead by processing colors on the GPU

## Integration with Other Overlays

This overlay will be composited together with the other three overlays:
- Overlay1: Magenta color
- Overlay2: Green color
- Overlay3: Blue color
- Overlay4: Yellow color (this implementation)

The Monado runtime will handle the compositing of all four layers according to the `XrSessionLayersPlacementEXTX` values provided during session creation.
