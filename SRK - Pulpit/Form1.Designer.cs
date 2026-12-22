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
            semBGreen = new Panel();
            semBRed = new Panel();
            semBbase = new Panel();
            semCbase = new Panel();
            semCRed = new Panel();
            semCGreen = new Panel();
            semFbase = new Panel();
            semFRed = new Panel();
            semFGreen = new Panel();
            semAbase = new Panel();
            semARed = new Panel();
            semAGreen = new Panel();
            semDbase = new Panel();
            semDRed = new Panel();
            semDGreen = new Panel();
            semEbase = new Panel();
            semERed = new Panel();
            semEGreen = new Panel();
            openFileDialog1 = new OpenFileDialog();
            comboBox1 = new ComboBox();
            comboBox2 = new ComboBox();
            Sygnal1 = new Button();
            label1 = new Label();
            label2 = new Label();
            label3 = new Label();
            label4 = new Label();
            label5 = new Label();
            label6 = new Label();
            button7 = new Button();
            comboBox3 = new ComboBox();
            comboBox4 = new ComboBox();
            button12 = new Button();
            button13 = new Button();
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
            panel1.BackColor = SystemColors.ControlLight;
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
            textBoxLog.Font = new Font("Segoe UI", 8.25F);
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
            textBox1.Font = new Font("Segoe UI", 8.25F);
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
            panel2.BackColor = SystemColors.ControlLight;
            panel2.Location = new Point(258, 174);
            panel2.Name = "panel2";
            panel2.Size = new Size(15, 10);
            panel2.TabIndex = 4;
            // 
            // panel3
            // 
            panel3.BackColor = SystemColors.ControlLight;
            panel3.Location = new Point(233, 198);
            panel3.Name = "panel3";
            panel3.Size = new Size(10, 22);
            panel3.TabIndex = 5;
            panel3.Paint += panel3_Paint;
            // 
            // panel10
            // 
            panel10.BackColor = SystemColors.ControlLight;
            panel10.Location = new Point(459, 174);
            panel10.Name = "panel10";
            panel10.Size = new Size(10, 22);
            panel10.TabIndex = 6;
            // 
            // panel5
            // 
            panel5.BackColor = SystemColors.ControlLight;
            panel5.Location = new Point(233, 210);
            panel5.Name = "panel5";
            panel5.Size = new Size(40, 10);
            panel5.TabIndex = 6;
            panel5.Paint += panel5_Paint;
            // 
            // panel6
            // 
            panel6.BackColor = SystemColors.ControlLight;
            panel6.Location = new Point(276, 210);
            panel6.Name = "panel6";
            panel6.Size = new Size(150, 10);
            panel6.TabIndex = 4;
            panel6.Paint += panel6_Paint;
            // 
            // panel7
            // 
            panel7.BackColor = SystemColors.ControlLight;
            panel7.Location = new Point(144, 174);
            panel7.Name = "panel7";
            panel7.Size = new Size(99, 10);
            panel7.TabIndex = 5;
            // 
            // panel4
            // 
            panel4.BackColor = SystemColors.ControlLight;
            panel4.Location = new Point(243, 174);
            panel4.Name = "panel4";
            panel4.Size = new Size(13, 10);
            panel4.TabIndex = 6;
            // 
            // panel8
            // 
            panel8.BackColor = SystemColors.ControlLight;
            panel8.Location = new Point(233, 184);
            panel8.Name = "panel8";
            panel8.Size = new Size(10, 13);
            panel8.TabIndex = 7;
            panel8.Paint += panel8_Paint;
            // 
            // panel9
            // 
            panel9.BackColor = SystemColors.ControlLight;
            panel9.Location = new Point(429, 174);
            panel9.Name = "panel9";
            panel9.Size = new Size(40, 10);
            panel9.TabIndex = 7;
            // 
            // panel11
            // 
            panel11.BackColor = SystemColors.ControlLight;
            panel11.Location = new Point(459, 198);
            panel11.Name = "panel11";
            panel11.Size = new Size(10, 13);
            panel11.TabIndex = 8;
            // 
            // panel12
            // 
            panel12.BackColor = SystemColors.ControlLight;
            panel12.Location = new Point(429, 210);
            panel12.Name = "panel12";
            panel12.Size = new Size(15, 10);
            panel12.TabIndex = 5;
            // 
            // panel13
            // 
            panel13.BackColor = SystemColors.ControlLight;
            panel13.Location = new Point(446, 210);
            panel13.Name = "panel13";
            panel13.Size = new Size(13, 10);
            panel13.TabIndex = 7;
            // 
            // panel14
            // 
            panel14.BackColor = SystemColors.ControlLight;
            panel14.Location = new Point(459, 210);
            panel14.Name = "panel14";
            panel14.Size = new Size(99, 10);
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
            // semBGreen
            // 
            semBGreen.BackColor = Color.DarkGreen;
            semBGreen.Location = new Point(276, 160);
            semBGreen.Name = "semBGreen";
            semBGreen.Size = new Size(8, 8);
            semBGreen.TabIndex = 7;
            // 
            // semBRed
            // 
            semBRed.BackColor = Color.DarkRed;
            semBRed.Location = new Point(286, 160);
            semBRed.Name = "semBRed";
            semBRed.Size = new Size(8, 8);
            semBRed.TabIndex = 8;
            // 
            // semBbase
            // 
            semBbase.BackColor = Color.Black;
            semBbase.Location = new Point(296, 162);
            semBbase.Name = "semBbase";
            semBbase.Size = new Size(10, 4);
            semBbase.TabIndex = 18;
            // 
            // semCbase
            // 
            semCbase.BackColor = Color.Black;
            semCbase.Location = new Point(296, 201);
            semCbase.Name = "semCbase";
            semCbase.Size = new Size(10, 4);
            semCbase.TabIndex = 21;
            // 
            // semCRed
            // 
            semCRed.BackColor = Color.DarkRed;
            semCRed.Location = new Point(286, 199);
            semCRed.Name = "semCRed";
            semCRed.Size = new Size(8, 8);
            semCRed.TabIndex = 20;
            // 
            // semCGreen
            // 
            semCGreen.BackColor = Color.DarkGreen;
            semCGreen.Location = new Point(276, 199);
            semCGreen.Name = "semCGreen";
            semCGreen.Size = new Size(8, 8);
            semCGreen.TabIndex = 19;
            // 
            // semFbase
            // 
            semFbase.BackColor = Color.Black;
            semFbase.Location = new Point(540, 201);
            semFbase.Name = "semFbase";
            semFbase.Size = new Size(10, 4);
            semFbase.TabIndex = 21;
            // 
            // semFRed
            // 
            semFRed.BackColor = Color.DarkRed;
            semFRed.Location = new Point(530, 199);
            semFRed.Name = "semFRed";
            semFRed.Size = new Size(8, 8);
            semFRed.TabIndex = 20;
            // 
            // semFGreen
            // 
            semFGreen.BackColor = Color.DarkGreen;
            semFGreen.Location = new Point(520, 199);
            semFGreen.Name = "semFGreen";
            semFGreen.Size = new Size(8, 8);
            semFGreen.TabIndex = 19;
            // 
            // semAbase
            // 
            semAbase.BackColor = Color.Black;
            semAbase.Location = new Point(152, 190);
            semAbase.Name = "semAbase";
            semAbase.Size = new Size(10, 4);
            semAbase.TabIndex = 21;
            // 
            // semARed
            // 
            semARed.BackColor = Color.DarkRed;
            semARed.Location = new Point(164, 188);
            semARed.Name = "semARed";
            semARed.Size = new Size(8, 8);
            semARed.TabIndex = 20;
            // 
            // semAGreen
            // 
            semAGreen.BackColor = Color.DarkGreen;
            semAGreen.Location = new Point(174, 188);
            semAGreen.Name = "semAGreen";
            semAGreen.Size = new Size(8, 8);
            semAGreen.TabIndex = 19;
            // 
            // semDbase
            // 
            semDbase.BackColor = Color.Black;
            semDbase.Location = new Point(396, 190);
            semDbase.Name = "semDbase";
            semDbase.Size = new Size(10, 4);
            semDbase.TabIndex = 24;
            // 
            // semDRed
            // 
            semDRed.BackColor = Color.DarkRed;
            semDRed.Location = new Point(408, 188);
            semDRed.Name = "semDRed";
            semDRed.Size = new Size(8, 8);
            semDRed.TabIndex = 23;
            // 
            // semDGreen
            // 
            semDGreen.BackColor = Color.DarkGreen;
            semDGreen.Location = new Point(418, 188);
            semDGreen.Name = "semDGreen";
            semDGreen.Size = new Size(8, 8);
            semDGreen.TabIndex = 22;
            // 
            // semEbase
            // 
            semEbase.BackColor = Color.Black;
            semEbase.Location = new Point(396, 226);
            semEbase.Name = "semEbase";
            semEbase.Size = new Size(10, 4);
            semEbase.TabIndex = 24;
            // 
            // semERed
            // 
            semERed.BackColor = Color.DarkRed;
            semERed.Location = new Point(408, 224);
            semERed.Name = "semERed";
            semERed.Size = new Size(8, 8);
            semERed.TabIndex = 23;
            // 
            // semEGreen
            // 
            semEGreen.BackColor = Color.DarkGreen;
            semEGreen.Location = new Point(418, 224);
            semEGreen.Name = "semEGreen";
            semEGreen.Size = new Size(8, 8);
            semEGreen.TabIndex = 22;
            // 
            // openFileDialog1
            // 
            openFileDialog1.FileName = "openFileDialog1";
            openFileDialog1.FileOk += openFileDialog1_FileOk;
            // 
            // comboBox1
            // 
            comboBox1.DropDownStyle = ComboBoxStyle.DropDownList;
            comboBox1.FormattingEnabled = true;
            comboBox1.Items.AddRange(new object[] { "S1", "S2", "S4" });
            comboBox1.Location = new Point(888, 187);
            comboBox1.Name = "comboBox1";
            comboBox1.Size = new Size(103, 23);
            comboBox1.TabIndex = 25;
            comboBox1.SelectedIndexChanged += comboBox1_SelectedIndexChanged_1;
            // 
            // comboBox2
            // 
            comboBox2.DropDownStyle = ComboBoxStyle.DropDownList;
            comboBox2.FormattingEnabled = true;
            comboBox2.Items.AddRange(new object[] { "SemA", "SemB", "SemC", "SemD", "SemE", "SemF" });
            comboBox2.Location = new Point(779, 187);
            comboBox2.Name = "comboBox2";
            comboBox2.Size = new Size(103, 23);
            comboBox2.TabIndex = 26;
            // 
            // Sygnal1
            // 
            Sygnal1.Location = new Point(779, 216);
            Sygnal1.Name = "Sygnal1";
            Sygnal1.Size = new Size(213, 23);
            Sygnal1.TabIndex = 27;
            Sygnal1.Text = "Sygnał";
            Sygnal1.UseVisualStyleBackColor = true;
            Sygnal1.Click += Sygnal1_Click;
            // 
            // label1
            // 
            label1.AutoSize = true;
            label1.Location = new Point(144, 196);
            label1.Name = "label1";
            label1.Size = new Size(38, 15);
            label1.TabIndex = 28;
            label1.Text = "SemA";
            // 
            // label2
            // 
            label2.AutoSize = true;
            label2.Location = new Point(268, 144);
            label2.Name = "label2";
            label2.Size = new Size(37, 15);
            label2.TabIndex = 29;
            label2.Text = "SemB";
            // 
            // label3
            // 
            label3.AutoSize = true;
            label3.Location = new Point(268, 184);
            label3.Name = "label3";
            label3.Size = new Size(38, 15);
            label3.TabIndex = 30;
            label3.Text = "SemC";
            // 
            // label4
            // 
            label4.AutoSize = true;
            label4.Location = new Point(388, 195);
            label4.Name = "label4";
            label4.Size = new Size(38, 15);
            label4.TabIndex = 31;
            label4.Text = "SemD";
            // 
            // label5
            // 
            label5.AutoSize = true;
            label5.Location = new Point(388, 235);
            label5.Name = "label5";
            label5.Size = new Size(36, 15);
            label5.TabIndex = 32;
            label5.Text = "SemE";
            // 
            // label6
            // 
            label6.AutoSize = true;
            label6.Location = new Point(520, 182);
            label6.Name = "label6";
            label6.Size = new Size(36, 15);
            label6.TabIndex = 33;
            label6.Text = "SemF";
            // 
            // button7
            // 
            button7.Location = new Point(319, 12);
            button7.Name = "button7";
            button7.Size = new Size(100, 23);
            button7.TabIndex = 34;
            button7.Text = "Pobierz dane";
            button7.UseVisualStyleBackColor = true;
            button7.Click += button7_Click;
            // 
            // comboBox3
            // 
            comboBox3.DropDownStyle = ComboBoxStyle.DropDownList;
            comboBox3.FormattingEnabled = true;
            comboBox3.Items.AddRange(new object[] { "SemA", "SemB", "SemC", "SemD", "SemE", "SemF" });
            comboBox3.Location = new Point(779, 273);
            comboBox3.Name = "comboBox3";
            comboBox3.Size = new Size(103, 23);
            comboBox3.TabIndex = 35;
            comboBox3.SelectedIndexChanged += comboBox3_SelectedIndexChanged;
            // 
            // comboBox4
            // 
            comboBox4.DropDownStyle = ComboBoxStyle.DropDownList;
            comboBox4.FormattingEnabled = true;
            comboBox4.Items.AddRange(new object[] { "S1", "S2" });
            comboBox4.Location = new Point(887, 273);
            comboBox4.Name = "comboBox4";
            comboBox4.Size = new Size(103, 23);
            comboBox4.TabIndex = 36;
            // 
            // button12
            // 
            button12.Location = new Point(779, 302);
            button12.Name = "button12";
            button12.Size = new Size(213, 23);
            button12.TabIndex = 37;
            button12.Text = "Przebieg";
            button12.UseVisualStyleBackColor = true;
            button12.Click += button12_Click;
            // 
            // button13
            // 
            button13.Location = new Point(779, 331);
            button13.Name = "button13";
            button13.Size = new Size(213, 23);
            button13.TabIndex = 38;
            button13.Text = "Rozwiązywanie przebiegu";
            button13.UseVisualStyleBackColor = true;
            button13.Click += button13_Click;
            // 
            // Form1
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(1002, 607);
            Controls.Add(button13);
            Controls.Add(button12);
            Controls.Add(comboBox4);
            Controls.Add(comboBox3);
            Controls.Add(button7);
            Controls.Add(label6);
            Controls.Add(label5);
            Controls.Add(label4);
            Controls.Add(label3);
            Controls.Add(label2);
            Controls.Add(label1);
            Controls.Add(Sygnal1);
            Controls.Add(comboBox2);
            Controls.Add(comboBox1);
            Controls.Add(semEbase);
            Controls.Add(semERed);
            Controls.Add(semDbase);
            Controls.Add(semEGreen);
            Controls.Add(semDRed);
            Controls.Add(semAbase);
            Controls.Add(semDGreen);
            Controls.Add(semARed);
            Controls.Add(semFbase);
            Controls.Add(semAGreen);
            Controls.Add(semFRed);
            Controls.Add(semCbase);
            Controls.Add(semFGreen);
            Controls.Add(semCRed);
            Controls.Add(semBbase);
            Controls.Add(semCGreen);
            Controls.Add(semBRed);
            Controls.Add(semBGreen);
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
            Text = "SRK Pulpit";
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
        private Panel semBGreen;
        private Panel semBRed;
        private Panel semBbase;
        private Panel semCbase;
        private Panel semCRed;
        private Panel semCGreen;
        private Panel semFbase;
        private Panel semFRed;
        private Panel semFGreen;
        private Panel semAGreen;
        private Panel semAbase;
        private Panel semARed;
        private Panel semDbase;
        private Panel semDRed;
        private Panel semDGreen;
        private Panel semEbase;
        private Panel semERed;
        private Panel semEGreen;
        private OpenFileDialog openFileDialog1;
        private ComboBox comboBox1;
        private ComboBox comboBox2;
        private Button Sygnal1;
        private Label label1;
        private Label label2;
        private Label label3;
        private Label label4;
        private Label label5;
        private Label label6;
        private Button button7;
        private ComboBox comboBox3;
        private ComboBox comboBox4;
        private Button button12;
        private Button button13;
    }
}
