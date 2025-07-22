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
    
    // Used to load the 'native-lib' library on application startup.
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
        
        updateStatusText("OpenXR System Ready - Tap buttons to see movable overlays!");
        Log.d(TAG, "Samsung XR Overlay MainActivity created with movable overlays");
    }

    private void initializeOverlays() {
        // Initialize overlay rectangles at different positions
        debugOverlay = new OverlayRect(100, 200, 350, 350, Color.GREEN, "Debug Environment");
        storeOverlay = new OverlayRect(400, 300, 650, 450, Color.BLUE, "Store Application");
        chatOverlay = new OverlayRect(200, 500, 450, 650, Color.rgb(255, 165, 0), "Interactive HUD"); // Orange
    }

    private void setupOverlayView() {
        // Create custom view for rendering movable overlays
        overlayView = new OverlayView(this);
        
        // Add overlay view as background
        FrameLayout mainLayout = (FrameLayout) findViewById(android.R.id.content);
        FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT);
        mainLayout.addView(overlayView, 0, params);
    }

    // Custom view for rendering movable overlays
    private class OverlayView extends View {
        private OverlayRect activeOverlay;
        private float lastTouchX, lastTouchY;

        public OverlayView(Context context) {
            super(context);
        }

        @Override
        protected void onDraw(Canvas canvas) {
            super.onDraw(canvas);
            
            // Draw visible overlays
            if (debugOverlay.visible) {
                drawOverlay(canvas, debugOverlay);
            }
            if (storeOverlay.visible) {
                drawOverlay(canvas, storeOverlay);
            }
            if (chatOverlay.visible) {
                drawOverlay(canvas, chatOverlay);
            }
        }

        private void drawOverlay(Canvas canvas, OverlayRect overlay) {
            // Draw semi-transparent overlay rectangle
            canvas.drawRect(overlay.rect, overlay.paint);
            
            // Draw border
            Paint borderPaint = new Paint();
            borderPaint.setColor(Color.WHITE);
            borderPaint.setStyle(Paint.Style.STROKE);
            borderPaint.setStrokeWidth(4);
            canvas.drawRect(overlay.rect, borderPaint);
            
            // Draw label
            Paint textPaint = new Paint();
            textPaint.setColor(Color.WHITE);
            textPaint.setTextSize(24);
            textPaint.setAntiAlias(true);
            
            float textX = overlay.rect.left + 10;
            float textY = overlay.rect.top + 30;
            canvas.drawText(overlay.label, textX, textY, textPaint);
            
            // Draw status text
            canvas.drawText("Touch & Drag to Move", textX, textY + 30, textPaint);
        }

        @Override
        public boolean onTouchEvent(MotionEvent event) {
            float x = event.getX();
            float y = event.getY();

            switch (event.getAction()) {
                case MotionEvent.ACTION_DOWN:
                    // Check which overlay was touched
                    activeOverlay = null;
                    if (debugOverlay.visible && debugOverlay.rect.contains(x, y)) {
                        activeOverlay = debugOverlay;
                    } else if (storeOverlay.visible && storeOverlay.rect.contains(x, y)) {
                        activeOverlay = storeOverlay;
                    } else if (chatOverlay.visible && chatOverlay.rect.contains(x, y)) {
                        activeOverlay = chatOverlay;
                    }
                    
                    if (activeOverlay != null) {
                        activeOverlay.isDragging = true;
                        lastTouchX = x;
                        lastTouchY = y;
                        Log.d(TAG, "Started dragging " + activeOverlay.label);
                        return true;
                    }
                    break;

                case MotionEvent.ACTION_MOVE:
                    if (activeOverlay != null && activeOverlay.isDragging) {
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
                    }
                    break;

                case MotionEvent.ACTION_UP:
                    if (activeOverlay != null) {
                        activeOverlay.isDragging = false;
                        Log.d(TAG, "Stopped dragging " + activeOverlay.label + 
                              " at (" + activeOverlay.rect.left + ", " + activeOverlay.rect.top + ")");
                        activeOverlay = null;
                        return true;
                    }
                    break;
            }
            return super.onTouchEvent(event);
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
        } else {
            stopDebugOverlay();
            debugButton.setText("Debug Overlay");
            Toast.makeText(this, "Debug Overlay Stopped", Toast.LENGTH_SHORT).show();
            Log.d(TAG, "Debug overlay deactivated");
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
        } else {
            stopStoreOverlay();
            storeButton.setText("Store Overlay");
            Toast.makeText(this, "Store Overlay Stopped", Toast.LENGTH_SHORT).show();
            Log.d(TAG, "Store overlay deactivated");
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
        } else {
            stopChatOverlay();
            chatButton.setText("Interactive HUD");
            Toast.makeText(this, "Chat Overlay Stopped", Toast.LENGTH_SHORT).show();
            Log.d(TAG, "Chat overlay deactivated");
        }
        
        overlayView.invalidate(); // Redraw overlays
        updateStatusText("Chat: " + (chatOverlayActive ? "ACTIVE (Orange movable overlay)" : "IDLE"));
    }

    private void updateStatusText(String status) {
        if (statusText != null) {
            statusText.setText("Overlay Status: " + status);
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (overlayView != null) {
            overlayView.invalidate();
        }
    }

    @Override
    protected void onPause() {
        super.onPause();
        // Overlays continue to be tracked
    }

    // Native method declarations - implemented in native-lib.cpp
    public native void initializeOpenXR();
    public native void startDebugOverlay();
    public native void stopDebugOverlay();
    public native void startStoreOverlay();
    public native void stopStoreOverlay();
    public native void startChatOverlay();
    public native void stopChatOverlay();
    public native void renderFrame();
    public native void updateOverlayPosition(int overlayIndex, float x, float y, float width, float height);
    
    @Override
    protected void onDestroy() {
        super.onDestroy();
        // Clean up OpenXR resources
        Log.d(TAG, "Cleaning up OpenXR resources");
    }
}