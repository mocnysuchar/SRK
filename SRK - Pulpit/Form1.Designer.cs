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
            button4 = new Button();
            button5 = new Button();
            button6 = new Button();
            rozjazd1 = new Button();
            button8 = new Button();
            button9 = new Button();
            button10 = new Button();
            button11 = new Button();
            textBox1 = new TextBox();
            panel2 = new Panel();
            panel3 = new Panel();
            panel10 = new Panel();
            panel5 = new Panel();
            panel6 = new Panel();
            panel7 = new Panel();
            panel4 = new Panel();
            panel8 = new Panel();
            panel9 = new Panel();
            panel11 = new Panel();
            panel12 = new Panel();
            panel13 = new Panel();
            panel14 = new Panel();
            rozjazd2 = new Button();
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
            button2.Location = new Point(213, 12);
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
            panel1.Location = new Point(276, 174);
            panel1.Name = "panel1";
            panel1.Size = new Size(150, 10);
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
            textBoxLog.Size = new Size(195, 290);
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
            // button4
            // 
            button4.Location = new Point(906, 12);
            button4.Name = "button4";
            button4.Size = new Size(85, 23);
            button4.TabIndex = 8;
            button4.Text = "Tor 1 Zajęty";
            button4.UseVisualStyleBackColor = true;
            button4.Click += button4_Click;
            // 
            // button5
            // 
            button5.Location = new Point(906, 41);
            button5.Name = "button5";
            button5.Size = new Size(85, 23);
            button5.TabIndex = 9;
            button5.Text = "Tor 1 Wolny";
            button5.UseVisualStyleBackColor = true;
            button5.Click += button5_Click;
            // 
            // button6
            // 
            button6.Location = new Point(825, 12);
            button6.Name = "button6";
            button6.Size = new Size(75, 23);
            button6.TabIndex = 10;
            button6.Text = "Przebieg";
            button6.UseVisualStyleBackColor = true;
            button6.Click += button6_Click;
            // 
            // rozjazd1
            // 
            rozjazd1.Location = new Point(744, 41);
            rozjazd1.Name = "rozjazd1";
            rozjazd1.Size = new Size(75, 23);
            rozjazd1.TabIndex = 11;
            rozjazd1.Text = "Rozjazd 1";
            rozjazd1.UseVisualStyleBackColor = true;
            rozjazd1.Click += rozjazd1_Click;
            // 
            // button8
            // 
            button8.Location = new Point(825, 72);
            button8.Name = "button8";
            button8.Size = new Size(75, 23);
            button8.TabIndex = 12;
            button8.Text = "Czujnik1";
            button8.UseVisualStyleBackColor = true;
            button8.Click += button8_Click;
            // 
            // button9
            // 
            button9.Location = new Point(825, 101);
            button9.Name = "button9";
            button9.Size = new Size(75, 23);
            button9.TabIndex = 13;
            button9.Text = "Czujnik2";
            button9.UseVisualStyleBackColor = true;
            button9.Click += button9_Click;
            // 
            // button10
            // 
            button10.Location = new Point(825, 130);
            button10.Name = "button10";
            button10.Size = new Size(75, 23);
            button10.TabIndex = 14;
            button10.Text = "ZwolnijP";
            button10.UseVisualStyleBackColor = true;
            button10.Click += button10_Click;
            // 
            // button11
            // 
            button11.Location = new Point(825, 159);
            button11.Name = "button11";
            button11.Size = new Size(75, 23);
            button11.TabIndex = 15;
            button11.Text = "Sz";
            button11.UseVisualStyleBackColor = true;
            button11.Click += button11_Click;
            // 
            // textBox1
            // 
            textBox1.Location = new Point(213, 274);
            textBox1.Multiline = true;
            textBox1.Name = "textBox1";
            textBox1.ReadOnly = true;
            textBox1.ScrollBars = ScrollBars.Vertical;
            textBox1.Size = new Size(559, 290);
            textBox1.TabIndex = 16;
            // 
            // panel2
            // 
            panel2.BackColor = SystemColors.GrayText;
            panel2.Location = new Point(252, 174);
            panel2.Name = "panel2";
            panel2.Size = new Size(20, 10);
            panel2.TabIndex = 4;
            // 
            // panel3
            // 
            panel3.BackColor = SystemColors.GrayText;
            panel3.Location = new Point(232, 193);
            panel3.Name = "panel3";
            panel3.Size = new Size(10, 27);
            panel3.TabIndex = 5;
            panel3.Paint += panel3_Paint;
            // 
            // panel10
            // 
            panel10.BackColor = SystemColors.GrayText;
            panel10.Location = new Point(459, 174);
            panel10.Name = "panel10";
            panel10.Size = new Size(10, 27);
            panel10.TabIndex = 6;
            // 
            // panel5
            // 
            panel5.BackColor = SystemColors.GrayText;
            panel5.Location = new Point(232, 210);
            panel5.Name = "panel5";
            panel5.Size = new Size(40, 10);
            panel5.TabIndex = 6;
            panel5.Paint += panel5_Paint;
            // 
            // panel6
            // 
            panel6.BackColor = SystemColors.GrayText;
            panel6.Location = new Point(276, 210);
            panel6.Name = "panel6";
            panel6.Size = new Size(150, 10);
            panel6.TabIndex = 4;
            panel6.Paint += panel6_Paint;
            // 
            // panel7
            // 
            panel7.BackColor = SystemColors.GrayText;
            panel7.Location = new Point(185, 174);
            panel7.Name = "panel7";
            panel7.Size = new Size(57, 10);
            panel7.TabIndex = 5;
            // 
            // panel4
            // 
            panel4.BackColor = SystemColors.GrayText;
            panel4.Location = new Point(242, 174);
            panel4.Name = "panel4";
            panel4.Size = new Size(10, 10);
            panel4.TabIndex = 6;
            // 
            // panel8
            // 
            panel8.BackColor = SystemColors.GrayText;
            panel8.Location = new Point(232, 184);
            panel8.Name = "panel8";
            panel8.Size = new Size(10, 10);
            panel8.TabIndex = 7;
            panel8.Paint += panel8_Paint;
            // 
            // panel9
            // 
            panel9.BackColor = SystemColors.GrayText;
            panel9.Location = new Point(429, 174);
            panel9.Name = "panel9";
            panel9.Size = new Size(40, 10);
            panel9.TabIndex = 7;
            // 
            // panel11
            // 
            panel11.BackColor = SystemColors.GrayText;
            panel11.Location = new Point(459, 201);
            panel11.Name = "panel11";
            panel11.Size = new Size(10, 10);
            panel11.TabIndex = 8;
            // 
            // panel12
            // 
            panel12.BackColor = SystemColors.GrayText;
            panel12.Location = new Point(429, 210);
            panel12.Name = "panel12";
            panel12.Size = new Size(20, 10);
            panel12.TabIndex = 5;
            // 
            // panel13
            // 
            panel13.BackColor = SystemColors.GrayText;
            panel13.Location = new Point(449, 210);
            panel13.Name = "panel13";
            panel13.Size = new Size(10, 10);
            panel13.TabIndex = 7;
            // 
            // panel14
            // 
            panel14.BackColor = SystemColors.GrayText;
            panel14.Location = new Point(459, 210);
            panel14.Name = "panel14";
            panel14.Size = new Size(57, 10);
            panel14.TabIndex = 6;
            // 
            // rozjazd2
            // 
            rozjazd2.Location = new Point(825, 41);
            rozjazd2.Name = "rozjazd2";
            rozjazd2.Size = new Size(75, 23);
            rozjazd2.TabIndex = 17;
            rozjazd2.Text = "Rozjazd 2";
            rozjazd2.UseVisualStyleBackColor = true;
            rozjazd2.Click += rozjazd2_Click;
            // 
            // Form1
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(1002, 607);
            Controls.Add(rozjazd2);
            Controls.Add(panel14);
            Controls.Add(panel13);
            Controls.Add(panel12);
            Controls.Add(panel11);
            Controls.Add(panel10);
            Controls.Add(panel9);
            Controls.Add(panel1);
            Controls.Add(panel8);
            Controls.Add(panel4);
            Controls.Add(panel3);
            Controls.Add(panel7);
            Controls.Add(panel6);
            Controls.Add(panel5);
            Controls.Add(panel2);
            Controls.Add(textBox1);
            Controls.Add(button11);
            Controls.Add(button10);
            Controls.Add(button9);
            Controls.Add(button8);
            Controls.Add(rozjazd1);
            Controls.Add(button6);
            Controls.Add(button5);
            Controls.Add(button4);
            Controls.Add(buttonSend);
            Controls.Add(textBoxCommand);
            Controls.Add(textBoxLog);
            Controls.Add(comboBoxPorts);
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
        private Button button4;
        private Button button5;
        private Button button6;
        private Button rozjazd1;
        private Button button8;
        private Button button9;
        private Button button10;
        private Button button11;
        private TextBox textBox1;
        private Panel panel2;
        private Panel panel3;
        private Panel panel5;
        private Panel panel6;
        private Panel panel7;
        private Panel panel4;
        private Panel panel8;
        private Panel panel9;
        private Panel panel10;
        private Panel panel11;
        private Panel panel12;
        private Panel panel13;
        private Panel panel14;
        private Button rozjazd2;
    }
}
