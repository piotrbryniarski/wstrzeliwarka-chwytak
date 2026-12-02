using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Resources;
using System.Reflection;
using System.Threading;
using System.Linq.Expressions;
using System.IO;

namespace PC_Interface
{
    public partial class MainForm : Form
    {
        const UInt32 PAGE_SIZE = 128;

        public ComController ComController
        {
            get;
            private set;
        }
                
        ConnectForm connectForm;
        
        protected void UpdateNames()
        {
            Text                                        = PC_Interface.Lang.Resources.mainFormName;
            stateGroupBox.Text                          = PC_Interface.Lang.Resources.stateGroupBox;
            configGroupBox.Text                         = PC_Interface.Lang.Resources.configGroupBox;
            comMenuItem.Text                            = PC_Interface.Lang.Resources.comMenuItem;
            commandsMenuItem.Text                       = PC_Interface.Lang.Resources.commandsMenuItem;
            connectMenuItem.Text                        = PC_Interface.Lang.Resources.connectMenuItem;
            disconnectMenuItem.Text                     = PC_Interface.Lang.Resources.disconnectMenuItem;
            rebootMenuItem.Text                         = PC_Interface.Lang.Resources.rebootMenuItem;
            synchronizeTimeMenuItem.Text                = PC_Interface.Lang.Resources.synchronizeTimeMenuItem;
            downloadConfigurationMenuItem.Text          = PC_Interface.Lang.Resources.downloadConfigurationMenuItem;
            uploadConfigurationMenuItem.Text            = PC_Interface.Lang.Resources.uploadConfigurationMenuItem;
            uploadBinaryMenuItem.Text                   = PC_Interface.Lang.Resources.uploadBinaryMenuItem;
            collectLogsMenuItem.Text = PC_Interface.Lang.Resources.collectLogsMenuItem;
            rebootAndUploadBinaryMenuItem.Text = String.Format(
                "{0} + {1}",
                PC_Interface.Lang.Resources.rebootMenuItem,
                PC_Interface.Lang.Resources.uploadBinaryMenuItem);          


            delTimeLabel.Text = PC_Interface.Lang.Resources.delTimeLabel;
            beltLenLabel.Text = PC_Interface.Lang.Resources.beltLenLabel;
            packetSizeLabel.Text = PC_Interface.Lang.Resources.packetSizeLabel;
            digitalFilterLabel.Text = PC_Interface.Lang.Resources.digitalFilterLabel;
            initIgnoredPulses.Text = PC_Interface.Lang.Resources.initIgnoredPulses;
            endIgnoredPulses.Text = PC_Interface.Lang.Resources.endIgnoredPulses;
            rebootIgnoredPulses.Text = PC_Interface.Lang.Resources.rebootPulses;
            startStopTriggerShootCkeckBox.Text = PC_Interface.Lang.Resources.startStopTriggerShootCkeckBox;
            decrHoldingEnabledCheckBox.Text = PC_Interface.Lang.Resources.decrHoldingEnabledCheckBox;
            totalModuloCountersSwappedCheckBox.Text = PC_Interface.Lang.Resources.totalModuloCountersSwappedCheckBox;
            doubleCutModeEnabledCheckBox.Text = PC_Interface.Lang.Resources.doubleCutModeEnabledCheckBox;

            totalPagesLabel.Text = PC_Interface.Lang.Resources.totalPagesLabel;
            moduloPagesLabel.Text = PC_Interface.Lang.Resources.moduloPagesLabel;
            removedPagesLabel.Text = PC_Interface.Lang.Resources.removedPagesLabel;
        }

        public void EstablishConnection(string portName)
        {
            ComController.Open(portName);
            UpdateConnectionStatusLabel();
        }

        public void UpdateConnectionStatusLabel()
        {
            if (!ComController.IsConnected)
            {
                connectionStatusLabel.Text = String.Format("{0}: {1}",
                    PC_Interface.Lang.Resources.statusText,
                    PC_Interface.Lang.Resources.statusNotConnected);
            }
            else
            {
                connectionStatusLabel.Text = String.Format("{0}: {1}",
                    PC_Interface.Lang.Resources.statusText,
                    PC_Interface.Lang.Resources.statusConnected);
            }
        }

        private delegate void SetControlPropertyThreadSafeDelegate(Control control,
                                                                   string propertyName,
                                                                   object propertyValue);

        public static void SetControlPropertyThreadSafe(
            Control control,
            string propertyName,
            object propertyValue)
        {
            if (control.InvokeRequired)
            {
                control.Invoke(new SetControlPropertyThreadSafeDelegate
                (SetControlPropertyThreadSafe),
                new object[] { control, propertyName, propertyValue });
            }
            else
            {
                control.GetType().InvokeMember(
                    propertyName,
                    BindingFlags.SetProperty,
                    null,
                    control,
                    new object[] { propertyValue });
            }
        }

        protected void UpdateDeviceTimeLabel()
        {
            if (deviceTimeLabel.IsDisposed)
                return;

            if(!ComController.IsConnected)
            {
                deviceTimeLabel.Text = String.Format("{0}: -", PC_Interface.Lang.Resources.deviceTimeText);
            }
            else
            {
                ComController.DownloadDate();
                deviceTimeLabel.Text = String.Format(
                    "{0}: {1:0000}/{2:00}/{3:00} {4:00}:{5:00}:{6:00}",
                    PC_Interface.Lang.Resources.deviceTimeText,
                    ComController.CurrDate.Year,
                    ComController.CurrDate.Month,
                    ComController.CurrDate.Day,
                    ComController.CurrDate.Hour,
                    ComController.CurrDate.Minute,
                    ComController.CurrDate.Second);
            }
        }
        
        protected void UpdateDeviceState()
        {
            ComController.DownloadState();            

            if (totalPagesTextBox.IsDisposed || moduloPagesTextBox.IsDisposed || removedPagesTextBox.IsDisposed)
                return;

            SetControlPropertyThreadSafe(totalPagesTextBox, "Text", ComController.TotalPages.ToString());
            SetControlPropertyThreadSafe(moduloPagesTextBox, "Text", ComController.ModuloPages.ToString());
            SetControlPropertyThreadSafe(removedPagesTextBox, "Text", ComController.RemovedPages.ToString());            
        }

        Thread updater;
        Boolean keep_updating, updater_finished;
        Mutex mut;

        protected void UpdaterFunction()
        {
            try
            {
                while (keep_updating)
                {
                    try
                    {
                        mut.WaitOne();
                        UpdateDeviceTimeLabel();
                        Thread.Sleep(60);
                        UpdateDeviceState();
                        Thread.Sleep(30);
                        mut.ReleaseMutex();
                    }
                    catch (TimeoutException)
                    {
                        SetControlPropertyThreadSafe(totalPagesTextBox, "Text", "");
                        SetControlPropertyThreadSafe(moduloPagesTextBox, "Text", "");
                        SetControlPropertyThreadSafe(removedPagesTextBox, "Text", "");

                        deviceTimeLabel.Text = String.Format("{0}: -", PC_Interface.Lang.Resources.deviceTimeText);

                        mut.ReleaseMutex();
                    }
                    Thread.Sleep(30);
                }
            }
            catch(Exception)
            {
                MessageBox.Show(
                    PC_Interface.Lang.Resources.connectionError,                    
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);

                mut.ReleaseMutex();
            }
            
            SetControlPropertyThreadSafe(totalPagesTextBox, "Text", "");
            SetControlPropertyThreadSafe(moduloPagesTextBox, "Text", "");
            SetControlPropertyThreadSafe(removedPagesTextBox, "Text", "");            
        }

        public void RunUpdater()
        {
            if(updater != null)
            {
                keep_updating = false;
                updater.Join();                
            }

            updater_finished = false;
            keep_updating = true;
            updater = new Thread(UpdaterFunction);
            updater.Start();
        }
             
        public MainForm()
        {
            updater = null;
            updater_finished = true;
            mut = new Mutex();
            ComController = new ComController();
            connectForm = new ConnectForm();
            connectForm.Hide();
            connectForm.ParentMainForm = this;            

            InitializeComponent();
            UpdateNames();         
            UpdateConnectionStatusLabel();
            UpdateDeviceTimeLabel();

        }

        private void englishToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (englishToolStripMenuItem.Checked)
                return;

            PC_Interface.Lang.Resources.Culture = new System.Globalization.CultureInfo("");

            englishToolStripMenuItem.Checked = true;
            polskiToolStripMenuItem.Checked  = false;

            UpdateNames();
            UpdateConnectionStatusLabel();            
        }

        private void polskiToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (polskiToolStripMenuItem.Checked)
                return;

            PC_Interface.Lang.Resources.Culture = new System.Globalization.CultureInfo("pl-PL");
            
            polskiToolStripMenuItem.Checked  = true;
            englishToolStripMenuItem.Checked = false;

            UpdateNames();
            UpdateConnectionStatusLabel();            
        }

        private void connectToolStripMenuItem_Click(object sender, EventArgs e)
        {
            this.Hide();
            connectForm.UpdateAvailablePorts();
            connectForm.Show();
        }

        private void AsyncDisconnect()
        {
            if (updater != null)
            {
                keep_updating = false;
                updater.Join();
            }

            ComController.Close();
            UpdateConnectionStatusLabel();
        }

        private void disconnectToolStripMenuItem_Click(object sender, EventArgs e)
        {
            Task.Factory.StartNew(AsyncDisconnect);
        }

        private void rebootToolStripMenuItem_Click(object sender, EventArgs e)
        {
            ComController.Reboot();
        }        

        private void AsyncDownloadConfiguration()
        {
            try
            {
                mut.WaitOne();
                ComController.DownloadConfiguration();
                Thread.Sleep(30);
                mut.ReleaseMutex();
            }
            catch(TimeoutException)
            {
                MessageBox.Show(
                    PC_Interface.Lang.Resources.deviceIsNotResponding,
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);
            }

            SetControlPropertyThreadSafe(delTimeTextBox, "Text", ComController.DelayTime.ToString());
            SetControlPropertyThreadSafe(beltLenTextBox, "Text", ComController.BeltLength.ToString());
            SetControlPropertyThreadSafe(packetSizeTextBox, "Text", ComController.PacketSize.ToString());
            SetControlPropertyThreadSafe(digitalFilterTextBox, "Text", ComController.DigitalFilter.ToString());
            SetControlPropertyThreadSafe(initIgnoredPulsesTextBox, "Text", ComController.InitIgnoredPulses.ToString());
            SetControlPropertyThreadSafe(endIgnoredPulsesTextBox, "Text", ComController.EndIgnoredPulses.ToString());
            SetControlPropertyThreadSafe(rebootIgnoredPulsesTextBox, "Text", ComController.RebootIgnoredPulses.ToString());

            SetControlPropertyThreadSafe(startStopTriggerShootCkeckBox, "Checked", ComController.StartStopTriggerShot);
            SetControlPropertyThreadSafe(decrHoldingEnabledCheckBox, "Checked", ComController.DecrHoldingEnabled);
            SetControlPropertyThreadSafe(totalModuloCountersSwappedCheckBox, "Checked", ComController.TotalModuloCountersSwapped);
            SetControlPropertyThreadSafe(doubleCutModeEnabledCheckBox, "Checked", ComController.DoubleCutModeEnabled);
        }

        private void downloadConfigurationToolStripMenuItem_Click(object sender, EventArgs e)
        {
            (new Task(AsyncDownloadConfiguration)).Start();
        }

        private void AsyncUploadConfiguration()
        {
            try
            {
                ComController.DelayTime = Convert.ToByte(delTimeTextBox.Text);
                ComController.BeltLength = Convert.ToUInt16(beltLenTextBox.Text);
                ComController.PacketSize = Convert.ToUInt32(packetSizeTextBox.Text);
                ComController.DigitalFilter = Convert.ToByte(digitalFilterTextBox.Text);
                ComController.InitIgnoredPulses = Convert.ToByte(initIgnoredPulsesTextBox.Text);
                ComController.EndIgnoredPulses = Convert.ToByte(endIgnoredPulsesTextBox.Text);
                ComController.RebootIgnoredPulses = Convert.ToByte(rebootIgnoredPulsesTextBox.Text);

                ComController.StartStopTriggerShot = startStopTriggerShootCkeckBox.Checked;
                ComController.DecrHoldingEnabled = decrHoldingEnabledCheckBox.Checked;
                ComController.TotalModuloCountersSwapped = totalModuloCountersSwappedCheckBox.Checked;
                ComController.DoubleCutModeEnabled = doubleCutModeEnabledCheckBox.Checked;

                mut.WaitOne();
                ComController.UploadConfiguration();
                Thread.Sleep(60);
                mut.ReleaseMutex();
            }
            catch(FormatException)
            {
                MessageBox.Show(                    
                    PC_Interface.Lang.Resources.invalidInputFormat, 
                    PC_Interface.Lang.Resources.errorCaption, 
                    MessageBoxButtons.OK, 
                    MessageBoxIcon.Error);
            }
            catch(TimeoutException)
            {
                MessageBox.Show(
                    PC_Interface.Lang.Resources.deviceIsNotResponding,
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);
            }
        }

        private void uploadConfigurationToolStripMenuItem_Click(object sender, EventArgs e)
        {
            (new Task(AsyncUploadConfiguration)).Start();
        }

        private void AsyncSynchronizeTime()
        {
            ComController.CurrDate.Year = (UInt16)DateTime.Now.Year;
            ComController.CurrDate.Month = (Byte)DateTime.Now.Month;
            ComController.CurrDate.Day = (Byte)DateTime.Now.Day;
            ComController.CurrDate.Hour = (Byte)DateTime.Now.Hour;
            ComController.CurrDate.Minute = (Byte)DateTime.Now.Minute;
            ComController.CurrDate.Second = (Byte)DateTime.Now.Second;

            try
            {
                mut.WaitOne();
                Thread.Sleep(60);
                ComController.UploadDate();
                Thread.Sleep(60);
                mut.ReleaseMutex();
            }
            catch (TimeoutException)
            {
                MessageBox.Show(
                    PC_Interface.Lang.Resources.deviceIsNotResponding,
                    PC_Interface.Lang.Resources.errorCaption,
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Error);
            }
        }
            
        private void synchronizeTimeToolStripMenuItem_Click(object sender, EventArgs e)
        {
            (new Task(AsyncSynchronizeTime)).Start();            
        }
    
        private byte[] PrepareBinary()
        {
            OpenFileDialog ofd = new OpenFileDialog();
            DialogResult result = ofd.ShowDialog(this);
            ofd.Filter = "Hex files (*.hex)|*.hex";
            ofd.FilterIndex = 0;

            if (result == DialogResult.OK)
            {
                string file = ofd.FileName;
                File.Copy(ofd.FileName, "program.hex", true);
            }

            System.Diagnostics.Process pProcess = new System.Diagnostics.Process();
            pProcess.StartInfo.FileName = "hex2bin.exe";
            pProcess.StartInfo.Arguments = "program.hex";
            pProcess.StartInfo.UseShellExecute = false;
            pProcess.Start();
            pProcess.WaitForExit();

            List<byte> bytes = new List<byte>(File.ReadAllBytes("program.bin"));

            UInt32 zerosToPad = (UInt32)(bytes.Count % PAGE_SIZE);

            if (zerosToPad > 0)
            {
                for (UInt32 idx = 0; idx < 128 - zerosToPad; idx++)
                    bytes.Add(0);
            }

            return bytes.ToArray();
        }

        private void AsyncUploadBinary(bool reboot)
        {   
            if (updater != null)
            {
                keep_updating = false;
                updater.Join();
            }

            Thread.Sleep(100);
            BeginInvoke(new MethodInvoker(() => AsyncUploadBinaryCb(reboot)));
        }

        public void AsyncUploadBinaryCb(bool reboot)
        {
            
            byte[] binary = PrepareBinary();

            if (reboot)
            {
                ComController.Reboot();
            }

            Thread.Sleep(50);
            ProgressForm progressForm = new ProgressForm(this, binary);            
        }

        private void uploadBinaryMenuItem_Click(object sender, EventArgs e)
        {
            Task.Factory.StartNew(() => AsyncUploadBinary(false));
        }

        private void rebootAndUploadBinaryToolStripMenuItem_Click(object sender, EventArgs e)
        {
            Task.Factory.StartNew(() => AsyncUploadBinary(true));
        }      

        private void collectLogsMenuItem_Click(object sender, EventArgs e)
        {
            new LogsCollectForm(this, mut);
        }
        
        private void AsyncApplicationClose()
        {
            if (updater != null)
            {
                keep_updating = false;
                updater.Join();
            }

            updater_finished = true;

            ComController.Close();
            UpdateConnectionStatusLabel();

            this.Invoke((MethodInvoker)delegate { this.Close(); });
        }

        private void MainForm_FormClosing(object sender, FormClosingEventArgs e)
        {            
            if (!updater_finished)
            {
                (new Task(AsyncApplicationClose)).Start();
                e.Cancel = true;
            }            
        }
    }
}
