namespace SRK___Pulpit
{
    partial class Form1
    {
        /// <summary>
        ///  Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        ///  Clean up any resources being used.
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
        ///  Required method for Designer support - do not modify
        ///  the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            button1 = new Button();
            button2 = new Button();
            button3 = new Button();
            panel1 = new Panel();
            comboBoxPorts = new ComboBox();
            textBoxLog = new TextBox();
            textBoxCommand = new TextBox();
            buttonSend = new Button();
            SuspendLayout();
            // 
            // button1
            // 
            button1.Location = new Point(12, 12);
            button1.Name = "button1";
            button1.Size = new Size(100, 23);
            button1.TabIndex = 0;
            button1.Text = "Połącz";
            button1.UseVisualStyleBackColor = true;
            button1.Click += button1_Click;
            // 
            // button2
            // 
            button2.Enabled = false;
            button2.Location = new Point(222, 12);
            button2.Name = "button2";
            button2.Size = new Size(100, 23);
            button2.TabIndex = 1;
            button2.Text = "Rozłącz";
            button2.UseVisualStyleBackColor = true;
            button2.Click += button2_Click;
            // 
            // button3
            // 
            button3.Location = new Point(117, 12);
            button3.Name = "button3";
            button3.Size = new Size(90, 23);
            button3.TabIndex = 2;
            button3.Text = "Wyczyść";
            button3.UseVisualStyleBackColor = true;
            button3.Click += button3_Click;
            // 
            // panel1
            // 
            panel1.BackColor = SystemColors.GrayText;
            panel1.Location = new Point(296, 179);
            panel1.Name = "panel1";
            panel1.Size = new Size(150, 8);
            panel1.TabIndex = 3;
            panel1.Paint += panel1_Paint;
            // 
            // comboBoxPorts
            // 
            comboBoxPorts.DropDownStyle = ComboBoxStyle.DropDownList;
            comboBoxPorts.FormattingEnabled = true;
            comboBoxPorts.Location = new Point(12, 72);
            comboBoxPorts.Name = "comboBoxPorts";
            comboBoxPorts.Size = new Size(100, 23);
            comboBoxPorts.TabIndex = 4;
            // 
            // textBoxLog
            // 
            textBoxLog.Location = new Point(12, 274);
            textBoxLog.Multiline = true;
            textBoxLog.Name = "textBoxLog";
            textBoxLog.ReadOnly = true;
            textBoxLog.ScrollBars = ScrollBars.Vertical;
            textBoxLog.Size = new Size(760, 290);
            textBoxLog.TabIndex = 5;
            textBoxLog.TextChanged += textBoxLog_TextChanged;
            // 
            // textBoxCommand
            // 
            textBoxCommand.Location = new Point(12, 570);
            textBoxCommand.Name = "textBoxCommand";
            textBoxCommand.Size = new Size(680, 23);
            textBoxCommand.TabIndex = 6;
            textBoxCommand.TextChanged += textBoxCommand_TextChanged;
            textBoxCommand.KeyDown += textBoxCommand_KeyDown;
            // 
            // buttonSend
            // 
            buttonSend.Location = new Point(698, 570);
            buttonSend.Name = "buttonSend";
            buttonSend.Size = new Size(74, 25);
            buttonSend.TabIndex = 7;
            buttonSend.Text = "Wyślij";
            buttonSend.UseVisualStyleBackColor = true;
            buttonSend.Click += buttonSend_Click;
            // 
            // Form1
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(811, 607);
            Controls.Add(buttonSend);
            Controls.Add(textBoxCommand);
            Controls.Add(textBoxLog);
            Controls.Add(comboBoxPorts);
            Controls.Add(panel1);
            Controls.Add(button3);
            Controls.Add(button2);
            Controls.Add(button1);
            Name = "Form1";
            Text = "Form1";
            Load += Form1_Load;
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private Button button1;
        private Button button2;
        private Button button3;
        private Panel panel1;
        private ComboBox comboBoxPorts;
        private TextBox textBoxLog;
        private TextBox textBoxCommand;
        private Button buttonSend;
    }
}
