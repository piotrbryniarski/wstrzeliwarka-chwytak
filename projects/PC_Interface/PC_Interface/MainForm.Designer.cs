namespace PC_Interface
{
    partial class MainForm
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
            this.stateGroupBox = new System.Windows.Forms.GroupBox();
            this.removedPagesTextBox = new System.Windows.Forms.Label();
            this.moduloPagesTextBox = new System.Windows.Forms.Label();
            this.totalPagesTextBox = new System.Windows.Forms.Label();
            this.removedPagesLabel = new System.Windows.Forms.Label();
            this.moduloPagesLabel = new System.Windows.Forms.Label();
            this.totalPagesLabel = new System.Windows.Forms.Label();
            this.menuStrip1 = new System.Windows.Forms.MenuStrip();
            this.comMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.connectMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.disconnectMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.commandsMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.downloadConfigurationMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.uploadConfigurationMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.aToolStripMenuItem = new System.Windows.Forms.ToolStripSeparator();
            this.synchronizeTimeMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.collectLogsMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripSeparator1 = new System.Windows.Forms.ToolStripSeparator();
            this.rebootMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.uploadBinaryMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.rebootAndUploadBinaryMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.languageToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.englishToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.polskiToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.statusStrip1 = new System.Windows.Forms.StatusStrip();
            this.connectionStatusLabel = new System.Windows.Forms.ToolStripStatusLabel();
            this.deviceTimeLabel = new System.Windows.Forms.ToolStripStatusLabel();
            this.configGroupBox = new System.Windows.Forms.GroupBox();
            this.doubleCutModeEnabledCheckBox = new System.Windows.Forms.CheckBox();
            this.totalModuloCountersSwappedCheckBox = new System.Windows.Forms.CheckBox();
            this.decrHoldingEnabledCheckBox = new System.Windows.Forms.CheckBox();
            this.endIgnoredPulses = new System.Windows.Forms.Label();
            this.initIgnoredPulses = new System.Windows.Forms.Label();
            this.digitalFilterLabel = new System.Windows.Forms.Label();
            this.packetSizeLabel = new System.Windows.Forms.Label();
            this.beltLenLabel = new System.Windows.Forms.Label();
            this.endIgnoredPulsesTextBox = new System.Windows.Forms.TextBox();
            this.initIgnoredPulsesTextBox = new System.Windows.Forms.TextBox();
            this.digitalFilterTextBox = new System.Windows.Forms.TextBox();
            this.packetSizeTextBox = new System.Windows.Forms.TextBox();
            this.beltLenTextBox = new System.Windows.Forms.TextBox();
            this.delTimeTextBox = new System.Windows.Forms.TextBox();
            this.startStopTriggerShootCkeckBox = new System.Windows.Forms.CheckBox();
            this.delTimeLabel = new System.Windows.Forms.Label();
            this.pictureBox2 = new System.Windows.Forms.PictureBox();
            this.rebootIgnoredPulses = new System.Windows.Forms.Label();
            this.rebootIgnoredPulsesTextBox = new System.Windows.Forms.TextBox();
            this.stateGroupBox.SuspendLayout();
            this.menuStrip1.SuspendLayout();
            this.statusStrip1.SuspendLayout();
            this.configGroupBox.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox2)).BeginInit();
            this.SuspendLayout();
            // 
            // stateGroupBox
            // 
            this.stateGroupBox.Controls.Add(this.removedPagesTextBox);
            this.stateGroupBox.Controls.Add(this.moduloPagesTextBox);
            this.stateGroupBox.Controls.Add(this.totalPagesTextBox);
            this.stateGroupBox.Controls.Add(this.removedPagesLabel);
            this.stateGroupBox.Controls.Add(this.moduloPagesLabel);
            this.stateGroupBox.Controls.Add(this.totalPagesLabel);
            this.stateGroupBox.Location = new System.Drawing.Point(12, 27);
            this.stateGroupBox.Name = "stateGroupBox";
            this.stateGroupBox.Size = new System.Drawing.Size(300, 116);
            this.stateGroupBox.TabIndex = 5;
            this.stateGroupBox.TabStop = false;
            this.stateGroupBox.Text = "stateGroupBox";
            // 
            // removedPagesTextBox
            // 
            this.removedPagesTextBox.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.removedPagesTextBox.Location = new System.Drawing.Point(152, 73);
            this.removedPagesTextBox.Name = "removedPagesTextBox";
            this.removedPagesTextBox.Size = new System.Drawing.Size(142, 20);
            this.removedPagesTextBox.TabIndex = 8;
            this.removedPagesTextBox.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // moduloPagesTextBox
            // 
            this.moduloPagesTextBox.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.moduloPagesTextBox.Location = new System.Drawing.Point(152, 45);
            this.moduloPagesTextBox.Name = "moduloPagesTextBox";
            this.moduloPagesTextBox.Size = new System.Drawing.Size(142, 20);
            this.moduloPagesTextBox.TabIndex = 7;
            this.moduloPagesTextBox.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // totalPagesTextBox
            // 
            this.totalPagesTextBox.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.totalPagesTextBox.Location = new System.Drawing.Point(152, 19);
            this.totalPagesTextBox.Name = "totalPagesTextBox";
            this.totalPagesTextBox.Size = new System.Drawing.Size(142, 20);
            this.totalPagesTextBox.TabIndex = 6;
            this.totalPagesTextBox.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // removedPagesLabel
            // 
            this.removedPagesLabel.AutoSize = true;
            this.removedPagesLabel.Location = new System.Drawing.Point(6, 74);
            this.removedPagesLabel.Name = "removedPagesLabel";
            this.removedPagesLabel.Size = new System.Drawing.Size(104, 13);
            this.removedPagesLabel.TabIndex = 2;
            this.removedPagesLabel.Text = "removedPagesLabel";
            // 
            // moduloPagesLabel
            // 
            this.moduloPagesLabel.AutoSize = true;
            this.moduloPagesLabel.Location = new System.Drawing.Point(6, 46);
            this.moduloPagesLabel.Name = "moduloPagesLabel";
            this.moduloPagesLabel.Size = new System.Drawing.Size(97, 13);
            this.moduloPagesLabel.TabIndex = 1;
            this.moduloPagesLabel.Text = "moduloPagesLabel";
            // 
            // totalPagesLabel
            // 
            this.totalPagesLabel.AutoSize = true;
            this.totalPagesLabel.Location = new System.Drawing.Point(6, 20);
            this.totalPagesLabel.Name = "totalPagesLabel";
            this.totalPagesLabel.Size = new System.Drawing.Size(83, 13);
            this.totalPagesLabel.TabIndex = 0;
            this.totalPagesLabel.Text = "totalPagesLabel";
            // 
            // menuStrip1
            // 
            this.menuStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.comMenuItem,
            this.commandsMenuItem,
            this.languageToolStripMenuItem});
            this.menuStrip1.Location = new System.Drawing.Point(0, 0);
            this.menuStrip1.Name = "menuStrip1";
            this.menuStrip1.Size = new System.Drawing.Size(629, 24);
            this.menuStrip1.TabIndex = 6;
            this.menuStrip1.Text = "menuStrip1";
            // 
            // comMenuItem
            // 
            this.comMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.connectMenuItem,
            this.disconnectMenuItem});
            this.comMenuItem.Name = "comMenuItem";
            this.comMenuItem.Size = new System.Drawing.Size(47, 20);
            this.comMenuItem.Text = "COM";
            // 
            // connectMenuItem
            // 
            this.connectMenuItem.Name = "connectMenuItem";
            this.connectMenuItem.Size = new System.Drawing.Size(133, 22);
            this.connectMenuItem.Text = "Connect...";
            this.connectMenuItem.Click += new System.EventHandler(this.connectToolStripMenuItem_Click);
            // 
            // disconnectMenuItem
            // 
            this.disconnectMenuItem.Name = "disconnectMenuItem";
            this.disconnectMenuItem.Size = new System.Drawing.Size(133, 22);
            this.disconnectMenuItem.Text = "Disconnect";
            this.disconnectMenuItem.Click += new System.EventHandler(this.disconnectToolStripMenuItem_Click);
            // 
            // commandsMenuItem
            // 
            this.commandsMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.downloadConfigurationMenuItem,
            this.uploadConfigurationMenuItem,
            this.aToolStripMenuItem,
            this.synchronizeTimeMenuItem,
            this.collectLogsMenuItem,
            this.toolStripSeparator1,
            this.rebootMenuItem,
            this.uploadBinaryMenuItem,
            this.rebootAndUploadBinaryMenuItem});
            this.commandsMenuItem.Name = "commandsMenuItem";
            this.commandsMenuItem.Size = new System.Drawing.Size(81, 20);
            this.commandsMenuItem.Text = "Commands";
            // 
            // downloadConfigurationMenuItem
            // 
            this.downloadConfigurationMenuItem.Name = "downloadConfigurationMenuItem";
            this.downloadConfigurationMenuItem.Size = new System.Drawing.Size(209, 22);
            this.downloadConfigurationMenuItem.Text = "Download Configuration";
            this.downloadConfigurationMenuItem.Click += new System.EventHandler(this.downloadConfigurationToolStripMenuItem_Click);
            // 
            // uploadConfigurationMenuItem
            // 
            this.uploadConfigurationMenuItem.Name = "uploadConfigurationMenuItem";
            this.uploadConfigurationMenuItem.Size = new System.Drawing.Size(209, 22);
            this.uploadConfigurationMenuItem.Text = "Upload Configuration";
            this.uploadConfigurationMenuItem.Click += new System.EventHandler(this.uploadConfigurationToolStripMenuItem_Click);
            // 
            // aToolStripMenuItem
            // 
            this.aToolStripMenuItem.Name = "aToolStripMenuItem";
            this.aToolStripMenuItem.Size = new System.Drawing.Size(206, 6);
            // 
            // synchronizeTimeMenuItem
            // 
            this.synchronizeTimeMenuItem.Name = "synchronizeTimeMenuItem";
            this.synchronizeTimeMenuItem.Size = new System.Drawing.Size(209, 22);
            this.synchronizeTimeMenuItem.Text = "Synchronize time";
            this.synchronizeTimeMenuItem.Click += new System.EventHandler(this.synchronizeTimeToolStripMenuItem_Click);
            // 
            // collectLogsMenuItem
            // 
            this.collectLogsMenuItem.Name = "collectLogsMenuItem";
            this.collectLogsMenuItem.Size = new System.Drawing.Size(209, 22);
            this.collectLogsMenuItem.Text = "Collect logs...";
            this.collectLogsMenuItem.Click += new System.EventHandler(this.collectLogsMenuItem_Click);
            // 
            // toolStripSeparator1
            // 
            this.toolStripSeparator1.Name = "toolStripSeparator1";
            this.toolStripSeparator1.Size = new System.Drawing.Size(206, 6);
            // 
            // rebootMenuItem
            // 
            this.rebootMenuItem.Name = "rebootMenuItem";
            this.rebootMenuItem.Size = new System.Drawing.Size(209, 22);
            this.rebootMenuItem.Text = "Reboot";
            this.rebootMenuItem.Click += new System.EventHandler(this.rebootToolStripMenuItem_Click);
            // 
            // uploadBinaryMenuItem
            // 
            this.uploadBinaryMenuItem.Name = "uploadBinaryMenuItem";
            this.uploadBinaryMenuItem.Size = new System.Drawing.Size(209, 22);
            this.uploadBinaryMenuItem.Text = "Upload binary...";
            this.uploadBinaryMenuItem.Click += new System.EventHandler(this.uploadBinaryMenuItem_Click);
            // 
            // rebootAndUploadBinaryMenuItem
            // 
            this.rebootAndUploadBinaryMenuItem.Name = "rebootAndUploadBinaryMenuItem";
            this.rebootAndUploadBinaryMenuItem.Size = new System.Drawing.Size(209, 22);
            this.rebootAndUploadBinaryMenuItem.Text = "Reboot + Upload binary...";
            this.rebootAndUploadBinaryMenuItem.Click += new System.EventHandler(this.rebootAndUploadBinaryToolStripMenuItem_Click);
            // 
            // languageToolStripMenuItem
            // 
            this.languageToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.englishToolStripMenuItem,
            this.polskiToolStripMenuItem});
            this.languageToolStripMenuItem.Name = "languageToolStripMenuItem";
            this.languageToolStripMenuItem.Size = new System.Drawing.Size(71, 20);
            this.languageToolStripMenuItem.Text = "Language";
            // 
            // englishToolStripMenuItem
            // 
            this.englishToolStripMenuItem.Checked = true;
            this.englishToolStripMenuItem.CheckState = System.Windows.Forms.CheckState.Checked;
            this.englishToolStripMenuItem.Name = "englishToolStripMenuItem";
            this.englishToolStripMenuItem.Size = new System.Drawing.Size(112, 22);
            this.englishToolStripMenuItem.Text = "English";
            this.englishToolStripMenuItem.Click += new System.EventHandler(this.englishToolStripMenuItem_Click);
            // 
            // polskiToolStripMenuItem
            // 
            this.polskiToolStripMenuItem.Name = "polskiToolStripMenuItem";
            this.polskiToolStripMenuItem.Size = new System.Drawing.Size(112, 22);
            this.polskiToolStripMenuItem.Text = "Polski";
            this.polskiToolStripMenuItem.Click += new System.EventHandler(this.polskiToolStripMenuItem_Click);
            // 
            // statusStrip1
            // 
            this.statusStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.connectionStatusLabel,
            this.deviceTimeLabel});
            this.statusStrip1.Location = new System.Drawing.Point(0, 318);
            this.statusStrip1.Name = "statusStrip1";
            this.statusStrip1.Size = new System.Drawing.Size(629, 22);
            this.statusStrip1.TabIndex = 7;
            this.statusStrip1.Text = "statusStrip1";
            // 
            // connectionStatusLabel
            // 
            this.connectionStatusLabel.Name = "connectionStatusLabel";
            this.connectionStatusLabel.Size = new System.Drawing.Size(127, 17);
            this.connectionStatusLabel.Text = "connectionStatusLabel";
            // 
            // deviceTimeLabel
            // 
            this.deviceTimeLabel.Name = "deviceTimeLabel";
            this.deviceTimeLabel.Size = new System.Drawing.Size(487, 17);
            this.deviceTimeLabel.Spring = true;
            this.deviceTimeLabel.Text = "deviceTimeLabel";
            this.deviceTimeLabel.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // configGroupBox
            // 
            this.configGroupBox.Controls.Add(this.rebootIgnoredPulses);
            this.configGroupBox.Controls.Add(this.rebootIgnoredPulsesTextBox);
            this.configGroupBox.Controls.Add(this.doubleCutModeEnabledCheckBox);
            this.configGroupBox.Controls.Add(this.totalModuloCountersSwappedCheckBox);
            this.configGroupBox.Controls.Add(this.decrHoldingEnabledCheckBox);
            this.configGroupBox.Controls.Add(this.endIgnoredPulses);
            this.configGroupBox.Controls.Add(this.initIgnoredPulses);
            this.configGroupBox.Controls.Add(this.digitalFilterLabel);
            this.configGroupBox.Controls.Add(this.packetSizeLabel);
            this.configGroupBox.Controls.Add(this.beltLenLabel);
            this.configGroupBox.Controls.Add(this.endIgnoredPulsesTextBox);
            this.configGroupBox.Controls.Add(this.initIgnoredPulsesTextBox);
            this.configGroupBox.Controls.Add(this.digitalFilterTextBox);
            this.configGroupBox.Controls.Add(this.packetSizeTextBox);
            this.configGroupBox.Controls.Add(this.beltLenTextBox);
            this.configGroupBox.Controls.Add(this.delTimeTextBox);
            this.configGroupBox.Controls.Add(this.startStopTriggerShootCkeckBox);
            this.configGroupBox.Controls.Add(this.delTimeLabel);
            this.configGroupBox.Location = new System.Drawing.Point(318, 27);
            this.configGroupBox.Name = "configGroupBox";
            this.configGroupBox.Size = new System.Drawing.Size(300, 288);
            this.configGroupBox.TabIndex = 8;
            this.configGroupBox.TabStop = false;
            this.configGroupBox.Text = "configGroupBox";
            // 
            // doubleCutModeEnabledCheckBox
            // 
            this.doubleCutModeEnabledCheckBox.CheckAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.doubleCutModeEnabledCheckBox.Location = new System.Drawing.Point(6, 260);
            this.doubleCutModeEnabledCheckBox.Margin = new System.Windows.Forms.Padding(3, 0, 3, 0);
            this.doubleCutModeEnabledCheckBox.Name = "doubleCutModeEnabledCheckBox";
            this.doubleCutModeEnabledCheckBox.Size = new System.Drawing.Size(288, 17);
            this.doubleCutModeEnabledCheckBox.TabIndex = 17;
            this.doubleCutModeEnabledCheckBox.Text = "doubleCutModeEnabledCheckBox";
            this.doubleCutModeEnabledCheckBox.UseVisualStyleBackColor = true;
            // 
            // totalModuloCountersSwappedCheckBox
            // 
            this.totalModuloCountersSwappedCheckBox.CheckAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.totalModuloCountersSwappedCheckBox.Location = new System.Drawing.Point(6, 243);
            this.totalModuloCountersSwappedCheckBox.Margin = new System.Windows.Forms.Padding(3, 0, 3, 0);
            this.totalModuloCountersSwappedCheckBox.Name = "totalModuloCountersSwappedCheckBox";
            this.totalModuloCountersSwappedCheckBox.Size = new System.Drawing.Size(288, 17);
            this.totalModuloCountersSwappedCheckBox.TabIndex = 16;
            this.totalModuloCountersSwappedCheckBox.Text = "totalModuloCountersSwappedCheckBox";
            this.totalModuloCountersSwappedCheckBox.UseVisualStyleBackColor = true;
            // 
            // decrHoldingEnabledCheckBox
            // 
            this.decrHoldingEnabledCheckBox.CheckAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.decrHoldingEnabledCheckBox.Location = new System.Drawing.Point(6, 226);
            this.decrHoldingEnabledCheckBox.Margin = new System.Windows.Forms.Padding(3, 0, 3, 0);
            this.decrHoldingEnabledCheckBox.Name = "decrHoldingEnabledCheckBox";
            this.decrHoldingEnabledCheckBox.Size = new System.Drawing.Size(288, 17);
            this.decrHoldingEnabledCheckBox.TabIndex = 15;
            this.decrHoldingEnabledCheckBox.Text = "decrHoldingEnabledCheckBox";
            this.decrHoldingEnabledCheckBox.UseVisualStyleBackColor = true;
            // 
            // endIgnoredPulses
            // 
            this.endIgnoredPulses.Location = new System.Drawing.Point(7, 155);
            this.endIgnoredPulses.Name = "endIgnoredPulses";
            this.endIgnoredPulses.Size = new System.Drawing.Size(139, 13);
            this.endIgnoredPulses.TabIndex = 14;
            this.endIgnoredPulses.Text = "endIgnoredPulses";
            // 
            // initIgnoredPulses
            // 
            this.initIgnoredPulses.Location = new System.Drawing.Point(7, 129);
            this.initIgnoredPulses.Name = "initIgnoredPulses";
            this.initIgnoredPulses.Size = new System.Drawing.Size(139, 13);
            this.initIgnoredPulses.TabIndex = 13;
            this.initIgnoredPulses.Text = "initIgnoredPulses";
            // 
            // digitalFilterLabel
            // 
            this.digitalFilterLabel.Location = new System.Drawing.Point(7, 103);
            this.digitalFilterLabel.Name = "digitalFilterLabel";
            this.digitalFilterLabel.Size = new System.Drawing.Size(139, 13);
            this.digitalFilterLabel.TabIndex = 12;
            this.digitalFilterLabel.Text = "digitalFilterLabel";
            // 
            // packetSizeLabel
            // 
            this.packetSizeLabel.Location = new System.Drawing.Point(7, 77);
            this.packetSizeLabel.Name = "packetSizeLabel";
            this.packetSizeLabel.Size = new System.Drawing.Size(139, 13);
            this.packetSizeLabel.TabIndex = 11;
            this.packetSizeLabel.Text = "packetSizeLabel";
            // 
            // beltLenLabel
            // 
            this.beltLenLabel.Location = new System.Drawing.Point(7, 49);
            this.beltLenLabel.Name = "beltLenLabel";
            this.beltLenLabel.Size = new System.Drawing.Size(139, 13);
            this.beltLenLabel.TabIndex = 10;
            this.beltLenLabel.Text = "beltLenLabel";
            // 
            // endIgnoredPulsesTextBox
            // 
            this.endIgnoredPulsesTextBox.Location = new System.Drawing.Point(152, 152);
            this.endIgnoredPulsesTextBox.Name = "endIgnoredPulsesTextBox";
            this.endIgnoredPulsesTextBox.Size = new System.Drawing.Size(142, 20);
            this.endIgnoredPulsesTextBox.TabIndex = 9;
            // 
            // initIgnoredPulsesTextBox
            // 
            this.initIgnoredPulsesTextBox.Location = new System.Drawing.Point(152, 126);
            this.initIgnoredPulsesTextBox.Name = "initIgnoredPulsesTextBox";
            this.initIgnoredPulsesTextBox.Size = new System.Drawing.Size(142, 20);
            this.initIgnoredPulsesTextBox.TabIndex = 8;
            // 
            // digitalFilterTextBox
            // 
            this.digitalFilterTextBox.Location = new System.Drawing.Point(152, 100);
            this.digitalFilterTextBox.Name = "digitalFilterTextBox";
            this.digitalFilterTextBox.Size = new System.Drawing.Size(142, 20);
            this.digitalFilterTextBox.TabIndex = 7;
            // 
            // packetSizeTextBox
            // 
            this.packetSizeTextBox.Location = new System.Drawing.Point(152, 74);
            this.packetSizeTextBox.Name = "packetSizeTextBox";
            this.packetSizeTextBox.Size = new System.Drawing.Size(142, 20);
            this.packetSizeTextBox.TabIndex = 6;
            // 
            // beltLenTextBox
            // 
            this.beltLenTextBox.Location = new System.Drawing.Point(152, 46);
            this.beltLenTextBox.Name = "beltLenTextBox";
            this.beltLenTextBox.Size = new System.Drawing.Size(142, 20);
            this.beltLenTextBox.TabIndex = 4;
            // 
            // delTimeTextBox
            // 
            this.delTimeTextBox.Location = new System.Drawing.Point(152, 20);
            this.delTimeTextBox.Name = "delTimeTextBox";
            this.delTimeTextBox.Size = new System.Drawing.Size(142, 20);
            this.delTimeTextBox.TabIndex = 2;
            // 
            // startStopTriggerShootCkeckBox
            // 
            this.startStopTriggerShootCkeckBox.CheckAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.startStopTriggerShootCkeckBox.Location = new System.Drawing.Point(6, 209);
            this.startStopTriggerShootCkeckBox.Margin = new System.Windows.Forms.Padding(3, 0, 3, 0);
            this.startStopTriggerShootCkeckBox.Name = "startStopTriggerShootCkeckBox";
            this.startStopTriggerShootCkeckBox.Size = new System.Drawing.Size(288, 17);
            this.startStopTriggerShootCkeckBox.TabIndex = 1;
            this.startStopTriggerShootCkeckBox.Text = "startStopTriggerShootCkeckBox";
            this.startStopTriggerShootCkeckBox.UseVisualStyleBackColor = true;
            // 
            // delTimeLabel
            // 
            this.delTimeLabel.Location = new System.Drawing.Point(7, 23);
            this.delTimeLabel.Name = "delTimeLabel";
            this.delTimeLabel.Size = new System.Drawing.Size(139, 13);
            this.delTimeLabel.TabIndex = 0;
            this.delTimeLabel.Text = "delTimeLabel";
            // 
            // pictureBox2
            // 
            this.pictureBox2.Image = global::PC_Interface.Properties.Resources.logo;
            this.pictureBox2.Location = new System.Drawing.Point(12, 149);
            this.pictureBox2.Name = "pictureBox2";
            this.pictureBox2.Size = new System.Drawing.Size(300, 166);
            this.pictureBox2.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pictureBox2.TabIndex = 10;
            this.pictureBox2.TabStop = false;
            // 
            // rebootIgnoredPulses
            // 
            this.rebootIgnoredPulses.Location = new System.Drawing.Point(7, 181);
            this.rebootIgnoredPulses.Name = "rebootIgnoredPulses";
            this.rebootIgnoredPulses.Size = new System.Drawing.Size(139, 13);
            this.rebootIgnoredPulses.TabIndex = 19;
            this.rebootIgnoredPulses.Text = "rebootPulses";
            // 
            // rebootIgnoredPulsesTextBox
            // 
            this.rebootIgnoredPulsesTextBox.Location = new System.Drawing.Point(152, 178);
            this.rebootIgnoredPulsesTextBox.Name = "rebootIgnoredPulsesTextBox";
            this.rebootIgnoredPulsesTextBox.Size = new System.Drawing.Size(142, 20);
            this.rebootIgnoredPulsesTextBox.TabIndex = 18;
            // 
            // MainForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(629, 340);
            this.Controls.Add(this.pictureBox2);
            this.Controls.Add(this.configGroupBox);
            this.Controls.Add(this.statusStrip1);
            this.Controls.Add(this.stateGroupBox);
            this.Controls.Add(this.menuStrip1);
            this.MainMenuStrip = this.menuStrip1;
            this.Name = "MainForm";
            this.Text = "mainForm";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.MainForm_FormClosing);
            this.stateGroupBox.ResumeLayout(false);
            this.stateGroupBox.PerformLayout();
            this.menuStrip1.ResumeLayout(false);
            this.menuStrip1.PerformLayout();
            this.statusStrip1.ResumeLayout(false);
            this.statusStrip1.PerformLayout();
            this.configGroupBox.ResumeLayout(false);
            this.configGroupBox.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox2)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion
        private System.Windows.Forms.GroupBox stateGroupBox;
        private System.Windows.Forms.MenuStrip menuStrip1;
        private System.Windows.Forms.ToolStripMenuItem comMenuItem;
        private System.Windows.Forms.ToolStripMenuItem connectMenuItem;
        private System.Windows.Forms.ToolStripMenuItem disconnectMenuItem;
        private System.Windows.Forms.StatusStrip statusStrip1;
        private System.Windows.Forms.ToolStripStatusLabel connectionStatusLabel;
        private System.Windows.Forms.ToolStripMenuItem commandsMenuItem;
        private System.Windows.Forms.ToolStripMenuItem rebootMenuItem;
        private System.Windows.Forms.ToolStripMenuItem synchronizeTimeMenuItem;
        private System.Windows.Forms.ToolStripStatusLabel deviceTimeLabel;
        private System.Windows.Forms.GroupBox configGroupBox;
        private System.Windows.Forms.ToolStripMenuItem languageToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem englishToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem polskiToolStripMenuItem;
        private System.Windows.Forms.TextBox delTimeTextBox;
        private System.Windows.Forms.CheckBox startStopTriggerShootCkeckBox;
        private System.Windows.Forms.Label delTimeLabel;
        private System.Windows.Forms.ToolStripMenuItem downloadConfigurationMenuItem;
        private System.Windows.Forms.ToolStripMenuItem uploadConfigurationMenuItem;
        private System.Windows.Forms.ToolStripSeparator aToolStripMenuItem;
        private System.Windows.Forms.CheckBox doubleCutModeEnabledCheckBox;
        private System.Windows.Forms.CheckBox totalModuloCountersSwappedCheckBox;
        private System.Windows.Forms.CheckBox decrHoldingEnabledCheckBox;
        private System.Windows.Forms.Label endIgnoredPulses;
        private System.Windows.Forms.Label initIgnoredPulses;
        private System.Windows.Forms.Label digitalFilterLabel;
        private System.Windows.Forms.Label packetSizeLabel;
        private System.Windows.Forms.Label beltLenLabel;
        private System.Windows.Forms.TextBox endIgnoredPulsesTextBox;
        private System.Windows.Forms.TextBox initIgnoredPulsesTextBox;
        private System.Windows.Forms.TextBox digitalFilterTextBox;
        private System.Windows.Forms.TextBox packetSizeTextBox;
        private System.Windows.Forms.TextBox beltLenTextBox;
        private System.Windows.Forms.Label removedPagesLabel;
        private System.Windows.Forms.Label moduloPagesLabel;
        private System.Windows.Forms.Label totalPagesLabel;
        private System.Windows.Forms.PictureBox pictureBox2;
        private System.Windows.Forms.Label totalPagesTextBox;
        private System.Windows.Forms.Label removedPagesTextBox;
        private System.Windows.Forms.Label moduloPagesTextBox;
        private System.Windows.Forms.ToolStripMenuItem uploadBinaryMenuItem;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator1;
        private System.Windows.Forms.ToolStripMenuItem rebootAndUploadBinaryMenuItem;
        private System.Windows.Forms.ToolStripMenuItem collectLogsMenuItem;
        private System.Windows.Forms.Label rebootIgnoredPulses;
        private System.Windows.Forms.TextBox rebootIgnoredPulsesTextBox;
    }
}

