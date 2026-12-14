package dev.ttyd.port;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.os.Process;
import android.os.SystemClock;
import android.util.Log;

import java.io.File;

/**
 * The app started again in a new process (the manifest runs this in ":relaunch"): the universal app loads one
 * game library per process, so the launcher's Play of another version's disc (TtydActivity.startVersion), a
 * whole-folder restore and a finished move end the game's process and come back through here. The old process is
 * ended (it is ending itself too), and once it is gone the game's activity is started fresh, in a new task; this
 * one then ends with its own process.
 */
public class RelaunchActivity extends Activity {
    static final String EXTRA_PID = "dev.ttyd.port.relaunch.pid";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        int pid = getIntent().getIntExtra(EXTRA_PID, -1);
        if (pid > 0 && pid != Process.myPid()) {
            Process.killProcess(pid);
            // (the old one gone first: a start while it still lives would be handed to its activity)
            long until = SystemClock.uptimeMillis() + 3000;
            while (new File("/proc/" + pid).exists() && SystemClock.uptimeMillis() < until) {
                SystemClock.sleep(20);
            }
        }
        Log.i("ttyd", "relaunch: the game's activity started again");
        Intent start = new Intent(this, PrepareActivity.class);
        start.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TASK);
        startActivity(start);
        finish();
        Runtime.getRuntime().exit(0);
    }
}
