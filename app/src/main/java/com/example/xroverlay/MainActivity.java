package com.example.xroverlay;

import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.util.Log;
import android.view.MotionEvent;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;
import android.widget.FrameLayout;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Color;
import android.graphics.RectF;
import android.content.Context;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public class MainActivity extends Activity {
    private static final String TAG = "XROverlay";
    
    static {
        System.loadLibrary("native-lib");
    }

    private TextView statusText;
    private Button debugButton;
    private Button storeButton;
    private Button chatButton;
    private OverlayView overlayView;
    
    private boolean debugOverlayActive = false;
    private boolean storeOverlayActive = false;
    private boolean chatOverlayActive = false;

    // Overlay rectangles for touch interaction
    private static class OverlayRect {
        public RectF rect;
        public Paint paint;
        public String label;
        public boolean visible;
        public boolean isDragging;
        
        public OverlayRect(float left, float top, float right, float bottom, int color, String label) {
            this.rect = new RectF(left, top, right, bottom);
            this.paint = new Paint();
            this.paint.setColor(color);
            this.paint.setAlpha(180); // Semi-transparent
            this.label = label;
            this.visible = false;
            this.isDragging = false;
        }
    }

    private OverlayRect debugOverlay;
    private OverlayRect storeOverlay;
    private OverlayRect chatOverlay;
    
    // Track the most recently activated overlay for hierarchy
    private OverlayRect frontmostOverlay = null;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        // Initialize UI components
        statusText = findViewById(R.id.status_text);
        debugButton = findViewById(R.id.debug_overlay_button);
        storeButton = findViewById(R.id.store_overlay_button);
        chatButton = findViewById(R.id.chat_overlay_button);

        // Initialize overlay rectangles
        initializeOverlays();
        
        // Create custom overlay view for movable overlays
        setupOverlayView();

        // Initialize OpenXR
        initializeOpenXR();
        
        // Set up overlay buttons
        setupOverlayButtons();
        
        updateStatusText("OpenXR System Ready - Tap buttons to activate overlays!");
        Log.d(TAG, "Samsung XR Overlay MainActivity created with touch-movable overlays");
    }

    private void initializeOverlays() {
        // We'll set overlay positions after the view is laid out, using the view's actual dimensions
        // For now, create them with placeholder coordinates
        debugOverlay = new OverlayRect(0, 0, 200, 200, Color.GREEN, "Debug Environment");
        storeOverlay = new OverlayRect(0, 0, 200, 200, Color.BLUE, "Store Application");
        chatOverlay = new OverlayRect(0, 0, 200, 200, Color.rgb(255, 165, 0), "Interactive HUD");
        
        Log.d(TAG, "Overlays initialized with placeholder coordinates - will be repositioned when view is ready");
    }

    private void setupOverlayView() {
        // Create custom view for rendering movable overlays
        overlayView = new OverlayView(this);
        
        // Ensure the overlay view can receive touch events
        overlayView.setClickable(true);
        overlayView.setFocusable(true);
        overlayView.setFocusableInTouchMode(true);
        
        // Add overlay view as background
        FrameLayout mainLayout = (FrameLayout) findViewById(android.R.id.content);
        FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT);
        mainLayout.addView(overlayView, 0, params);
        
        Log.d(TAG, "OverlayView setup complete - clickable=" + overlayView.isClickable());
    }

    // Custom view for rendering movable overlays
    private class OverlayView extends View {
        private OverlayRect activeOverlay;
        private float lastTouchX, lastTouchY;

        public OverlayView(Context context) {
            super(context);
        }
        
        @Override
        protected void onSizeChanged(int w, int h, int oldw, int oldh) {
            super.onSizeChanged(w, h, oldw, oldh);
            if (w > 0 && h > 0) {
                positionOverlaysInView(w, h);
            }
        }
        
        private void positionOverlaysInView(int viewWidth, int viewHeight) {
            Log.d(TAG, "Positioning overlays in view: " + viewWidth + "x" + viewHeight);
            
            // Calculate overlay dimensions (25% of view width, 20% of view height)
            int overlayWidth = viewWidth / 4;
            int overlayHeight = viewHeight / 5;
            
            // Position overlays at different locations within the view
            // Move overlays closer to the top to account for any UI elements above
            int debugLeft = viewWidth / 8;  // 12.5% from left
            int debugTop = 50;   // Start at top with small margin
            
            int storeLeft = viewWidth / 2;   // 50% from left  
            int storeTop = viewHeight / 3;   // 33% from top
            
            int chatLeft = viewWidth / 3;    // 33% from left
            int chatTop = viewHeight * 2 / 3; // 66% from top
            
            // Update overlay positions
            debugOverlay.rect.set(debugLeft, debugTop, debugLeft + overlayWidth, debugTop + overlayHeight);
            storeOverlay.rect.set(storeLeft, storeTop, storeLeft + overlayWidth, storeTop + overlayHeight);
            chatOverlay.rect.set(chatLeft, chatTop, chatLeft + overlayWidth, chatTop + overlayHeight);
            
            Log.d(TAG, "Debug overlay positioned: (" + debugLeft + ", " + debugTop + ", " + (debugLeft + overlayWidth) + ", " + (debugTop + overlayHeight) + ")");
            Log.d(TAG, "Store overlay positioned: (" + storeLeft + ", " + storeTop + ", " + (storeLeft + overlayWidth) + ", " + (storeTop + overlayHeight) + ")");
            Log.d(TAG, "Chat overlay positioned: (" + chatLeft + ", " + chatTop + ", " + (chatLeft + overlayWidth) + ", " + (chatTop + overlayHeight) + ")");
        }

        @Override
        protected void onDraw(Canvas canvas) {
            super.onDraw(canvas);
            
            // Draw overlays in order of hierarchy (last = top)
            // First draw non-frontmost overlays
            if (debugOverlay.visible && debugOverlay != frontmostOverlay) {
                drawOverlay(canvas, debugOverlay);
            }
            
            if (storeOverlay.visible && storeOverlay != frontmostOverlay) {
                drawOverlay(canvas, storeOverlay);
            }
            
            if (chatOverlay.visible && chatOverlay != frontmostOverlay) {
                drawOverlay(canvas, chatOverlay);
            }
            
            // Draw frontmost overlay last so it appears on top
            if (frontmostOverlay != null && frontmostOverlay.visible) {
                drawOverlay(canvas, frontmostOverlay);
            }
        }

        private void drawOverlay(Canvas canvas, OverlayRect overlay) {
            // Draw semi-transparent overlay rectangle
            canvas.drawRect(overlay.rect, overlay.paint);
            
            // Draw yellow border - overlays are always movable when active
            Paint borderPaint = new Paint();
            borderPaint.setColor(Color.YELLOW); // Yellow border indicates movable
            borderPaint.setStrokeWidth(6);
            borderPaint.setStyle(Paint.Style.STROKE);
            canvas.drawRect(overlay.rect, borderPaint);
            
            // Draw label
            Paint textPaint = new Paint();
            textPaint.setColor(Color.WHITE);
            textPaint.setTextSize(24);
            textPaint.setAntiAlias(true);
            
            float textX = overlay.rect.left + 10;
            float textY = overlay.rect.top + 30;
            canvas.drawText(overlay.label, textX, textY, textPaint);
            
            // Draw status text - overlays are always movable when active
            String statusText = "Touch & Drag to Move";
            Paint statusPaint = new Paint();
            statusPaint.setColor(Color.YELLOW);
            statusPaint.setTextSize(18);
            statusPaint.setAntiAlias(true);
            canvas.drawText(statusText, textX, textY + 30, statusPaint);
        }

        @Override
        public boolean onTouchEvent(MotionEvent event) {
            float x = event.getX();
            float y = event.getY();
            
            // Get view location on screen for debugging
            int[] location = new int[2];
            getLocationOnScreen(location);
            
            Log.d(TAG, "OverlayView onTouchEvent: action=" + event.getAction() + " x=" + x + " y=" + y);
            Log.d(TAG, "View dimensions: " + getWidth() + "x" + getHeight());
            Log.d(TAG, "View location on screen: (" + location[0] + ", " + location[1] + ")");
            
            // If we're already dragging an overlay, continue that drag operation
            if (activeOverlay != null && activeOverlay.isDragging) {
                if (event.getAction() == MotionEvent.ACTION_MOVE) {
                    float deltaX = x - lastTouchX;
                    float deltaY = y - lastTouchY;
                    
                    // Move the overlay
                    activeOverlay.rect.offset(deltaX, deltaY);
                    
                    lastTouchX = x;
                    lastTouchY = y;
                    
                    // Update native overlay position
                    updateNativeOverlayPosition(activeOverlay);
                    
                    invalidate(); // Redraw
                    return true;
                } else if (event.getAction() == MotionEvent.ACTION_UP || 
                          event.getAction() == MotionEvent.ACTION_CANCEL) {
                    // End drag operation
                    Log.d(TAG, "Stopped dragging " + activeOverlay.label + 
                          " at (" + activeOverlay.rect.left + ", " + activeOverlay.rect.top + ")");
                    activeOverlay.isDragging = false;
                    
                    // Make sure this overlay is now the frontmost
                    frontmostOverlay = activeOverlay;
                    
                    activeOverlay = null;
                    invalidate(); // Redraw with new z-order
                    return true;
                }
                return true; // continue handling this gesture
            }
            
            switch (event.getAction()) {
                case MotionEvent.ACTION_DOWN:
                    // First check for frontmost overlay
                    activeOverlay = null;
                    
                    // Check if frontmost overlay is hit first (highest priority)
                    if (frontmostOverlay != null && frontmostOverlay.visible) {
                        boolean isHit = isPointInsideOverlay(x, y, frontmostOverlay.rect);
                        Log.d(TAG, "Frontmost overlay check: " + frontmostOverlay.label + 
                             " rect=" + rectToString(frontmostOverlay.rect) + 
                             " hit=" + isHit);
                        if (isHit) {
                            activeOverlay = frontmostOverlay;
                            Log.d(TAG, "Frontmost overlay touched: " + frontmostOverlay.label);
                        }
                    }
                    
                    // Then check other visible overlays if frontmost wasn't hit
                    if (activeOverlay == null && debugOverlay.visible && debugOverlay != frontmostOverlay) {
                        boolean isHit = isPointInsideOverlay(x, y, debugOverlay.rect);
                        Log.d(TAG, "Debug overlay check: rect=" + rectToString(debugOverlay.rect) + 
                              " hit=" + isHit);
                        if (isHit) {
                            activeOverlay = debugOverlay;
                            // Update frontmost overlay
                            frontmostOverlay = debugOverlay;
                        }
                    }
                    
                    if (activeOverlay == null && storeOverlay.visible && storeOverlay != frontmostOverlay) {
                        boolean isHit = isPointInsideOverlay(x, y, storeOverlay.rect);
                        Log.d(TAG, "Store overlay check: rect=" + rectToString(storeOverlay.rect) + 
                              " hit=" + isHit);
                        if (isHit) {
                            activeOverlay = storeOverlay;
                            // Update frontmost overlay
                            frontmostOverlay = storeOverlay;
                        }
                    }
                    
                    if (activeOverlay == null && chatOverlay.visible && chatOverlay != frontmostOverlay) {
                        boolean isHit = isPointInsideOverlay(x, y, chatOverlay.rect);
                        Log.d(TAG, "Chat overlay check: rect=" + rectToString(chatOverlay.rect) + 
                              " hit=" + isHit);
                        if (isHit) {
                            activeOverlay = chatOverlay;
                            // Update frontmost overlay
                            frontmostOverlay = chatOverlay;
                        }
                    }
                    
                    if (activeOverlay != null) {
                        Log.d(TAG, "OVERLAY TOUCHED: " + activeOverlay.label);
                        activeOverlay.isDragging = true;
                        lastTouchX = x;
                        lastTouchY = y;
                        invalidate(); // Redraw with new z-order
                        return true;
                    } else {
                        Log.d(TAG, "NO OVERLAY HIT AT (" + x + "," + y + ")");
                    }
                    break;
            }
            
            return super.onTouchEvent(event);
        }
        
        // More reliable hit testing function that works properly with RectF
        private boolean isPointInsideOverlay(float x, float y, RectF rect) {
            return x >= rect.left && x <= rect.right && y >= rect.top && y <= rect.bottom;
        }
        
        // Helper for debugging - makes rect coordinates easier to read in logs
        private String rectToString(RectF rect) {
            return "(" + rect.left + "," + rect.top + "," + rect.right + "," + rect.bottom + ")";
        }
        
        private void updateNativeOverlayPosition(OverlayRect overlay) {
            // Notify native code about overlay position change
            float normalizedX = overlay.rect.left / getWidth();
            float normalizedY = overlay.rect.top / getHeight();
            float normalizedWidth = overlay.rect.width() / getWidth();
            float normalizedHeight = overlay.rect.height() / getHeight();
            
            int overlayIndex = -1;
            if (overlay == debugOverlay) overlayIndex = 0;
            else if (overlay == storeOverlay) overlayIndex = 1;
            else if (overlay == chatOverlay) overlayIndex = 2;
            
            if (overlayIndex >= 0) {
                updateOverlayPosition(overlayIndex, normalizedX, normalizedY, normalizedWidth, normalizedHeight);
            }
        }
    }

    private void setupOverlayButtons() {
        debugButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                toggleDebugOverlay();
            }
        });

        storeButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                toggleStoreOverlay();
            }
        });

        chatButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                toggleChatOverlay();
            }
        });
    }

    private void toggleDebugOverlay() {
        debugOverlayActive = !debugOverlayActive;
        debugOverlay.visible = debugOverlayActive;
        
        if (debugOverlayActive) {
            startDebugOverlay();
            debugButton.setText("Stop Debug");
            Toast.makeText(this, "Debug Overlay Started - Touch & drag the green overlay!", Toast.LENGTH_LONG).show();
            Log.d(TAG, "Debug overlay activated - green overlay visible and movable");
            
            // Make this the frontmost overlay
            frontmostOverlay = debugOverlay;
        } else {
            stopDebugOverlay();
            debugButton.setText("Debug Overlay");
            Toast.makeText(this, "Debug Overlay Stopped", Toast.LENGTH_SHORT).show();
            Log.d(TAG, "Debug overlay deactivated");
            
            // If this was the frontmost overlay, clear it
            if (frontmostOverlay == debugOverlay) {
                frontmostOverlay = null;
            }
        }
        
        overlayView.invalidate(); // Redraw overlays
        updateStatusText("Debug: " + (debugOverlayActive ? "ACTIVE (Green movable overlay)" : "IDLE"));
    }

    private void toggleStoreOverlay() {
        storeOverlayActive = !storeOverlayActive;
        storeOverlay.visible = storeOverlayActive;
        
        if (storeOverlayActive) {
            startStoreOverlay();
            storeButton.setText("Stop Store");
            Toast.makeText(this, "Store Overlay Started - Touch & drag the blue overlay!", Toast.LENGTH_LONG).show();
            Log.d(TAG, "Store overlay activated - blue overlay visible and movable");
            
            // Make this the frontmost overlay
            frontmostOverlay = storeOverlay;
        } else {
            stopStoreOverlay();
            storeButton.setText("Store Overlay");
            Toast.makeText(this, "Store Overlay Stopped", Toast.LENGTH_SHORT).show();
            Log.d(TAG, "Store overlay deactivated");
            
            // If this was the frontmost overlay, clear it
            if (frontmostOverlay == storeOverlay) {
                frontmostOverlay = null;
            }
        }
        
        overlayView.invalidate(); // Redraw overlays
        updateStatusText("Store: " + (storeOverlayActive ? "ACTIVE (Blue movable overlay)" : "IDLE"));
    }

    private void toggleChatOverlay() {
        chatOverlayActive = !chatOverlayActive;
        chatOverlay.visible = chatOverlayActive;
        
        if (chatOverlayActive) {
            startChatOverlay();
            chatButton.setText("Stop Chat");
            Toast.makeText(this, "Chat Overlay Started - Touch & drag the orange overlay!", Toast.LENGTH_LONG).show();
            Log.d(TAG, "Chat overlay activated - orange overlay visible and movable");
            
            // Make this the frontmost overlay
            frontmostOverlay = chatOverlay;
        } else {
            stopChatOverlay();
            chatButton.setText("Chat Overlay");
            Toast.makeText(this, "Chat Overlay Stopped", Toast.LENGTH_SHORT).show();
            Log.d(TAG, "Chat overlay deactivated");
            
            // If this was the frontmost overlay, clear it
            if (frontmostOverlay == chatOverlay) {
                frontmostOverlay = null;
            }
        }
        
        overlayView.invalidate(); // Redraw overlays
        updateStatusText("Chat: " + (chatOverlayActive ? "ACTIVE (Orange movable overlay)" : "IDLE"));
    }

    private void updateStatusText(String message) {
        if (statusText != null) {
            statusText.setText(message);
        }
    }

    // Native methods
    private native void initializeOpenXR();
    
    private native void startDebugOverlay();
    private native void stopDebugOverlay();
    
    private native void startStoreOverlay();
    private native void stopStoreOverlay();
    
    private native void startChatOverlay();
    private native void stopChatOverlay();
    
    private native void updateOverlayPosition(int overlayIndex, float x, float y, float width, float height);
    private native void updateOverlayVisibility(int overlayIndex, boolean visible);
}
