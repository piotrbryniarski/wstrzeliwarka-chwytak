using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;
using System.Windows.Forms;
using System.IO;

namespace PC_Interface
{    
    public partial class LogsCollectForm : Form
    {
        private void UpdateNames()
        {
            okButton.Text = PC_Interface.Lang.Resources.okButton;
            cancelButton.Text = PC_Interface.Lang.Resources.cancelButton;
            numOfLogsToCollectLabel.Text = PC_Interface.Lang.Resources.numOfLogsToCollect;
        }

        MainForm parent;
        Mutex mut;

        public LogsCollectForm(MainForm parentMainForm, Mutex mutex)
        {
            InitializeComponent();

            UpdateNames();

            parent = parentMainForm;
            parent.Hide();
            this.Show();

            mut = mutex;            
        }

        private void LogsCollectForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            parent.Show();
        }

        private void AsyncCollectLogs(UInt16 numOfLogsToCollect)
        {            
            MainForm.SetControlPropertyThreadSafe(progressBar, "Maximum", numOfLogsToCollect);

            using (System.IO.StreamWriter file =
            new System.IO.StreamWriter("log.txt"))
            {
                mut.WaitOne();

                for (UInt16 i=0; i<numOfLogsToCollect; i++)                {

                    MainForm.SetControlPropertyThreadSafe(progressBar, "Value", i);
                    LogEntry log_entry = parent.ComController.DownloadLastLogEntry((UInt16)(i+1));
                    Thread.Sleep(30);                    

                    file.WriteLine(log_entry.ToString());
                }

                mut.ReleaseMutex();
            }

            this.Invoke((MethodInvoker)delegate { this.Close(); });
        }

        private void okButton_Click(object sender, EventArgs e)
        {
            try
            {
                UInt16 numOfLogsToCollect = UInt16.Parse(numOfLogsToCollectTextBox.Text);
                if (numOfLogsToCollect > 430)
                    throw new FormatException();

                new Task(() => AsyncCollectLogs(numOfLogsToCollect)).Start();
            }
            catch(FormatException)
            {
                MessageBox.Show(this, 
                    PC_Interface.Lang.Resources.wrongInputFormat, 
                    PC_Interface.Lang.Resources.errorCaption, 
                    MessageBoxButtons.OK, 
                    MessageBoxIcon.Error);
            }
        }

        private void cancelButton_Click(object sender, EventArgs e)
        {
            Close();
        }
    }
}
