package com.modus.pasiasty.androidinterface;

import java.util.concurrent.TimeoutException;

public class DeviceController {

    enum USART_Commands {
        UC_RESET((byte)0x00),
        UC_RD_CONFIG((byte)0x01),
        UC_WR_CONFIG((byte)0x02),
        UC_RD_STATE((byte)0x03),
        UC_RD_DATE((byte)0x04),
        UC_WR_DATE((byte)0x05);

        private byte numVal;

        USART_Commands(byte numVal) {
            this.numVal = numVal;
        }

        public byte getNumVal() {
            return numVal;
        }
    }

    class DeviceState {
        public int total_pages;
        public int modulo_pages;
        public int removed_pages;

        public DeviceState() {
            total_pages = 0;
            modulo_pages = 0;
            removed_pages = 0;
        }
    }

    class DeviceConfiguration {
        public int delay_time;
        public int belt_length;
        public int packet_size;
        public int digital_filter;
        public int init_ignored_pulses;
        public int end_ignored_pulses;

        public boolean start_stop_trigger_shoot;
        public boolean decr_holding_enabled;
        public boolean total_modulo_counters_swapped;
        public boolean double_cut_mode;

        public DeviceConfiguration() {
            delay_time = 0;
            belt_length = 0;
            packet_size = 0;
            digital_filter = 0;
            init_ignored_pulses = 0;
            end_ignored_pulses = 0;

            start_stop_trigger_shoot = false;
            decr_holding_enabled = false;
            total_modulo_counters_swapped = false;
            double_cut_mode = false;
        }
    }

    BluetoothSerialService bluetooth_service = null;
    DeviceState device_state = null;
    DeviceConfiguration device_configuration = null;
    MainActivity main_activity = null;

    public DeviceController(MainActivity mainActivity, BluetoothSerialService bluetoothService) {
        main_activity = mainActivity;
        bluetooth_service = bluetoothService;
        device_state = new DeviceState();
        device_configuration = new DeviceConfiguration();
    }

    public void Reboot() {
        byte[] data = new byte[2];
        data[0] = 0x00;
        data[1] = USART_Commands.UC_RESET.getNumVal();

        bluetooth_service.write(data);
    }

    private int ByteToUnsigned(byte b) {
        return ((int)b) & 0xFF;
    }

    public void DownloadDeviceState() throws TimeoutException {
        byte[] data = new byte[2];
        data[0] = 0x00;
        data[1] = USART_Commands.UC_RD_STATE.getNumVal();

        bluetooth_service.write(data);

        int time = 0;
        while(bluetooth_service.incoming.size() < 16) {
            try {
                Thread.sleep(1);
            } catch(InterruptedException ex) { }
            time++;
            if(time == 200)
                throw new TimeoutException();
        }

        data = new byte[16];

        for(int i=0; i<16; i++) {
            data[i] = bluetooth_service.incoming.remove();
        }

        device_state.total_pages = 0;
        for (int idx = 0; idx < 8; idx++)
            device_state.total_pages += ByteToUnsigned(data[idx]) << (8 * idx);

        device_state.modulo_pages = (ByteToUnsigned(data[8]) +
                                    (ByteToUnsigned(data[9])  << 8)  +
                                    (ByteToUnsigned(data[10]) << 16) +
                                    (ByteToUnsigned(data[11]) << 24));

        device_state.removed_pages = (ByteToUnsigned(data[12]) +
                                     (ByteToUnsigned(data[13]) << 8)  +
                                     (ByteToUnsigned(data[14]) << 16) +
                                     (ByteToUnsigned(data[15]) << 24));
    }

    public void DownloadConfiguration() throws TimeoutException {

        byte[] data = new byte[2];

        data[0] = 0x00;
        data[1] = USART_Commands.UC_RD_CONFIG.getNumVal();

        bluetooth_service.write(data);

        int time = 0;
        while(bluetooth_service.incoming.size() < 11) {
            try {
                Thread.sleep(1);
            } catch(InterruptedException ex) { }
            time++;
            if(time == 200)
                throw new TimeoutException();
        }

        data = new byte[12];

        for(int i=0; i<12; i++) {
            data[i] = bluetooth_service.incoming.remove();
        }

        device_configuration.start_stop_trigger_shoot      = (data[0] & (1 << 0)) != 0;
        device_configuration.decr_holding_enabled          = (data[0] & (1 << 1)) != 0;
        device_configuration.total_modulo_counters_swapped = (data[0] & (1 << 2)) != 0;
        device_configuration.double_cut_mode               = (data[0] & (1 << 3)) != 0;

        device_configuration.delay_time          =  ByteToUnsigned(data[1]);
        device_configuration.belt_length         = (ByteToUnsigned(data[2]) +
                                                   (ByteToUnsigned(data[3]) << 8));
        device_configuration.packet_size         = (ByteToUnsigned(data[4]) +
                                                   (ByteToUnsigned(data[5]) << 8)  +
                                                   (ByteToUnsigned(data[6]) << 16) +
                                                   (ByteToUnsigned(data[7]) << 24));

        device_configuration.digital_filter      = ByteToUnsigned(data[8]);
        device_configuration.init_ignored_pulses = ByteToUnsigned(data[9]);
        device_configuration.end_ignored_pulses  = ByteToUnsigned(data[10]);
    }

    private byte GetByte(int arg, int idx)
    {
        return (byte)((arg / Math.pow(256, idx) % 256));
    }

    public void UploadConfiguration()
    {
        byte[] data = new byte[14];

        data[0] = 12;
        data[1] = USART_Commands.UC_WR_CONFIG.getNumVal();

        data[2] = 0;
        if (device_configuration.start_stop_trigger_shoot) data[2] |= 1 << 0;
        if (device_configuration.decr_holding_enabled) data[2] |= 1 << 1;
        if (device_configuration.total_modulo_counters_swapped) data[2] |= 1 << 2;
        if (device_configuration.double_cut_mode) data[2] |= 1 << 3;

        data[3] = (byte)device_configuration.delay_time;
        data[4] = GetByte(device_configuration.belt_length, 0);
        data[5] = GetByte(device_configuration.belt_length, 1);
        data[6] = GetByte(device_configuration.packet_size, 0);
        data[7] = GetByte(device_configuration.packet_size, 1);
        data[8] = GetByte(device_configuration.packet_size, 2);
        data[9] = GetByte(device_configuration.packet_size, 3);
        data[10] = (byte)device_configuration.digital_filter;
        data[11] = (byte)device_configuration.init_ignored_pulses;
        data[12] = (byte)device_configuration.end_ignored_pulses;

        bluetooth_service.write(data);
    }

    public int GetTotalPages() {
        return device_state.total_pages;
    }

    public int GetModuloPages() {
        return device_state.modulo_pages;
    }

    public int GetRemovedPages() {
        return device_state.removed_pages;
    }

    public int GetDelayTime() { return device_configuration.delay_time; }
    public void SetDelayTime(int val) { device_configuration.delay_time = val; }

    public int GetBeltLength() { return device_configuration.belt_length; }
    public void SetBeltLength(int val) { device_configuration.belt_length = val; }

    public int GetPacketSize() { return device_configuration.packet_size; }
    public void SetPacketSize(int val) { device_configuration.packet_size = val; }

    public int GetDigitalFilter() { return device_configuration.digital_filter; }
    public void SetDigitalFilter(int val) { device_configuration.digital_filter = val; }

    public int GetInitIgnoredPulses() { return device_configuration.init_ignored_pulses; }
    public void SetInitIgnoredPulses(int val) { device_configuration.init_ignored_pulses = val; }

    public int GetEndIgnoredPulses() { return device_configuration.end_ignored_pulses; }
    public void SetEndIgnoredPulses(int val) { device_configuration.end_ignored_pulses = val; }

    public boolean GetStartStopTriggerShoot() { return device_configuration.start_stop_trigger_shoot; }
    public void SetStartStopTriggerShoot(boolean val) { device_configuration.start_stop_trigger_shoot = val; }

    public boolean GetDecrHoldingEnabled() { return device_configuration.decr_holding_enabled; }
    public void SetDecrHoldingEnabled(boolean val) { device_configuration.decr_holding_enabled = val; }

    public boolean GetTotalModuloCountersSwapped() { return device_configuration.total_modulo_counters_swapped; }
    public void SetTotalModuloCountersSwapped(boolean val) { device_configuration.total_modulo_counters_swapped = val; }

    public boolean GetDoubleCutMode() { return device_configuration.double_cut_mode; }
    public void SetDoubleCutMode(boolean val) { device_configuration.double_cut_mode = val; }
}
