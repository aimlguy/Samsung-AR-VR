package com.example.xroverlay.debug;

import androidx.appcompat.app.AppCompatActivity;
import android.os.Bundle;
import android.widget.TextView;
import android.widget.Button;
import android.view.View;
import android.util.Log;

/**
 * Debug Overlay Application - Separate Process
 * 
 * This application runs as a separate process and creates its own OpenXR session
 * to render debug information as an overlay on top of the main XR application.
 * 
 * As per the abstract: "These additional applications will execute in a separate process,
 * create a separate session, generate separate content, but want the OpenXR runtime to 
 * composite their content on top of the main OpenXR application."
 */
public class DebugOverlayActivity extends AppCompatActivity {
    
    private static final String TAG = "DebugOverlay";
    
    // Load native library
    static {
        System.loadLibrary("debug-overlay");
    }
    
    private boolean isOverlayActive = false;
    private TextView statusText;
    private Button toggleButton;
    
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_debug_overlay);
        
        statusText = findViewById(R.id.status_text);
        toggleButton = findViewById(R.id.toggle_button);
        
        // Initialize OpenXR debug overlay session
        initializeDebugOverlay();
        
        toggleButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                toggleDebugOverlay();
            }
        });
        
        updateUI();
        
        Log.i(TAG, "Debug Overlay Application Started - Separate Process");
    }
    
    @Override
    protected void onResume() {
        super.onResume();
        startDebugOverlaySession();
    }
    
    @Override
    protected void onPause() {
        super.onPause();
        pauseDebugOverlaySession();
    }
    
    @Override
    protected void onDestroy() {
        super.onDestroy();
        destroyDebugOverlaySession();
    }
    
    private void toggleDebugOverlay() {
        isOverlayActive = !isOverlayActive;
        if (isOverlayActive) {
            enableDebugOverlay();
        } else {
            disableDebugOverlay();
        }
        updateUI();
    }
    
    private void updateUI() {
        statusText.setText(isOverlayActive ? 
            "Debug Overlay: ACTIVE\nSession: SYNCHRONIZED\nFrames: Rendering" : 
            "Debug Overlay: INACTIVE\nSession: IDLE\nFrames: Paused");
        toggleButton.setText(isOverlayActive ? "Disable Debug" : "Enable Debug");
    }
    
    // Native methods for OpenXR debug overlay session
    public native void initializeDebugOverlay();
    public native void startDebugOverlaySession();
    public native void pauseDebugOverlaySession();
    public native void destroyDebugOverlaySession();
    public native void enableDebugOverlay();
    public native void disableDebugOverlay();
    public native String getDebugInfo();
}
