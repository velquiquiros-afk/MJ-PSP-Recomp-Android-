package com.mj.psprecomp;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;

public class MainActivity extends Activity implements SurfaceHolder.Callback {
    static {
        System.loadLibrary("mj_native");
    }

    private static final int PICK_ISO_REQUEST = 1001;
    private TextView statusText;
    private File targetIso;
    private boolean gameStarted = false;

    public native void nativeInitGame(String isoPath, String dataDir);
    public native void nativeSetSurface(Surface surface);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        targetIso = new File(getFilesDir(), "mj_game.iso");

        if (targetIso.exists() && targetIso.length() > 100_000_000) {
            launchGameSurface();
        } else {
            showImportScreen();
        }
    }

    private void showImportScreen() {
        LinearLayout layout = new LinearLayout(this);
        layout.setOrientation(LinearLayout.VERTICAL);
        layout.setPadding(60, 60, 60, 60);

        TextView title = new TextView(this);
        title.setText("MJ: The Experience - Native PSP Port");
        title.setTextSize(22);

        statusText = new TextView(this);
        statusText.setText("Selecciona tu ISO de PSP (USA ULUS10557 o Europea ULES01483)");
        statusText.setPadding(0, 30, 0, 40);

        Button selectBtn = new Button(this);
        selectBtn.setText("Importar archivo .ISO");
        selectBtn.setOnClickListener(v -> openFilePicker());

        layout.addView(title);
        layout.addView(statusText);
        layout.addView(selectBtn);
        setContentView(layout);
    }

    private void openFilePicker() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, PICK_ISO_REQUEST);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode == PICK_ISO_REQUEST && resultCode == RESULT_OK && data != null) {
            Uri uri = data.getData();
            if (uri != null) {
                statusText.setText("Verificando e importando ISO, espera...");
                new Thread(() -> importAndVerifyIso(uri)).start();
            }
        }
    }

    private void importAndVerifyIso(Uri uri) {
        try (InputStream in = getContentResolver().openInputStream(uri);
             FileOutputStream out = new FileOutputStream(targetIso)) {

            byte[] buffer = new byte[65536];
            int bytesRead;
            String detectedRegion = null;

            while ((bytesRead = in.read(buffer)) != -1) {
                if (detectedRegion == null) {
                    String chunk = new String(buffer, 0, bytesRead, StandardCharsets.ISO_8859_1);
                    if (chunk.contains("ULUS10557") || chunk.contains("ULUS-10557")) {
                        detectedRegion = "USA (ULUS10557)";
                    } else if (chunk.contains("ULES01483") || chunk.contains("ULES-01483")) {
                        detectedRegion = "EUR (ULES01483)";
                    }
                }
                out.write(buffer, 0, bytesRead);
            }

            final String region = detectedRegion;
            runOnUiThread(() -> {
                if (region != null) {
                    Toast.makeText(this, "ISO válida: " + region, Toast.LENGTH_LONG).show();
                    launchGameSurface();
                } else {
                    targetIso.delete();
                    statusText.setText("Error: Esta ISO no es MJ The Experience (USA o EUR).");
                }
            });
        } catch (Exception e) {
            runOnUiThread(() -> statusText.setText("Error al importar: " + e.getMessage()));
        }
    }

    private void launchGameSurface() {
        SurfaceView surfaceView = new SurfaceView(this);
        surfaceView.getHolder().addCallback(this);
        setContentView(surfaceView);
    }

    @Override
    public void surfaceCreated(SurfaceHolder holder) {
        nativeSetSurface(holder.getSurface());
        if (!gameStarted) {
            gameStarted = true;
            new Thread(() -> nativeInitGame(
                targetIso.getAbsolutePath(),
                getFilesDir().getAbsolutePath()
            )).start();
        }
    }

    @Override
    public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {}

    @Override
    public void surfaceDestroyed(SurfaceHolder holder) {
        nativeSetSurface(null);
    }
}
