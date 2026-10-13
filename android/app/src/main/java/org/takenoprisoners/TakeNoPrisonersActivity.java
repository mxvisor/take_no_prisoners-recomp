package org.takenoprisoners;

import android.content.res.AssetManager;
import android.os.Bundle;
import android.util.Log;

import org.libsdl.app.SDLActivity;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

/**
 * SDLActivity that unpacks the game's data before the native side starts:
 * the port reads everything with fopen, which cannot see APK assets.
 *
 * Layout after the first launch:
 *   files/game/   the disc's files (data, audio, movies)
 *   files/write/  the port's write root: saves, screenshots, its log
 *
 * The copy goes to game.staging and is renamed into place, so a failed
 * or interrupted run never leaves a half-extracted game/ behind.
 */
public class TakeNoPrisonersActivity extends SDLActivity {
    private static final String TAG = "TakeNoPrisoners";
    private static final int BUFFER = 64 * 1024;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        try {
            prepareData();
        } catch (IOException e) {
            Log.e(TAG, "cannot unpack the game's data", e);
        }
        super.onCreate(savedInstanceState);
    }

    private void prepareData() throws IOException {
        File files = getFilesDir();
        File game = new File(files, "game");
        if (new File(game, "tnp.exe").isFile()) {
            new File(files, "write").mkdirs();
            return;
        }
        long start = System.currentTimeMillis();
        File staging = new File(files, "game.staging");
        deleteRecursively(staging);
        copyTree(getAssets(), "game", staging);
        deleteRecursively(game);
        if (!staging.renameTo(game)) {
            throw new IOException("cannot rename " + staging + " to " + game);
        }
        new File(files, "write").mkdirs();
        Log.i(TAG, "game data ready in " + (System.currentTimeMillis() - start) + " ms");
    }

    /** Copies the asset tree below assetPath to destination (file or dir). */
    private static void copyTree(AssetManager assets, String assetPath, File destination)
            throws IOException {
        String[] children = assets.list(assetPath);
        if (children != null && children.length > 0) {
            if (!destination.isDirectory() && !destination.mkdirs()) {
                throw new IOException("cannot create " + destination);
            }
            for (String name : children) {
                copyTree(assets, assetPath + "/" + name, new File(destination, name));
            }
            return;
        }
        // An empty list is either a file or an empty directory; only the
        // open() tells them apart, so a directory failing to open becomes one.
        InputStream in = null;
        try {
            in = assets.open(assetPath, AssetManager.ACCESS_STREAMING);
        } catch (IOException e) {
            if (destination.isDirectory() || destination.mkdirs()) {
                return;
            }
            throw e;
        }
        try (OutputStream out = new FileOutputStream(destination)) {
            byte[] buffer = new byte[BUFFER];
            int read;
            while ((read = in.read(buffer)) > 0) {
                out.write(buffer, 0, read);
            }
        } finally {
            in.close();
        }
    }

    private static void deleteRecursively(File file) {
        if (file.isDirectory()) {
            File[] children = file.listFiles();
            if (children != null) {
                for (File child : children) {
                    deleteRecursively(child);
                }
            }
        }
        file.delete();
    }
}
