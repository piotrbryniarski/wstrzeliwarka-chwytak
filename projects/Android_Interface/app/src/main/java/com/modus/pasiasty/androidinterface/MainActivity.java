package com.modus.pasiasty.androidinterface;

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.content.Context;
import android.content.Intent;
import android.os.Handler;
import android.os.Message;
import android.support.v7.app.AppCompatActivity;
import android.os.Bundle;
import android.view.Menu;
import android.view.MenuItem;
import android.view.View;
import android.view.ViewConfiguration;
import android.widget.EditText;
import android.widget.TextView;
import android.widget.Toast;
import android.widget.ToggleButton;

import java.lang.reflect.Field;
import java.util.Set;
import java.util.concurrent.Semaphore;
import java.util.concurrent.TimeoutException;

public class MainActivity extends AppCompatActivity {

    BluetoothSerialService bluetooth_service = null;
    DeviceController device_controller = null;

    TextView connection_status;
    TextView total_pages;
    TextView modulo_pages;
    TextView removed_pages;

    EditText delay_time;
    EditText belt_length;
    EditText packet_size;
    EditText digital_filter;
    EditText init_ignored_pulses;
    EditText end_ignored_pulses;

    ToggleButton start_stop_trigger_shoot;
    ToggleButton decr_holding_enabled;
    ToggleButton total_modulo_counters_swapped;
    ToggleButton double_cut_mode_enabled;

    private boolean connected = false;

    public static final String TOAST = "toast";

    public static final int MESSAGE_STATE_CHANGE = 1;
    public static final int MESSAGE_TOAST = 2;

    public static final int REQUEST_ENABLE_BT = 0;

    public static MainActivity main_activity;
    private Semaphore semaphore;
    UpdaterThread updater = null;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        connection_status = (TextView)findViewById(R.id.curr_status_id);
        total_pages = (TextView)findViewById(R.id.total_pages_id);
        modulo_pages = (TextView)findViewById(R.id.modulo_pages_id);
        removed_pages = (TextView)findViewById(R.id.removed_pages_id);

        delay_time = (EditText)findViewById(R.id.delay_time_id);
        belt_length = (EditText)findViewById(R.id.belt_length_id);
        packet_size = (EditText)findViewById(R.id.packet_size_id);
        digital_filter = (EditText)findViewById(R.id.digital_filter_id);
        init_ignored_pulses = (EditText)findViewById(R.id.init_ignored_pulses_id);
        end_ignored_pulses = (EditText)findViewById(R.id.end_ignored_pulses_id);

        start_stop_trigger_shoot = (ToggleButton)findViewById(R.id.start_stop_trigger_shoot_id);
        decr_holding_enabled = (ToggleButton)findViewById(R.id.decr_holding_enabled_id);
        total_modulo_counters_swapped = (ToggleButton)findViewById(R.id.total_modulo_counters_swapped_id);
        double_cut_mode_enabled = (ToggleButton)findViewById(R.id.double_cut_mode_enabled_id);

        getOverflowMenu();

        bluetooth_service = new BluetoothSerialService(this, msgHandler);
        device_controller = new DeviceController(this, bluetooth_service);

        main_activity = this;
        semaphore = new Semaphore(1);
    }

    @Override
    public boolean onCreateOptionsMenu(Menu menu) {
        getMenuInflater().inflate(R.menu.main_menu, menu);
        return true;
    }

    private void getOverflowMenu() {

        try {
            ViewConfiguration config = ViewConfiguration.get(this);
            Field menuKeyField = ViewConfiguration.class.getDeclaredField("sHasPermanentMenuKey");
            if (menuKeyField != null) {
                menuKeyField.setAccessible(true);
                menuKeyField.setBoolean(config, false);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public void showToast(CharSequence text) {

        Context context = getApplicationContext();
        int duration = Toast.LENGTH_SHORT;

        Toast toast = Toast.makeText(context, text, duration);
        toast.show();
    }

    public void onActivityResult (int requestCode,
                           int resultCode,
                           Intent data) {
        switch (requestCode) {
            case REQUEST_ENABLE_BT:
                if(resultCode != RESULT_OK) {
                    showToast(getString(R.string.bluetooth_still_not_enabled));
                }
                else {
                    connectButton(null);
                }

                break;
        }

        super.onActivityResult(requestCode, resultCode, data);
    }

    private class UpdaterThread extends Thread {

        private boolean keep_running;

        public UpdaterThread() {
            keep_running = true;
        }

        public void run() {
            while(keep_running) {
                try {
                    Thread.sleep(300);
                }
                catch(InterruptedException ex) {}
                MainActivity.main_activity.runOnUiThread(new Runnable() {
                    @Override
                    public void run() {
                        refreshCounters();
                    }
                });
            }
        }

        public void cancel() {
            keep_running = false;
        }
    }

    private final Handler msgHandler = new Handler() {

        @Override
        public void handleMessage(Message msg) {
            switch (msg.what) {
                case MESSAGE_STATE_CHANGE:

                    switch (msg.arg1) {
                        case BluetoothSerialService.STATE_CONNECTED:

                            connection_status.setText( R.string.status_connected );
                            connected = true;
                            updater = new UpdaterThread();
                            updater.start();

                            break;

                        case BluetoothSerialService.STATE_CONNECTING:
                            connection_status.setText(R.string.status_connecting);
                            break;

                        case BluetoothSerialService.STATE_NONE:

                            connection_status.setText(R.string.status_not_connected);
                            connected = false;
                            if(updater != null) {
                                updater.cancel();
                                updater = null;
                            }

                            break;

                    }
                    break;

                case MESSAGE_TOAST:
                    Toast.makeText(getApplicationContext(), msg.getData().getString(TOAST), Toast.LENGTH_SHORT).show();
                    break;
            }
        }
    };

    public void connectButton(MenuItem item) {

        BluetoothAdapter mBluetoothAdapter = BluetoothAdapter.getDefaultAdapter();
        if (mBluetoothAdapter == null) {
            showToast(getString(R.string.bluetooth_not_supported));
            return;
        }

        if (!mBluetoothAdapter.isEnabled()) {
            Intent enableBtIntent = new Intent(BluetoothAdapter.ACTION_REQUEST_ENABLE);
            startActivityForResult(enableBtIntent, REQUEST_ENABLE_BT);
            return;
        }

        Set<BluetoothDevice> pairedDevices = mBluetoothAdapter.getBondedDevices();

        BluetoothDevice targetDevice = null;

        if (pairedDevices.size() > 0) {
            for (BluetoothDevice device : pairedDevices) {
                if(device.getName().equals(getString(R.string.expected_device_name))) {
                    targetDevice = device;
                    break;
                }
            }
        }

        if(targetDevice == null) {
            showToast(String.format(getString(R.string.device_not_paired), getString(R.string.expected_device_name)));
            return;
        }

        bluetooth_service.connect(targetDevice);
    }

    public void disconnectButton(MenuItem item) {
        bluetooth_service.stop();
    }

    public void rebootButton(MenuItem item) {
        if(!connected) {
            showToast(getString(R.string.device_not_connected));
            return;
        }

        try {
            semaphore.acquire();
            device_controller.Reboot();
        }
        catch (InterruptedException ex) {}
        finally {
            semaphore.release();
        }

    }

    public void refreshCounters() {
        try {
            semaphore.acquire();
            device_controller.DownloadDeviceState();

            total_pages.setText(String.format("%d", device_controller.GetTotalPages()));
            modulo_pages.setText(String.format("%d", device_controller.GetModuloPages()));
            removed_pages.setText(String.format("%d", device_controller.GetRemovedPages()));
        }
        catch (TimeoutException ex) {
            total_pages.setText("0");
            modulo_pages.setText("0");
            removed_pages.setText("0");
        }
        catch(InterruptedException ex) {}
        finally {
            semaphore.release();
        }
    }

    public void downloadConfiguration(View view) {

        try {
            semaphore.acquire();
            device_controller.DownloadConfiguration();

            delay_time.setText(String.format("%d", device_controller.GetDelayTime()));
            belt_length.setText(String.format("%d", device_controller.GetBeltLength()));
            packet_size.setText(String.format("%d", device_controller.GetPacketSize()));
            digital_filter.setText(String.format("%d", device_controller.GetDigitalFilter()));
            init_ignored_pulses.setText(String.format("%d", device_controller.GetInitIgnoredPulses()));
            end_ignored_pulses.setText(String.format("%d", device_controller.GetEndIgnoredPulses()));

            start_stop_trigger_shoot.setChecked(device_controller.GetStartStopTriggerShoot());
            decr_holding_enabled.setChecked(device_controller.GetDecrHoldingEnabled());
            total_modulo_counters_swapped.setChecked(device_controller.GetTotalModuloCountersSwapped());
            double_cut_mode_enabled.setChecked(device_controller.GetDoubleCutMode());
        }
        catch(TimeoutException ex) {
            delay_time.setText("0");
            belt_length.setText("0");
            packet_size.setText("0");
            digital_filter.setText("0");
            init_ignored_pulses.setText("0");
            end_ignored_pulses.setText("0");

            start_stop_trigger_shoot.setChecked(false);
            decr_holding_enabled.setChecked(false);
            total_modulo_counters_swapped.setChecked(false);
            double_cut_mode_enabled.setChecked(false);
        }
        catch(InterruptedException ex) {}
        finally {
            semaphore.release();
        }
    }

    public void uploadConfiguration(View view) {
        device_controller.SetDelayTime(Integer.parseInt(delay_time.getText().toString()));
        device_controller.SetBeltLength(Integer.parseInt(belt_length.getText().toString()));
        device_controller.SetPacketSize(Integer.parseInt(packet_size.getText().toString()));
        device_controller.SetDigitalFilter(Integer.parseInt(digital_filter.getText().toString()));
        device_controller.SetInitIgnoredPulses(Integer.parseInt(init_ignored_pulses.getText().toString()));
        device_controller.SetEndIgnoredPulses(Integer.parseInt(end_ignored_pulses.getText().toString()));

        device_controller.SetStartStopTriggerShoot(start_stop_trigger_shoot.isChecked());
        device_controller.SetDecrHoldingEnabled(decr_holding_enabled.isChecked());
        device_controller.SetTotalModuloCountersSwapped(total_modulo_counters_swapped.isChecked());
        device_controller.SetDoubleCutMode(double_cut_mode_enabled.isChecked());

        try {
            semaphore.acquire();
            device_controller.UploadConfiguration();
        }
        catch(InterruptedException ex) {}
        finally {
            semaphore.release();
        }

    }
}

