using System.IO.Ports;
using System.Text;

namespace SRK___Pulpit
{
    public partial class Form1 : Form
    {
        private readonly SerialPort serialPort = new SerialPort();

        int[] rozjazdnabok = new int[2]; // Tablica przechowująca pozycje rozjazdów (0 - zasadnicza, 1 - boczna)
        int[] odcinekrozjazd = new int[4] { 1, 0, 0, 1 };
        int[] odcinek = new int[4]; // Tablica przechowująca stany odcinków (0 - wolny, 1 - przebieg, 2 - zajęty)
        private readonly StringBuilder serialBuffer = new StringBuilder();
        private readonly bool[] semS4 = new bool[6]; // które semafory mają migać na S4 (zielony)
        private readonly bool[] semSz = new bool[6]; // które semafory mają migać na Sz (czerwony)
        private bool stanMigania = false;            // wspólny stan mignięcia (on/off)
        private readonly System.Windows.Forms.Timer timerMigania = new System.Windows.Forms.Timer();
        private Panel[] semRed = Array.Empty<Panel>();
        private Panel[] semGreen = Array.Empty<Panel>();
        public Form1()
        {
            InitializeComponent();
            serialPort.NewLine = "\n";
            serialPort.Encoding = Encoding.UTF8;
            serialPort.DataReceived += SerialPort_DataReceived;

            comboBoxPorts.Items.AddRange(SerialPort.GetPortNames());
            if (comboBoxPorts.Items.Count > 0)
                comboBoxPorts.SelectedIndex = 0;
            semRed = new[] { semARed, semBRed, semCRed, semDRed, semERed, semFRed };
            semGreen = new[] { semAGreen, semBGreen, semCGreen, semDGreen, semEGreen, semFGreen };
            timerMigania.Interval = 500;
            timerMigania.Tick += TimerMigania_Tick;
            timerMigania.Start();
        }

        private void TimerMigania_Tick(object? sender, EventArgs e)
        {
            stanMigania = !stanMigania;

            for (int i = 0; i < semGreen.Length; i++)
            {
                if (semS4[i])
                {
                    semGreen[i].BackColor = stanMigania ? Color.Lime : Color.DarkGreen;
                }
            }
            for (int i = 0; i < semRed.Length; i++)
            {
                if (semSz[i])
                {
                    semRed[i].BackColor = stanMigania ? Color.Red : Color.DarkRed;
                }
            }
        }
        private void button1_Click(object sender, EventArgs e)
        {
            if (serialPort.IsOpen || comboBoxPorts.SelectedItem == null)
            {
                return;
            }

            try
            {
                serialPort.PortName = comboBoxPorts.SelectedItem.ToString();
                serialPort.BaudRate = 115200; // Taka sama prędkość jak w Arduino
                serialPort.ReadTimeout = 500;
                serialPort.Open();

                button1.Enabled = false;
                button2.Enabled = true;
                comboBoxPorts.Enabled = false;
            }
            catch
            {
                MessageBox.Show("Nie można otworzyć portu COM.");
            }
        }

        private void Form1_Load(object sender, EventArgs e)
        {

        }

        private void button2_Click(object sender, EventArgs e)
        {
            serialPort.Close();
            button1.Enabled = true;
            button2.Enabled = false;
            comboBoxPorts.Enabled = true;
        }

        private void button3_Click(object sender, EventArgs e)
        {
            textBoxLog.Clear();
            textBox1.Clear();
            panel1.BackColor = SystemColors.ControlLight;
            panel2.BackColor = SystemColors.ControlLight;
            panel3.BackColor = SystemColors.ControlLight;
            panel10.BackColor = SystemColors.ControlLight;
            panel5.BackColor = SystemColors.ControlLight;
            panel6.BackColor = SystemColors.ControlLight;
            panel7.BackColor = SystemColors.ControlLight;
            panel4.BackColor = SystemColors.ControlLight;
            panel8.BackColor = SystemColors.ControlLight;
            panel9.BackColor = SystemColors.ControlLight;
            panel11.BackColor = SystemColors.ControlLight;
            panel12.BackColor = SystemColors.ControlLight;
            panel13.BackColor = SystemColors.ControlLight;
            panel14.BackColor = SystemColors.ControlLight;
            semBRed.BackColor = Color.DarkRed;
            semBGreen.BackColor = Color.DarkGreen;
            semCRed.BackColor = Color.DarkRed;
            semCGreen.BackColor = Color.DarkGreen;
            semFRed.BackColor = Color.DarkRed;
            semFGreen.BackColor = Color.DarkGreen;
            semARed.BackColor = Color.DarkRed;
            semAGreen.BackColor = Color.DarkGreen;
            semDRed.BackColor = Color.DarkRed;
            semDGreen.BackColor = Color.DarkGreen;
            semERed.BackColor = Color.DarkRed;
            semEGreen.BackColor = Color.DarkGreen;
        }

        private void panel1_Paint(object sender, PaintEventArgs e)
        {

        }
        private void SerialPort_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                string chunk = serialPort.ReadExisting();
                if (string.IsNullOrEmpty(chunk))
                    return;

                serialBuffer.Append(chunk);

                while (true)
                {
                    string buf = serialBuffer.ToString();
                    int nlIndex = buf.IndexOf('\n');
                    if (nlIndex == -1)
                        break; // brak jeszcze pełnej linii, czekamy na resztę

                    string tekst = buf.Substring(0, nlIndex).Trim();
                    serialBuffer.Remove(0, nlIndex + 1);

                    if (string.IsNullOrEmpty(tekst))
                        continue;

                    if (tekst.StartsWith("VMDPE_") && tekst.EndsWith("_VMDPE"))
                        continue;

                    if (tekst.StartsWith("//"))
                    {
                        string komenda = tekst.Substring(2).Trim();
                        string[] komendaParts = komenda.Split(':');
                        if (komendaParts[0] == "rozjazd")
                        {
                            int rozjazdId = int.Parse(komendaParts[1]);
                            int rozjazdPos = int.Parse(komendaParts[2]);
                            Invoke(() =>
                            {
                                if (rozjazdId == 0)
                                {
                                    if (rozjazdPos == 0)
                                    {
                                        rozjazdnabok[rozjazdId] = 0;
                                        panel4.BackColor = SystemColors.GrayText;
                                        panel8.BackColor = SystemColors.Control;
                                    }
                                    else if (rozjazdPos == 1)
                                    {
                                        rozjazdnabok[rozjazdId] = 1;
                                        panel4.BackColor = SystemColors.Control;
                                        panel8.BackColor = SystemColors.GrayText;
                                    }
                                }
                                if (rozjazdId == 1)
                                {
                                    if (rozjazdPos == 0)
                                    {
                                        rozjazdnabok[rozjazdId] = 0;
                                        panel13.BackColor = SystemColors.GrayText;
                                        panel11.BackColor = SystemColors.Control;
                                    }
                                    else if (rozjazdPos == 1)
                                    {
                                        rozjazdnabok[rozjazdId] = 1;
                                        panel13.BackColor = SystemColors.Control;
                                        panel11.BackColor = SystemColors.GrayText;
                                    }
                                }
                            });
                        }
                        else if (komendaParts[0] == "semafor")
                        {
                            int semaforId = int.Parse(komendaParts[1]);
                            string sygnal = komendaParts[2];
                            Invoke(() =>
                            {
                                // Obsługa sygnałów semafora
                                if (sygnal == "S1")
                                {
                                    semSz[semaforId] = false;
                                    semS4[semaforId] = false;
                                    semRed[semaforId].BackColor = Color.Red;
                                    semGreen[semaforId].BackColor = Color.DarkGreen;
                                }
                                else if (sygnal == "S2")
                                {
                                    semSz[semaforId] = false;
                                    semS4[semaforId] = false;
                                    semRed[semaforId].BackColor = Color.DarkRed;
                                    semGreen[semaforId].BackColor = Color.Lime;
                                }
                                else if (sygnal == "S4")
                                {
                                    semS4[semaforId] = true;
                                    semRed[semaforId].BackColor = Color.DarkRed;
                                    semGreen[semaforId].BackColor = stanMigania ? Color.Lime : Color.DarkGreen;
                                }
                                else if (sygnal == "Sz")
                                {
                                    semSz[semaforId] = true;
                                    semGreen[semaforId].BackColor = Color.DarkGreen;
                                    semRed[semaforId].BackColor = stanMigania ? Color.Red : Color.DarkRed;
                                }
                            });
                        }
                        else if (komendaParts[0] == "odcinek")
                        {
                            int odcinekID = int.Parse(komendaParts[1]);
                            int stanOdcinka = int.Parse(komendaParts[2]);
                            odcinek[odcinekID] = stanOdcinka;

                            Color kolor = stanOdcinka switch
                            {
                                1 => Color.Lime,       // przebieg
                                2 => Color.Red,        // zajęty
                                _ => SystemColors.GrayText // wolny
                            };
                            Invoke(() =>
                            {
                                if (odcinekID == 0)
                                {
                                    if (rozjazdnabok[0] == 0)
                                    {
                                        panel7.BackColor = kolor;
                                        panel4.BackColor = kolor;
                                        panel2.BackColor = kolor;
                                        panel3.BackColor = SystemColors.GrayText;
                                        panel5.BackColor = SystemColors.GrayText;
                                        panel8.BackColor = SystemColors.Control;
                                    }
                                    else if (rozjazdnabok[0] == 1)
                                    {
                                        panel7.BackColor = kolor;
                                        panel4.BackColor = SystemColors.Control;
                                        panel2.BackColor = SystemColors.GrayText;
                                        panel3.BackColor = kolor;
                                        panel5.BackColor = kolor;
                                        panel8.BackColor = kolor;
                                    }
                                }
                                else if (odcinekID == 1)
                                {
                                    panel1.BackColor = kolor;
                                }
                                else if (odcinekID == 2)
                                {
                                    panel6.BackColor = kolor;
                                }
                                else if (odcinekID == 3)
                                {
                                    if (rozjazdnabok[1] == 0)
                                    {
                                        panel14.BackColor = kolor;
                                        panel13.BackColor = kolor;
                                        panel12.BackColor = kolor;
                                        panel11.BackColor = SystemColors.Control;
                                        panel10.BackColor = SystemColors.GrayText;
                                        panel9.BackColor = SystemColors.GrayText;
                                    }
                                    else if (rozjazdnabok[1] == 1)
                                    {
                                        panel14.BackColor = kolor;
                                        panel13.BackColor = SystemColors.Control;
                                        panel12.BackColor = SystemColors.GrayText;
                                        panel11.BackColor = kolor;
                                        panel10.BackColor = kolor;
                                        panel9.BackColor = kolor;
                                    }
                                }
                            });
                        }
                    }
                    if (tekst.StartsWith("VMDPE_") && tekst.EndsWith("_VMDPE"))
                        continue;
                    string czas = DateTime.Now.ToString("HH:mm:ss.fff");
                    if (tekst.StartsWith("//") || tekst.StartsWith("<< ") || tekst.StartsWith("?"))
                        Invoke(() => textBoxLog.AppendText($"[{czas}] {tekst}{Environment.NewLine}"));
                    else if (tekst.StartsWith("!"))
                    {
                        MessageBox.Show(tekst);
                    }
                    else
                        Invoke(() => textBox1.AppendText($"[{czas}] {tekst}{Environment.NewLine}"));
                }
            }
            catch (Exception ex)
            {
                BeginInvoke(() => textBoxLog.AppendText($"[BŁĄD] {ex.Message}{Environment.NewLine}"));
            }
        }

        protected override void OnFormClosing(FormClosingEventArgs e)
        {
            if (serialPort.IsOpen)
                serialPort.Close();

            serialPort.Dispose();
            base.OnFormClosing(e);
        }

        private void textBoxLog_TextChanged(object sender, EventArgs e)
        {

        }

        private void buttonSend_Click(object sender, EventArgs e)
        {
            SendCommand();
        }

        private void textBoxCommand_KeyDown(object sender, KeyEventArgs e)
        {
            if (e.KeyCode == Keys.Enter)
            {
                e.SuppressKeyPress = true;
                SendCommand();
            }
        }

        private void SendCommand()
        {
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }

            string command = textBoxCommand.Text.Trim();
            if (string.IsNullOrEmpty(command))
                return;

            try
            {
                serialPort.WriteLine(command);
                textBoxLog.AppendText(">> " + command + Environment.NewLine);
                textBoxCommand.Clear();
            }
            catch
            {
                MessageBox.Show("Nie udało się wysłać komendy.");
            }
        }

        private void comboBox1_SelectedIndexChanged(object sender, EventArgs e)
        {

        }

        private void textBoxCommand_TextChanged(object sender, EventArgs e)
        {

        }

        private void panel5_Paint(object sender, PaintEventArgs e)
        {

        }
        private void panel3_Paint(object sender, PaintEventArgs e)
        {

        }

        private void panel8_Paint(object sender, PaintEventArgs e)
        {

        }

        private void panel6_Paint(object sender, PaintEventArgs e)
        {

        }
        private void rozjazd1_Click(object sender, EventArgs e)
        {
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }
            serialPort.WriteLine("rozjazd:0:0");
        }
        private void rozjazd2_Click(object sender, EventArgs e)
        {
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }
            serialPort.WriteLine("rozjazd:1:0");
        }

        private void comboBox2_SelectedIndexChanged(object sender, EventArgs e)
        {

        }
        private void Sygnal1_Click(object sender, EventArgs e)
        {
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }
            if (comboBox2.SelectedItem == null)
                return;
            if (comboBox1.SelectedItem == null)
                return;
            if (comboBox2.SelectedIndex != -1 && comboBox1.SelectedItem != null)
            {
                serialPort.WriteLine($"semafor:{comboBox2.SelectedIndex}:{comboBox1.SelectedItem}");
            }
        }

        private void openFileDialog1_FileOk(object sender, System.ComponentModel.CancelEventArgs e)
        {

        }

        private void button7_Click(object sender, EventArgs e)
        {
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }
            serialPort.WriteLine("data:0:0");
        }

        private void comboBox3_SelectedIndexChanged(object sender, EventArgs e)
        {
            comboBox4.Items.Clear();
            if (comboBox3.SelectedItem == null)
                return;
            string wybor = comboBox3.SelectedItem.ToString()!;

            if (wybor == "SemA")
            {
                comboBox4.Items.AddRange(new object[] { "SemD", "SemE" });
            }
            else if (wybor == "SemB")
            {
                comboBox4.Items.AddRange(new object[] { "SemA" });
            }
            else if (wybor == "SemC")
            {
                comboBox4.Items.AddRange(new object[] { "SemA" });
            }
            else if (wybor == "SemD")
            {
                comboBox4.Items.AddRange(new object[] { "SemF" });
            }
            else if (wybor == "SemE")
            {
                comboBox4.Items.AddRange(new object[] { "SemF" });
            }
            else if (wybor == "SemF")
            {
                comboBox4.Items.AddRange(new object[] { "SemB", "SemC" });
            }

            if (comboBox4.Items.Count > 0)
                comboBox4.SelectedIndex = 0;
        }

        private void button12_Click(object sender, EventArgs e)
        {
            int SemaforNaId(string nazwa) => nazwa switch
            {
                "SemA" => 0,
                "SemB" => 1,
                "SemC" => 2,
                "SemD" => 3,
                "SemE" => 4,
                "SemF" => 5,
                _ => -1 // gdy nie znajdzie takiej nazwy
            };
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }
            if (comboBox3.SelectedItem == null)
                return;
            if (comboBox4.SelectedItem == null)
                return;
            int id1 = SemaforNaId(comboBox3.Text);
            int id2 = SemaforNaId(comboBox4.Text);
            if (id1 != -1 && id2 != -1)
            {
                serialPort.WriteLine($"przebieg:{id1}:{id2}");
            }
        }

        private void button13_Click(object sender, EventArgs e)
        {
            int SemaforNaId(string nazwa) => nazwa switch
            {
                "SemA" => 0,
                "SemB" => 1,
                "SemC" => 2,
                "SemD" => 3,
                "SemE" => 4,
                "SemF" => 5,
                _ => -1 // gdy nie znajdzie takiej nazwy
            };
            if (!serialPort.IsOpen)
            {
                MessageBox.Show("Najpierw połącz port szeregowy.");
                return;
            }
            if (comboBox3.SelectedItem == null)
                return;
            if (comboBox4.SelectedItem == null)
                return;
            int id1 = SemaforNaId(comboBox3.Text);
            int id2 = SemaforNaId(comboBox4.Text);
            if (id1 != -1 && id2 != -1)
            {
                serialPort.WriteLine($"przebiegC:{id1}:{id2}");
            }
        }

        private void comboBox1_SelectedIndexChanged_1(object sender, EventArgs e)
        {

        }
    }
}
