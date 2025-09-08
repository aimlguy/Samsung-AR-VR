# Samsung AR/VR Project

This repository contains implementation of the OpenXR overlay extension for Samsung AR/VR applications.

## Overview

The OpenXR overlay extension (`XR_EXTX_overlay`) allows developers to create OpenXR applications that render content on top of another OpenXR application in a composited environment. This repository includes:

- Implementation of GPU-accelerated overlay rendering
- Support for multiple overlay sessions with different colors
- Alpha blending for transparent overlays
- Documentation of the implementation

## Contents

- `overlay4/`: Yellow overlay implementation with GPU-accelerated color processing
- `project_kpi_report.md`: Key Performance Indicators achieved by the project

## Technical Implementation

The implementation leverages OpenGL ES 3.0 fragment shaders for GPU-accelerated color processing, allowing for:
- 50+ FPS performance
- Efficient alpha blending
- Multiple simultaneous overlay sessions

## Getting Started

See the documentation in each overlay directory for implementation details.

For detailed information about GPU color processing, see `overlay4/GPU_COLOR_PROCESSING.md`.

## Performance

The GPU-accelerated implementation ensures high performance rendering even with multiple overlay sessions running simultaneously.
