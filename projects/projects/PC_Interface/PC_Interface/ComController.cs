using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.IO.Ports;
using System.IO;
using System.Windows.Forms;
using System.Threading;

namespace PC_Interface
{    
    enum USART_Commands
    {
        UC_RESET             = 0x00,
        UC_RD_CONFIG         = 0x01,
        UC_WR_CONFIG         = 0x02,
        UC_RD_STATE          = 0x03,
        UC_RD_DATE           = 0x04,
        UC_WR_DATE           = 0x05,
        UC_RD_LAST_LOG_ENTRY = 0x06,
    }

    public enum LogCode
    {
        DEVICE_RESET   = 0x00,
        COUNTERS_RESET = 0x01,
    }

    public class LogEntry
    {

        public LogCode LogCode { get; set; }
        public Date Date { get; set; }
        public Byte DelayTime { get; set; }
        public UInt16 BeltLength { get; set; }
        public UInt32 PacketSize { get; set; }
        public Byte DigitalFilter { get; set; }
        public Byte InitIgnoredPulses { get; set; }
        public Byte EndIgnoredPulses { get; set; }
        public Boolean StartStopTriggerShot { get; set; }
        public Boolean DecrHoldingEnabled { get; set; }
        public Boolean TotalModuloCountersSwapped { get; set; }
        public Boolean DoubleCutModeEnabled { get; set; }

        public LogEntry()
        {
            Date = new Date();
        }

        public override string ToString()
        {
            return String.Format("{0:0000}/{1:00}/{2:00} {3:00}:{4:00}:{5:00} ### {6} ### del_time={7:000} belt_len={8:0000} packet_size={9:000000} dig_filter={10:000} init_ign_pul={11:000} end_ign_pul={12:000} start_stop_trig_shoot={13} decr_hold_en={14} tot_mod_counters_swapped={15} double_cut_mode={16}",                
                Date.Year,
                Date.Month,
                Date.Day,
                Date.Hour,
                Date.Minute,
                Date.Second,
                LogCode.ToString().PadRight(15, ' '),
                DelayTime,
                BeltLength,
                PacketSize,
                DigitalFilter,
                InitIgnoredPulses,
                EndIgnoredPulses,
                StartStopTriggerShot,
                DecrHoldingEnabled,
                TotalModuloCountersSwapped,
                DoubleCutModeEnabled);
        }
    }
    
    public class Date
    {
        public UInt16 Year { get; set; }
        public Byte Month { get; set; }
        public Byte Day { get; set; }
        public Byte Hour { get; set; }
        public Byte Minute { get; set; }
        public Byte Second { get; set; }
    }

    public class ComController
    {        
        SerialPort port;
        byte[] data = new byte[50];        

        public ComController()
        {
            port = null;
            CurrDate = new Date();             
        }

        public void Open(string portName)
        {
            if (port != null)
                Close();

            PortName = portName;
            port = new SerialPort(portName, 9600, Parity.None, 8, StopBits.One);
            port.ReadTimeout = 1000;
            port.Open();            
        }

        public void Close()
        {
            PortName = "";
            if(port != null)
                port.Close();
            port = null;
        }

        public bool IsConnected
        {
            get { return port != null; }
        }

        ~ComController()
        {
            if(port != null)
                port.Close();
        }

        protected bool AssertPortOpened()
        {
            if (port == null)
            {
                MessageBox.Show(PC_Interface.Lang.Resources.connectionNotOpenedError,
                                PC_Interface.Lang.Resources.errorCaption,
                                MessageBoxButtons.OK,
                                MessageBoxIcon.Error);
                return false;
            }

            return true;
        }

        public void Reboot()
        {
            if (!AssertPortOpened())
                return;

            data[0] = 0x00;
            data[1] = (Byte)USART_Commands.UC_RESET;

            port.Write(data, 0, 2);
        }        

        public void UploadBinary(byte[] bytes, ProgressForm progressForm)
        {
            if (!AssertPortOpened())
                return;            

            try
            {
                char[] buffer = String.Format("{0:00000}", bytes.Length).ToCharArray();                
                progressForm.MaxProgressValue = bytes.Length;                

                port.Write("u");
                port.Write("p");
                port.Write("l");
                port.Write("o");
                port.Write("a");
                port.Write("d");

                port.Write(buffer, 0, 1);
                port.Write(buffer, 1, 1);
                port.Write(buffer, 2, 1);
                port.Write(buffer, 3, 1);
                port.Write(buffer, 4, 1);
                port.Read(buffer, 0, 1);

                if(buffer[0] == 0)
                {
                    port.Read(buffer, 0, 1);
                }

                if (buffer[0] != 'r')
                    throw new Exception(PC_Interface.Lang.Resources.wrongBinaryLengthResponse);

                for (Int32 idx = 0; idx < bytes.Length; idx++)
                {                    
                    progressForm.CurrentProgress = idx;
                    port.Write(bytes, idx, 1);
                    port.Read(buffer, 0, 1);

                    if (buffer[0] != 'k')
                        throw new Exception(PC_Interface.Lang.Resources.wrongByteResponse);
                }
            }            
            catch (IOException)
            {
                MessageBox.Show(                    
                    PC_Interface.Lang.Resources.connectionError,
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);

                progressForm.ConnectionFailed = true;
                Close();           
            }
            catch (TimeoutException)
            {
                MessageBox.Show(                    
                    PC_Interface.Lang.Resources.deviceIsNotResponding,
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);
            }
            catch (Exception ex)
            {
                MessageBox.Show(                    
                    ex.Message,
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);                
            }      
            finally
            {
                progressForm.Invoke((MethodInvoker)delegate { progressForm.Close(); });
            }               
        }

        public void DownloadDate()
        {
            if (!AssertPortOpened())
                return;

            data[0] = 0x00;
            data[1] = (Byte)USART_Commands.UC_RD_DATE;            

            port.Write(data, 0, 2);

            for (int i = 0; i < 7; i++)
                port.Read(data, i, 1);            

            CurrDate.Year = (UInt16)(data[0] + (data[1] << 8));
            CurrDate.Month = data[2];
            CurrDate.Day = data[3];
            CurrDate.Hour = data[4];
            CurrDate.Minute = data[5];
            CurrDate.Second = data[6];
        }

        public void UploadDate()
        {
            data[0] = 7;
            data[1] = (Byte)USART_Commands.UC_WR_DATE;

            data[2] = GetByte(CurrDate.Year, 0);
            data[3] = GetByte(CurrDate.Year, 1);
            data[4] = CurrDate.Month;
            data[5] = CurrDate.Day;
            data[6] = CurrDate.Hour;
            data[7] = CurrDate.Minute;
            data[8] = CurrDate.Second;

            port.Write(data, 0, 9);
        }

        public void DownloadState()
        {
            if (!AssertPortOpened())
                return;

            data[0] = 0x00;
            data[1] = (Byte)USART_Commands.UC_RD_STATE;

            port.Write(data, 0, 2);

            for (int i = 0; i < 16; i++)
                port.Read(data, i, 1);

            TotalPages = 0;
            for (UInt16 idx = 0; idx < 8; idx++)
                TotalPages += (UInt64)(data[idx] << (8 * idx));

            ModuloPages = (UInt32)(data[8] + (data[9] << 8) + (data[10] << 16) + (data[11] << 24));
            RemovedPages = (UInt32)(data[12] + (data[13] << 8) + (data[14] << 16) + (data[15] << 24));
        }

        public void DownloadConfiguration()
        {
            if (!AssertPortOpened())
                return;

            data[0] = 0x00;
            data[1] = (Byte)USART_Commands.UC_RD_CONFIG;

            port.Write(data, 0, 2);

            for(int i=0; i<12; i++)
                port.Read(data, i, 1);

            StartStopTriggerShot       = (data[0] & (1 << 0)) != 0;
            DecrHoldingEnabled         = (data[0] & (1 << 1)) != 0;
            TotalModuloCountersSwapped = (data[0] & (1 << 2)) != 0;
            DoubleCutModeEnabled       = (data[0] & (1 << 3)) != 0;

            DelayTime = data[1];
            BeltLength = (UInt16)(data[2] + (data[3] << 8));
            PacketSize = (UInt32)(data[4] + (data[5] << 8) + (data[6] << 16) + (data[7] << 24));
            RebootIgnoredPulses = data[8];
            DigitalFilter = data[9];
            InitIgnoredPulses = data[10];
            EndIgnoredPulses = data[11];
        }

        public LogEntry DownloadLastLogEntry(UInt16 log_idx)
        {
            LogEntry result = new LogEntry();

            if (!AssertPortOpened())
                return null;

            data[0] = 0x00;
            data[1] = (Byte)USART_Commands.UC_RD_LAST_LOG_ENTRY;
            data[2] = GetByte(log_idx, 1);
            data[3] = GetByte(log_idx, 0);

            port.Write(data, 0, 4);

            for (int i = 0; i < 19; i++)
                port.Read(data, i, 1);

            result.LogCode = (LogCode)data[0];
            result.Date.Year = (UInt16)(data[1] + (data[2] << 8));
            result.Date.Month = data[3];
            result.Date.Day = data[4];
            result.Date.Hour = data[5];
            result.Date.Minute = data[6];
            result.Date.Second = data[7];

            result.StartStopTriggerShot = (data[8] & (1 << 0)) != 0;
            result.DecrHoldingEnabled = (data[8] & (1 << 1)) != 0;
            result.TotalModuloCountersSwapped = (data[8] & (1 << 2)) != 0;
            result.DoubleCutModeEnabled = (data[8] & (1 << 3)) != 0;

            result.DelayTime = data[9];
            result.BeltLength = (UInt16)(data[10] + (data[11] << 8));
            result.PacketSize = (UInt32)(data[12] + (data[13] << 8) + (data[14] << 16) + (data[15] << 24));
            result.DigitalFilter = data[16];
            result.InitIgnoredPulses = data[17];
            result.EndIgnoredPulses = data[18];

            return result;
        }

        private Byte GetByte(UInt32 arg, UInt32 idx)
        {
            return (Byte)((arg / Math.Pow(256, idx) % 256));
        }

        public void UploadConfiguration()
        {
            data[0] = 11;
            data[1] = (Byte)USART_Commands.UC_WR_CONFIG;

            data[2] = 0;
            if (StartStopTriggerShot) data[2] |= 1 << 0;
            if (DecrHoldingEnabled) data[2] |= 1 << 1;
            if (TotalModuloCountersSwapped) data[2] |= 1 << 2;
            if (DoubleCutModeEnabled) data[2] |= 1 << 3;

            data[3] = DelayTime;
            data[4] = GetByte(BeltLength, 0);
            data[5] = GetByte(BeltLength, 1);
            data[6] = GetByte(PacketSize, 0);
            data[7] = GetByte(PacketSize, 1);
            data[8] = GetByte(PacketSize, 2);
            data[9] = GetByte(PacketSize, 3);
            data[10] = RebootIgnoredPulses;
            data[11] = DigitalFilter;
            data[12] = InitIgnoredPulses;
            data[13] = EndIgnoredPulses;

            port.Write(data, 0, 13);            
        }
        
        public Date CurrDate
        {
            get;
            set;
        }

        public String PortName
        {
            get;
            private set;
        }

        public UInt64 TotalPages
        {
            get;
            set;
        }

        public UInt32 ModuloPages
        {
            get;
            set;
        }

        public UInt32 RemovedPages
        {
            get;
            set;
        }

        public Boolean StartStopTriggerShot
        {
            get;
            set;
        }

        public Boolean DecrHoldingEnabled
        {
            get;
            set;
        }

        public Boolean TotalModuloCountersSwapped
        {
            get;
            set;
        }

        public Boolean DoubleCutModeEnabled
        {
            get;
            set;
        }

        public Byte DelayTime
        {
            get;
            set;
        }

        public UInt16 BeltLength
        {
            get;
            set;
        }

        public UInt32 PacketSize
        {
            get;
            set;
        }

        public Byte DigitalFilter
        {
            get;
            set;
        }

        public Byte InitIgnoredPulses
        {
            get;
            set;
        }

        public Byte EndIgnoredPulses
        {
            get;
            set;
        }

        public Byte RebootIgnoredPulses
        {
            get;
            set;
        }
    }
}

