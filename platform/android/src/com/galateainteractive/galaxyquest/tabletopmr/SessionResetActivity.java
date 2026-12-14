package com.galateainteractive.galaxyquest.tabletopmr;

import android.app.Activity;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import android.view.View;
import android.view.WindowManager;

/**
 * A short, opaque Android activity that suspends the immersive NativeActivity.
 * Horizon OS consequently ends and begins its OpenXR session, clearing the
 * compositor fault that can remain after the built-in recorder stops.
 */
public final class SessionResetActivity extends Activity {
    private static final long RESET_MILLIS = 700;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        overridePendingTransition(0, 0);
        Log.i("PetariVR", "automatic XR session reset activity started");
        getWindow().setFlags(
                WindowManager.LayoutParams.FLAG_FULLSCREEN,
                WindowManager.LayoutParams.FLAG_FULLSCREEN);
        getWindow().getDecorView().setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
        new Handler(Looper.getMainLooper()).postDelayed(new Runnable() {
            @Override
            public void run() {
                Log.i("PetariVR", "automatic XR session reset activity finished");
                finish();
                overridePendingTransition(0, 0);
            }
        }, RESET_MILLIS);
    }
}
