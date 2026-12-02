using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.IO.Ports;

namespace PC_Interface
{
    public partial class ConnectForm : Form
    {        

        public ConnectForm()
        {
            InitializeComponent();            
        }


        public void UpdateAvailablePorts()
        {
            availableComsList.Text = "";
            availableComsList.Items.Clear();

            string[] ports = SerialPort.GetPortNames();

            foreach (string port in ports)
            {
                if (port != ParentMainForm.ComController.PortName)
                    availableComsList.Items.Add(port);
            }
        }
        

        public MainForm ParentMainForm
        {
            get;
            set;
        }

        private void okButton_Click(object sender, EventArgs e)
        {
            if (availableComsList.SelectedIndex != -1)
            {
                ParentMainForm.EstablishConnection((string)availableComsList.SelectedItem);
                ParentMainForm.RunUpdater();
            }

            this.Hide();
            ParentMainForm.Show();            
        }
                
        private void ConnectForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            e.Cancel = true;
            this.Hide();
            ParentMainForm.Show();
        }
    }
}
