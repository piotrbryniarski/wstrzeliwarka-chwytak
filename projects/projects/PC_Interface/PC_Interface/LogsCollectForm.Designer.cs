namespace PC_Interface
{
    partial class LogsCollectForm
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.numOfLogsToCollectLabel = new System.Windows.Forms.Label();
            this.numOfLogsToCollectTextBox = new System.Windows.Forms.TextBox();
            this.okButton = new System.Windows.Forms.Button();
            this.cancelButton = new System.Windows.Forms.Button();
            this.progressBar = new System.Windows.Forms.ProgressBar();
            this.SuspendLayout();
            // 
            // numOfLogsToCollectLabel
            // 
            this.numOfLogsToCollectLabel.Location = new System.Drawing.Point(12, 38);
            this.numOfLogsToCollectLabel.Name = "numOfLogsToCollectLabel";
            this.numOfLogsToCollectLabel.Size = new System.Drawing.Size(130, 23);
            this.numOfLogsToCollectLabel.TabIndex = 0;
            this.numOfLogsToCollectLabel.Text = "numOfLogsToCollectLabel";
            // 
            // numOfLogsToCollectTextBox
            // 
            this.numOfLogsToCollectTextBox.Location = new System.Drawing.Point(148, 35);
            this.numOfLogsToCollectTextBox.Name = "numOfLogsToCollectTextBox";
            this.numOfLogsToCollectTextBox.Size = new System.Drawing.Size(130, 20);
            this.numOfLogsToCollectTextBox.TabIndex = 1;
            // 
            // okButton
            // 
            this.okButton.Location = new System.Drawing.Point(12, 61);
            this.okButton.Name = "okButton";
            this.okButton.Size = new System.Drawing.Size(130, 23);
            this.okButton.TabIndex = 2;
            this.okButton.Text = "okButton";
            this.okButton.UseVisualStyleBackColor = true;
            this.okButton.Click += new System.EventHandler(this.okButton_Click);
            // 
            // cancelButton
            // 
            this.cancelButton.Location = new System.Drawing.Point(148, 61);
            this.cancelButton.Name = "cancelButton";
            this.cancelButton.Size = new System.Drawing.Size(130, 23);
            this.cancelButton.TabIndex = 3;
            this.cancelButton.Text = "cancelButton";
            this.cancelButton.UseVisualStyleBackColor = true;
            this.cancelButton.Click += new System.EventHandler(this.cancelButton_Click);
            // 
            // progressBar
            // 
            this.progressBar.Location = new System.Drawing.Point(15, 6);
            this.progressBar.Name = "progressBar";
            this.progressBar.Size = new System.Drawing.Size(263, 23);
            this.progressBar.TabIndex = 4;
            // 
            // LogsCollectForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(290, 96);
            this.Controls.Add(this.progressBar);
            this.Controls.Add(this.cancelButton);
            this.Controls.Add(this.okButton);
            this.Controls.Add(this.numOfLogsToCollectTextBox);
            this.Controls.Add(this.numOfLogsToCollectLabel);
            this.Name = "LogsCollectForm";
            this.Text = "LogsCollectForm";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.LogsCollectForm_FormClosing);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Label numOfLogsToCollectLabel;
        private System.Windows.Forms.TextBox numOfLogsToCollectTextBox;
        private System.Windows.Forms.Button okButton;
        private System.Windows.Forms.Button cancelButton;
        private System.Windows.Forms.ProgressBar progressBar;
    }
}