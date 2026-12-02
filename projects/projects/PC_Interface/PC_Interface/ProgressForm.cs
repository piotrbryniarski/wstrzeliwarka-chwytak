using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Threading;
using System.Security.Permissions;


namespace PC_Interface
{
    public partial class ProgressForm : Form
    {
        Thread uploading;        
        bool uploadingCanceled = false;

        public ProgressForm(MainForm mainForm, byte[] binary)
        {
            InitializeComponent();            
            ParentMainForm = mainForm;
            ConnectionFailed = false;
            ParentMainForm.Hide();
            this.Show();
            
            uploading = new Thread(() => ParentMainForm.ComController.UploadBinary(binary, this));
            uploading.Start();
        }

        MainForm ParentMainForm
        {
            get;
            set;
        }

        public int MaxProgressValue
        {
            get { return progressBar.Maximum; }
            set { MainForm.SetControlPropertyThreadSafe(progressBar, "Maximum", value); }
        }

        public int CurrentProgress
        {
            get { return progressBar.Value; }
            set { MainForm.SetControlPropertyThreadSafe(progressBar, "Value", value); }
        }

        public bool ConnectionFailed
        {
            get;
            set;
        }

        [SecurityPermissionAttribute(SecurityAction.Demand, ControlThread = true)]
        private void AsyncClosing()
        {
            uploading.Abort();           
            uploadingCanceled = true;

            this.Invoke((MethodInvoker)delegate { this.Close(); });
        }

        private void ProgressForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            if(!uploadingCanceled)
            {
                e.Cancel = true;
                Task.Factory.StartNew(AsyncClosing);
            }            
        }

        private void ProgressForm_FormClosed(object sender, FormClosedEventArgs e)
        {
            ParentMainForm.Show();

            if (!ConnectionFailed)
            {
                ParentMainForm.RunUpdater();
                ParentMainForm.UpdateConnectionStatusLabel();
            }
        }
    }
}
