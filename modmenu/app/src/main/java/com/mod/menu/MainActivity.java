package com.mod.menu;

import android.app.Activity;
import android.os.Bundle;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.Switch;
import android.widget.TextView;

public class MainActivity extends Activity {
    private static final String[] FEATURES = {
            "knife_range", "knife_fast", "knife_dmg",
            "no_spread", "no_recoil", "fast_fire",
            "aim_fov", "rapid_heal", "speed_boost",
    };

    @Override protected void onCreate(Bundle st) {
        super.onCreate(st);
        NativeBridge.nativeInit();

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(48, 48, 48, 48);

        TextView head = new TextView(this);
        head.setText(NativeBridge.nativeStatus());
        head.setTextSize(18f);
        root.addView(head);

        for (String key : FEATURES) {
            Switch sw = new Switch(this);
            sw.setText(key.replace('_', ' '));
            sw.setOnCheckedChangeListener((b, on) -> NativeBridge.nativeSetFeature(key, on));
            root.addView(sw);
        }

        ScrollView sc = new ScrollView(this);
        sc.addView(root, new ViewGroup.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));
        setContentView(sc);
    }

    @Override protected void onDestroy() {
        NativeBridge.nativeMaintenance(true);
        super.onDestroy();
    }
}
